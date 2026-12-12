#pragma once
#include <random>
#include <string>
#include "fork.h"
#include "console.h"

using namespace std;

class Philosopher{
private:
    int number = 0;
    Fork* firstFork = nullptr;
    Fork* secondFork = nullptr;
    Console* console = nullptr;
    int mealCount = 0;
    mt19937 generator;

    void Say(const string& text);
    void Pause();
    void Think();
    void Eat(int meal);

public:
    Philosopher() = default;
    Philosopher(int number, Fork& firstFork, Fork& secondFork, Console& console, int mealCount);
    void Dine();
};
