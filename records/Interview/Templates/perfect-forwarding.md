# 万能引用与完美转发

> 2026-12-01 学习记录。已通过 6 道判断题验收（4.5/6，错的两题已订正）。

---

## 一、万能引用是什么

**一个能同时绑定左值和右值的 `T&&`。**

```cpp
void onlyRvalue(int&& x);              // 普通右值引用：只能接右值
template <class T> void universal(T&& x);   // 万能引用：左值右值都行
```

实测：

```
onlyRvalue(5);   ✓
onlyRvalue(a);   ✗ 编译错误
universal(5);    ✓
universal(a);    ✓
```

---

## 二、成立条件（两条都要满足）

> **万能引用 = 「无 cv 限定的 `T&&`」+「`T` 由实参推导」。**

| 写法 | 是万能引用吗 | 原因 |
|---|---|---|
| `template<class T> void f(T&& x)` | ✅ | 无 cv 限定 + 推导 |
| `auto&& y = ...` | ✅ | 推导上下文 |
| `void g(int&& x)` | ❌ | 类型写死 |
| `template<class T> void h(vector<T>&& x)` | ❌ | 形参是 `vector<T>&&`，`T` 只在内层 |
| `template<class T> void e(const T&& x)` | ❌ | **有 cv 限定** |
| `f<int&>(a)` | ❌ 不是万能引用（`T` 显式指定），**但能编译** | `T&&` 折叠成 `int&` |

**`const T&&` 的实测：**

```
error: cannot bind rvalue reference of type 'const int&&' to lvalue of type 'int'
note:  with T = int        ← 注意 T = int，不是 int&，推导没走万能引用
```

---

## 三、推导规则 + 引用折叠（两个机制，缺一不可）

**机制 ① 推导：**

```
传左值 → T = int&
传右值 → T = int
```

**机制 ② 引用折叠：**

| 组合 | 结果 |
|---|---|
| `& + &` | `&` |
| `& + &&` | `&` |
| `&& + &` | `&` |
| `&& + &&` | `&&` |

**记忆：只要有一个 `&`，结果就是 `&`。**

---

## 四、问题从哪来：形参有名字 → 永远是左值

```cpp
template <class T> void relay(T&& x){
    sink(x);      // x 是左值，所以永远进左值版本
}
```

实测：

```
relay_bad(5);    → 进的是【左值版本】   ← 明明传的是右值！
```

**后果不只是性能：只能移动的类型会**编译失败**。**

```
make_good<OnlyMove>("good")  → 成功
make_bad <OnlyMove>("bad")   → 编译失败（要求拷贝）
```

---

## 五、`std::forward` 是什么

**就是一次 `static_cast`。libstdc++ 真实实现：**

```cpp
template<typename _Tp>
constexpr _Tp&&
forward(typename std::remove_reference<_Tp>::type& __t) noexcept
{ return static_cast<_Tp&&>(__t); }
```

- `T = int&` → `static_cast<int&>(x)` → 左值
- `T = int` → `static_cast<int&&>(x)` → 右值

**所以 `<T>` 必须手写——让它再推导一次就白费了。**

实测：

```
relay_good(5)  → 右值版本 ✅
relay_good(a)  → 左值版本 ✅
```

---

## 六、`move` vs `forward`

| | `std::move(x)` | `std::forward<T>(x)` |
|---|---|---|
| 对左值 `x` | **无条件**转右值 | 看 `T`，`T=int&` 时仍是左值 |
| 用途 | 「我不再用了」 | 「照原样传下去」 |
| 类型信息 | **扔掉** | **保留** |

---

## 七、四个陷阱

1. **对同一参数 forward 两次** → 第二次是「对已移动对象的再移动」= UB
2. **`const T&&` 不是万能引用**（cv 限定破坏了它）
3. **`return std::move(x)` 阻止 NRVO**，返回局部变量直接 `return x;`
4. **显式 `f<int&>(a)` 能编译**，但 `f<int>(a)` 报错——显式指定时按 `T` 决定折叠结果

---

## 八、一句话总结（面试版）

> **万能引用是无 cv 限定的 `T&&` 且 `T` 由实参推导：传左值时 `T=int&`，经引用折叠 `T&&` 变成 `int&`；传右值时 `T=int`，才是真正的 `int&&`。**
> **但形参有名字，自身永远是左值，直接传递会丢失右值性，导致本该移动的地方变成拷贝，只能移动的类型会编译失败。**
> **`std::forward<T>(x)` 就是 `static_cast<T&&>(x)`，把原始值类别还回去——这就是完美转发。**

---

## 九、我踩过的坑

- 以为 `const T&&` 是万能引用（错：cv 限定破坏它）
- 漏掉 `auto&&` 也是万能引用
- 以为 `f<int&>(a)` 不能编译（错：能，`T&&` 折叠成 `int&`）
- 把 `resize` 和 `reserve` 搞混（vector 那题，实际写对了但自己不确定）
