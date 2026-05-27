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