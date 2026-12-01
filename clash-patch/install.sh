#!/usr/bin/env bash
# 安装补丁：secret + dns + tun(预置) + 环境变量；带自动回滚
set -u
C=/home/d1c/clash
NEW=/home/d1c/QD/clash-patch/config.yaml
BAK=$C/config.yaml.bak.$(date +%Y%m%d-%H%M%S)
cd "$C" || exit 1

echo "== 1) 备份 =="
cp -p config.yaml "$BAK" && echo "备份: $BAK"

echo "== 2) 校验新配置 =="
if ! ./clash -t -d "$C" -f "$NEW" >/tmp/clash-test.log 2>&1; then
  echo "新配置校验失败，中止。日志: /tmp/clash-test.log"; exit 1
fi
echo "校验通过"

echo "== 3) 安装 =="
cp "$NEW" config.yaml || { echo "写入失败"; exit 1; }

echo "== 4) 重启 clash =="
OLD=$(pgrep -f "clash -d \." | head -1)
if [ -n "$OLD" ]; then kill "$OLD"; sleep 2; echo "已停旧进程 $OLD"; fi
setsid nohup ./clash -d "$C" > "$C/clash.out" 2>&1 < /dev/null &
sleep 5

SECRET=$(cat /home/d1c/QD/clash-patch/secret.txt)
NOAUTH=$(curl -s -o /dev/null -w '%{http_code}' --max-time 5 http://127.0.0.1:9090/version)
AUTH=$(curl -s -o /dev/null -w '%{http_code}' --max-time 5 -H "Authorization: Bearer $SECRET" http://127.0.0.1:9090/version)
echo "控制器 匿名:$NOAUTH  带secret:$AUTH  (期望 401 / 200)"

echo "== 5) 代理连通性 =="
OK=$(curl -s -o /dev/null -x http://127.0.0.1:7890 --max-time 20 -w '%{http_code}' https://www.google.com)
echo "google via proxy: $OK"

if [ "$AUTH" != "200" ] || [ "$OK" != "200" ]; then
  echo "!! 验证失败，回滚"
  cp "$BAK" config.yaml
  P=$(pgrep -f "clash -d \." | head -1)
  if [ -n "$P" ]; then kill "$P"; sleep 2; fi
  setsid nohup ./clash -d "$C" > "$C/clash.out" 2>&1 < /dev/null &
  sleep 4
  curl -s -o /dev/null -x http://127.0.0.1:7890 --max-time 15 -w '回滚后 google: %{http_code}\n' https://www.google.com
  exit 2
fi

echo "== 6) 环境变量写入 ~/.bashrc =="
if ! grep -q "dsh-proxy" "$HOME/.bashrc" 2>/dev/null; then
  cp -p "$HOME/.bashrc" "$HOME/.bashrc.bak.$(date +%Y%m%d-%H%M%S)" 2>/dev/null || true
  cat >> "$HOME/.bashrc" <<'EOF'

# >>> dsh-proxy >>>  命令行走本机 clash（删掉这一块即可还原）
export http_proxy=http://127.0.0.1:7890
export https_proxy=http://127.0.0.1:7890
export all_proxy=socks5://127.0.0.1:7891
export no_proxy=localhost,127.0.0.1,::1,10.0.0.0/8,172.16.0.0/12,192.168.0.0/16,.cn,.local,172.17.0.0/16
# <<< dsh-proxy <<<
EOF
  echo "已写入 ~/.bashrc（新开终端生效）"
else
  echo "~/.bashrc 已有 dsh-proxy 块，跳过"
fi

echo "== 完成 =="
