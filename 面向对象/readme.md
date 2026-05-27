这里记录面向对象章节看到的新东西



#### 头文件

1. header头文件中的防御使声明

```cpp
#ifndef __COMPLEX__
#define __COMPLEX__


#endif
```

为了防止多次引用同一个头文件。



2. template

```cp
template<typename T>

class xxx {
...
private:
	T val1, val2;
}
```

创建对象时才决定T的类型，例如int或者float。



#### 构造函数

1. inline

将函数直接展开到调用处。

```cpp
inline int square(int x) { return x * x; }
int main() {
    int a = square(5);
}
```

小函数可以这样写，大了编译器可能拒绝inline

与ifndef的区别：

- ifndef在预处理阶段，只能防止同一个cpp文件里include多次同一个h文件，如果两个cpp文件里都引用了这个h，还是会报错
- inline是例外，

```cpp
#ifndef UTILS_H
#define UTILS_H
inline int add(int a, int b) { return a + b; } // 加了 inline
#endif
```

2. 构造函数初始化

构造函数初始化可以直接为private argument设置初至，少一次拷贝（初始化-赋值），你来帮我写两个class，只是构造函数不同，测试一下初始化耗时。

```cpp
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

Bad Class (Body Assignment):  75.9855 ms
Good Class (Init List):       9.25704 ms
Speedup:                      8.2084x
```



#### 参数传递和返回值

1. singleton设计模式（单例）

将构造函数设置为private，然后在public里写一个static方法，其返回是创建好的对象的地址。

```cpp
#include <iostream>
using namespace std;

class Singleton {
private:
    // 私有构造函数
    Singleton() {
        cout << "单例对象已创建" << endl;
    }
    
    // 禁止拷贝和赋值
    Singleton(const Singleton&) = delete;
    Singleton& operator=(const Singleton&) = delete;
    
    // 静态指针保存唯一实例
    static Singleton* instance;
    
public:
    // 静态方法获取实例
    static Singleton* getInstance() {
        if (instance == nullptr) {
            instance = new Singleton();
        }
        return instance;
    }
    
    void showMessage() {
        cout << "Hello from Singleton" << endl;
    }
};

// 初始化静态成员
Singleton* Singleton::instance = nullptr;

int main() {
    // 获取单例对象
    Singleton* s1 = Singleton::getInstance();
    Singleton* s2 = Singleton::getInstance();
    
    // 验证是同一个对象
    cout << "s1地址: " << s1 << endl;
    cout << "s2地址: " << s2 << endl;
    
    s1->showMessage();
    
    // Singleton s3; // 错误：构造函数是私有的
    
    return 0;
}
```

2. const

const member functions到底是常量函数还是常量变量？为什么写法是`double real() const {return re;}`

因为它**承诺不会修改对象的成员变量**。函数后面的 `const` 修饰的是**隐藏的 `this` 指针**

```cpp
// 普通成员函数
double real() { return re; }
// 编译器实际处理为：double real(ClassName* this)

// 常量成员函数  
double real() const { return re; }
// 编译器实际处理为：double real(const ClassName* this)
```

场景，例如复数可能会被设置为常量，所以需要用const修饰函数。

3. 传参数by value or by reference 

尽量传递reference。

传递reference，和传pointer类似，更改都会带回来。

如果不想更改，传const ref

4. friend友元

friend修饰的函数，可以直接取得class的private成员

相同class的各个object互为friend

```cpp
int func(const complex& obj) {
  return obj.re + obj.im;
}
```

 

