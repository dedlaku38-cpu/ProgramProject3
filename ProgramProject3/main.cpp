#include <iostream>
#include <thread>
#include <vector>
#include <latch>
#include <syncstream>
#include <chrono>
#include <windows.h>
#include <cstdlib> 

// Кількості дій для кожного набору
const int N_A = 4;
const int N_B = 6;
const int N_C = 4;
const int N_D = 5;
const int N_E = 8;
const int N_F = 8;
const int N_G = 5;
const int N_H = 7;
const int N_I = 4;
const int N_J = 5;
const int N_K = 8;

// Бар'єри для синхронізації потоків між етапами
std::latch stage1_done(3);
std::latch stage2_done(3);
std::latch stage3_done(3);

// Функція виконання обчислень
void f(char type, int index) {
    // Потокобезпечне виведення
    std::osyncstream(std::cout) << "З набору " << type << " виконано дію " << index << ".\n";

    // Імітація обчислень
    std::this_thread::sleep_for(std::chrono::milliseconds(50));
}

// --- Потік 1 ---
void thread1_work() {
    // Етап 1
    for (int i = 1; i <= 4; ++i) f('a', i);

    stage1_done.arrive_and_wait(); // Синхронізація

    // Етап 2
    for (int i = 1; i <= 6; ++i) f('b', i);
    for (int i = 1; i <= 2; ++i) f('c', i);

    stage2_done.arrive_and_wait(); // Синхронізація

    // Етап 3
    for (int i = 1; i <= 4; ++i) f('i', i);
    for (int i = 1; i <= 2; ++i) f('g', i);

    stage3_done.arrive_and_wait(); // Синхронізація

    // Етап 4
    for (int i = 1; i <= 5; ++i) f('j', i);
}

// --- Потік 2 ---
void thread2_work() {
    // Етап 1
    for (int i = 1; i <= 3; ++i) f('d', i);

    stage1_done.arrive_and_wait();

    // Етап 2
    for (int i = 1; i <= 8; ++i) f('e', i);
    f('c', 3);

    stage2_done.arrive_and_wait();

    // Етап 3
    for (int i = 1; i <= 5; ++i) f('h', i);

    stage3_done.arrive_and_wait();

    // Етап 4
    for (int i = 1; i <= 4; ++i) f('k', i);
}

// --- Потік 3 ---
void thread3_work() {
    // Етап 1
    for (int i = 4; i <= 5; ++i) f('d', i);

    stage1_done.arrive_and_wait();

    // Етап 2
    for (int i = 1; i <= 8; ++i) f('f', i);
    f('c', 4);

    stage2_done.arrive_and_wait();

    // Етап 3
    for (int i = 3; i <= 5; ++i) f('g', i);
    for (int i = 6; i <= 7; ++i) f('h', i);

    stage3_done.arrive_and_wait();

    // Етап 4
    for (int i = 5; i <= 8; ++i) f('k', i);
}

int main() {
    system("chcp 1251 > nul");

    std::cout << "Обчислення розпочато.\n";

    std::jthread t1(thread1_work);
    std::jthread t2(thread2_work);
    std::jthread t3(thread3_work);

    // Очікування завершення всіх потоків
    t1.join();
    t2.join();
    t3.join();

    std::cout << "Обчислення завершено.\n";

    return 0;
}