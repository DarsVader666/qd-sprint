#include <bits/stdc++.h>
using namespace std;

// ── 主模板：依赖假的 static_assert，误用时给中文报错 ──
template <class T> struct Serializer {
    static_assert(!is_same_v<T, T>, "这个类型没有提供 Serializer 特化");
};

struct Point { double x, y, z; };
// 给 Point 一个相等比较，方便往返断言
bool operator==(const Point& a, const Point& b){
    return a.x == b.x && a.y == b.y && a.z == b.z;
}

template <> struct Serializer<int> {
    static string dump(const int& v){ return to_string(v); }
    static int    load(const string& s){ return stoi(s); }
};

template <> struct Serializer<double> {
    // 精度取舍：用 17 位有效数字（round-trip 安全），而不是 to_string 的默认 6 位
    static string dump(const double& v){
        char buf[64];
        snprintf(buf, sizeof buf, "%.17g", v);
        return buf;
    }
    static double load(const string& s){ return stod(s); }
};

template <> struct Serializer<string> {
    // 不支持内含分隔符；原样返回
    static string dump(const string& v){ return v; }
    static string load(const string& s){ return s; }
};

template <> struct Serializer<Point> {
    // 复用 Serializer<double>，保证精度策略永远一致
    static string dump(const Point& p){
        return Serializer<double>::dump(p.x) + "," +
               Serializer<double>::dump(p.y) + "," +
               Serializer<double>::dump(p.z);
    }
    static Point load(const string& s){
        Point p{};
        double* out[3] = { &p.x, &p.y, &p.z };
        size_t pos = 0;
        for (int i = 0; i < 3; i++){
            size_t comma = s.find(',', pos);
            if (comma == string::npos) comma = s.size();
            *out[i] = Serializer<double>::load(s.substr(pos, comma - pos));
            pos = comma + 1;
        }
        return p;
    }
};

int main(){
    assert(Serializer<int>::load(Serializer<int>::dump(42)) == 42);
    printf("  int    42           → \"%s\" → 42  ✅\n", Serializer<int>::dump(42).c_str());

    assert(Serializer<int>::load(Serializer<int>::dump(-7)) == -7);

    double d = 0.1 + 0.2;                       // 0.30000000000000004
    assert(Serializer<double>::load(Serializer<double>::dump(d)) == d);
    printf("  double %.17g  → \"%s\"  ✅（17 位可往返）\n", d, Serializer<double>::dump(d).c_str());

    string t = "hello, world";
    assert(Serializer<string>::load(Serializer<string>::dump(t)) == t);
    printf("  string \"%s\"      → \"%s\"  ✅\n", t.c_str(), Serializer<string>::dump(t).c_str());

    Point p{3.25, -4.5, 0.1};
    string ps = Serializer<Point>::dump(p);
    Point  q  = Serializer<Point>::load(ps);
    assert(q == p);
    printf("  Point  3.25,-4.5,0.1 → \"%s\" → 相等 ✅\n", ps.c_str());

    // 负向测试：取消下面这行的注释应当编译失败
    // Serializer<float> bad;   // error: static assertion failed: 这个类型没有提供 Serializer 特化

    puts("\n  全部往返测试通过");
}
