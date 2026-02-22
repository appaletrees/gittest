// main.cpp
#include <iostream>
#include <thread>
#include "singleton.hpp"

void test_meyers() {
    auto& s1 = Singleton1::getInstance();
    s1.sayHello();

    auto& s2 = Singleton1::getInstance();
    s2.sayHello();

    std::cout << (&s1 == &s2 ? "Same instance\n" : "Different!\n");
}

void test_eager() {
    Singleton2::getInstance().sayHello();
}

void test_dcl() {
    auto s = Singleton3::getInstance();
    s->sayHello();
}

void test_call_once() {
    auto s = Singleton4::getInstance();
    s->sayHello();
}

int main() {
    std::cout << "\n=== 测试 Meyers' Singleton ===\n";
    std::thread t1(test_meyers);
    std::thread t2(test_meyers);
    t1.join();
    t2.join();

    std::cout << "\n=== 测试 饿汉式 ===\n";
    test_eager();

    std::cout << "\n=== 测试 双检锁 + shared_ptr ===\n";
    std::thread t3(test_dcl);
    std::thread t4(test_dcl);
    t3.join();
    t4.join();

    std::cout << "\n=== 测试 call_once ===\n";
    std::thread t5(test_call_once);
    std::thread t6(test_call_once);
    t5.join();
    t6.join();

    std::cout << "\n程序结束，观察析构顺序...\n";
    return 0;
}