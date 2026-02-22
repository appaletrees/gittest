// singleton.h
#ifndef SINGLETON_H
#define SINGLETON_H

#include <iostream>
#include <mutex>
#include <memory>

// ────────────────────────────────────────────────
// 方式1：C++11 Meyers' Singleton（最推荐）
// 特点：线程安全、延迟初始化、自动析构、最简洁
// ────────────────────────────────────────────────
class Singleton1 {
private:
    Singleton1() {
        std::cout << "Singleton1 constructed\n";
    }

    ~Singleton1() {
        std::cout << "Singleton1 destructed\n";
    }

    // 禁用拷贝和移动
    Singleton1(const Singleton1&) = delete;
    Singleton1& operator=(const Singleton1&) = delete;
    Singleton1(Singleton1&&) = delete;
    Singleton1& operator=(Singleton1&&) = delete;

public:
    static Singleton1& getInstance() {
        static Singleton1 instance;  // 魔法在此：C++11保证线程安全
        return instance;
    }

    void sayHello() const {
        std::cout << "Hello from Singleton1 (Meyers)\n";
    }
};

// ────────────────────────────────────────────────
// 方式2：饿汉式（程序启动时就初始化）
// 特点：简单、线程安全、无延迟初始化
// ────────────────────────────────────────────────
class Singleton2 {
private:
    Singleton2() {
        std::cout << "Singleton2 constructed (eager)\n";
    }

    ~Singleton2() {
        std::cout << "Singleton2 destructed\n";
    }

    Singleton2(const Singleton2&) = delete;
    Singleton2& operator=(const Singleton2&) = delete;

    static Singleton2 instance;

public:
    static Singleton2& getInstance() {
        return instance;
    }

    void sayHello() const {
        std::cout << "Hello from Singleton2 (Eager)\n";
    }
};

Singleton2 Singleton2::instance;  // 静态初始化，程序启动时创建

// ────────────────────────────────────────────────
// 方式3：双检锁 + std::shared_ptr 管理（C++11风格）
// 特点：延迟初始化、手动控制生命周期
// ────────────────────────────────────────────────
class Singleton3 {
private:
    static std::shared_ptr<Singleton3> instance;
    static std::mutex mtx;

    Singleton3() {
        std::cout << "Singleton3 constructed (DCL + shared_ptr)\n";
    }

    ~Singleton3() {
        std::cout << "Singleton3 destructed\n";
    }

    Singleton3(const Singleton3&) = delete;
    Singleton3& operator=(const Singleton3&) = delete;

public:
    static std::shared_ptr<Singleton3> getInstance() {
        if (!instance) {
            std::lock_guard<std::mutex> lock(mtx);
            if (!instance) {
                instance = std::shared_ptr<Singleton3>(new Singleton3);
            }
        }
        return instance;
    }

    void sayHello() const {
        std::cout << "Hello from Singleton3 (Double-Check + shared_ptr)\n";
    }
};

std::shared_ptr<Singleton3> Singleton3::instance = nullptr;
std::mutex Singleton3::mtx;

// ────────────────────────────────────────────────
// 方式4：使用 std::call_once （比较干净的延迟初始化）
// ────────────────────────────────────────────────
class Singleton4 {
private:
    static std::shared_ptr<Singleton4> instance;
    static std::once_flag flag;

    Singleton4() {
        std::cout << "Singleton4 constructed (call_once)\n";
    }

    ~Singleton4() {
        std::cout << "Singleton4 destructed\n";
    }

    Singleton4(const Singleton4&) = delete;
    Singleton4& operator=(const Singleton4&) = delete;

public:
    static std::shared_ptr<Singleton4> getInstance() {
        std::call_once(flag, []() {
            instance = std::shared_ptr<Singleton4>(new Singleton4);
        });
        return instance;
    }

    void sayHello() const {
        std::cout << "Hello from Singleton4 (call_once)\n";
    }
};

std::shared_ptr<Singleton4> Singleton4::instance = nullptr;
std::once_flag Singleton4::flag;

#endif // SINGLETON_H