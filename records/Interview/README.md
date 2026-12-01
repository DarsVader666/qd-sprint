# 面试笔记（Interview Notes）

> **用法**：每个主题一个文件夹，一份 `notes.md`。
> 每题的标准是「**能对着面试官讲 2 分钟，不看资料**」+ 一段**能跑的**代码佐证。
> 不要抄资料，用**自己的话**写。抄的记不住。

---

## 目录

| 主题 | 笔记 | 真题来源 | 状态 |
|---|---|---|---|
| **Vector** | [Vector/notes.md](Vector/notes.md) | 九坤：vector 扩容导致悬空指针 | 🟡 填写中 |
| **智能指针** | [SmartPtr/notes.md](SmartPtr/notes.md) | 九坤：shared_ptr 引用计数与对象生命周期 | ⬜ |
| **模板** | [Templates/notes.md](Templates/notes.md) | 九坤：模板特化序列化 | ⬜ |
| **完美转发** | [Templates/perfect-forwarding.md](Templates/perfect-forwarding.md) | C++ 高频 | ✅ 12-01 |
| **并发** | [Concurrency/notes.md](Concurrency/notes.md) | 九坤：数据竞争、未定义行为 | ⬜ |
| **架构** | [Architecture/notes.md](Architecture/notes.md) | 九坤：pub/sub、事件驱动架构 | ⬜ |
| **网络** | [Network/notes.md](Network/notes.md) | 九坤：TCP/UDP、kernel bypass | ⬜ |
| **操作系统** | [OS/notes.md](OS/notes.md) | 通用八股 | ⬜ |

---

## 模板

新建主题时复制 [`_模板.md`](_模板.md)。

---

## 代码放哪

**代码和笔记同目录**，例如：

```
Vector/
├── notes.md      ← 笔记
└── test.cpp      ← 验证代码
```

**代码必须能编译、能跑出结果。** 只写笔记不写代码的条目算未完成。

---

## 进度自检

- [x] Vector 扩容与悬空指针（见 [Vector/notes.md](Vector/notes.md)）
- [ ] `shared_ptr` 控制块与生命周期
- [ ] 模板特化实现的序列化
- [ ] 特殊成员函数的生成/删除规则
- [x] 万能引用与完美转发（见 [Templates/perfect-forwarding.md](Templates/perfect-forwarding.md)）
- [ ] 数据竞争的定义与 TSan 检测
- [ ] `std::atomic` 与内存序
- [ ] pub/sub 与事件驱动架构
- [ ] TCP vs UDP
- [ ] kernel bypass
