#!/usr/bin/env bash
# 开 TUN（真接管 IPv6 / DNS）。需要在你自己终端里跑，会要 sudo 密码。
# 失败会自动回滚，不会把你网断掉。
set -u
C=/home/d1c/clash
CFG=$C/config.yaml
BAK=$C/config.yaml.tunbak.$(date +%Y%m%d-%H%M%S)
cd "$C" || exit 1

echo "== 0) 环境检查 =="
[ -e /dev/net/tun ] || { echo "/dev/net/tun 不存在，这台机器没开 TUN 支持，别改了"; exit 1; }
echo "/dev/net/tun 存在，可以开"

echo "== 1) 备份 =="
cp -p "$CFG" "$BAK" && echo "备份: $BAK"

echo "== 2) 给 clash 加网络权限（免得整个进程用 root 跑）=="
sudo setcap cap_net_admin,cap_net_raw+ep "$C/clash" || echo "setcap 失败，后面可能得用 sudo 跑 clash"

echo "== 3) 打开 tun =="
sed -i '0,/^  enable: false$/s//  enable: true/' "$CFG"
grep -A3 '^tun:' "$CFG"

echo "== 4) 重启 clash =="
P=$(pgrep -f "clash -d \." | head -1)
if [ -n "$P" ]; then kill "$P"; sleep 2; fi
cd "$C" && setsid nohup ./clash -d "$C" > "$C/clash.out" 2>&1 < /dev/null &
sleep 6

echo "== 5) 验证 =="
TUNOK=no
ip link | grep -qiE 'utun|tun[0-9]' && TUNOK=yes
S=$(cat /home/d1c/QD/clash-patch/secret.txt)
NET=$(curl -s -o /dev/null -x http://127.0.0.1:7890 --max-time 15 -w '%{http_code}' https://www.google.com)
echo "tun 设备: $TUNOK   代理: $NET"
echo "--- 直连（应被 tun 接管，不再是联通 IP）---"
curl -s --max-time 8 -4 https://ipinfo.io/ip 2>/dev/null || echo "(直连查询失败)"

if [ "$TUNOK" != "yes" ] || [ "$NET" != "200" ]; then
  echo "!! 没成功，回滚"
  cp "$BAK" "$CFG"
  P=$(pgrep -f "clash -d \." | head -1); [ -n "$P" ] && kill "$P"; sleep 2
  cd "$C" && setsid nohup ./clash -d "$C" > "$C/clash.out" 2>&1 < /dev/null &
  sleep 4
  curl -s -o /dev/null -x http://127.0.0.1:7890 --max-time 15 -w '回滚后代理: %{http_code}\n' https://www.google.com
  exit 2
fi
echo "== TUN 已生效 =="
