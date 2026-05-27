#include <iostream>
#include <string>
#include <chrono>
#include <vector>

// 模拟一个稍微“重”一点的成员，方便观察耗时
// 实际项目中 std::string 已经足够体现差异
struct HeavyMember {
    std::string data;
    
    // 默认构造
    HeavyMember() : data(1000, 'A') { 
        // 模拟一些初始化开销
    }

    // 带参构造
    HeavyMember(const std::string& str) : data(str) {}

    // 赋值操作符
    HeavyMember& operator=(const std::string& str) {
        data = str;
        return *this;
    }
};

// ❌ 坏实践：在构造函数体内赋值
class BadClass {
private:
    HeavyMember member;
public:
    // 1. 先调用 HeavyMember 的默认构造函数 (data 被填充为 1000 个 'A')
    // 2. 进入函数体
    // 3. 调用 operator=，重新分配内存并拷贝 "Hello" (之前的 1000 个 'A' 被丢弃)
    BadClass(const std::string& val) {
        member = val; 
    }
};

// ✅ 好实践：使用初始化列表
class GoodClass {
private:
    HeavyMember member;
public:
    // 1. 直接调用 HeavyMember(const string&) 构造函数
    // 2. data 直接被初始化为 "Hello"，没有多余的默认构造和赋值开销
    GoodClass(const std::string& val) : member(val) {}
};

int main() {
    const int ITERATIONS = 1000000; // 100万次创建
    std::string testVal = "HelloPerformance";

    // --- 测试 BadClass ---
    auto startBad = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < ITERATIONS; ++i) {
        BadClass obj(testVal);
        // 防止编译器优化掉未使用的变量
        volatile auto dummy = &obj; 
    }
    auto endBad = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> diffBad = endBad - startBad;

    // --- 测试 GoodClass ---
    auto startGood = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < ITERATIONS; ++i) {
        GoodClass obj(testVal);
        volatile auto dummy = &obj;
    }
    auto endGood = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> diffGood = endGood - startGood;

    std::cout << "Bad Class (Body Assignment):  " << diffBad.count() * 1000 << " ms\n";
    std::cout << "Good Class (Init List):       " << diffGood.count() * 1000 << " ms\n";
    std::cout << "Speedup:                      " << diffBad.count() / diffGood.count() << "x\n";

    return 0;
}