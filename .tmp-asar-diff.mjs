
import fs from "node:fs";

function readHeader(file) {
  const fd = fs.openSync(file, "r");
  const buf = Buffer.alloc(16);
  fs.readSync(fd, buf, 0, 16, 0);
  const headerSize = buf.readUInt32LE(4);
  const headerStrLen = buf.readUInt32LE(8);
  const hb = Buffer.alloc(headerStrLen);
  fs.readSync(fd, hb, 0, headerStrLen, 16);
  fs.closeSync(fd);
  const json = JSON.parse(hb.toString("utf8"));
  const files = [];
  (function walk(node, prefix) {
    for (const [name, v] of Object.entries(node.files || {})) {
      const p = prefix ? prefix + "/" + name : name;
      if (v.files) walk(v, p);
      else files.push({ path: p, size: v.size || 0, offset: v.offset });
    }
  })(json, "");
  return { headerSize, base: 16 + headerStrLen + (headerSize - 4 - headerStrLen - 8 > 0 ? 0 : 0), files };
}

const [a, b] = process.argv.slice(2);
const A = readHeader(a), B = readHeader(b);
console.log("原始:", A.files.length, "个文件, 头部", A.headerSize);
console.log("汉化:", B.files.length, "个文件, 头部", B.headerSize);
const mapA = new Map(A.files.map(f => [f.path, f.size]));
const mapB = new Map(B.files.map(f => [f.path, f.size]));
const onlyB = [...mapB.keys()].filter(k => !mapA.has(k));
const onlyA = [...mapA.keys()].filter(k => !mapB.has(k));
const changed = [...mapB.keys()].filter(k => mapA.has(k) && mapA.get(k) !== mapB.get(k));
console.log("\n只有汉化包有:", onlyB.length);
onlyB.slice(0, 40).forEach(p => console.log("  +", p, mapB.get(p)));
console.log("\n只有原版有:", onlyA.length);
onlyA.slice(0, 40).forEach(p => console.log("  -", p));
console.log("\n内容不同:", changed.length);
changed.slice(0, 30).forEach(p => console.log("  ~", p, mapA.get(p), "->", mapB.get(p)));
