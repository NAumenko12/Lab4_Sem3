#pragma once
#include "../common/vector.h"
#include "fork.h"
#include "console.h"

using namespace std;

class Table{
private:
    int seatCount;
    int mealCount;
    Vector<Fork> forks;
    Console console;

public:
    Table(int seatCount, int mealCount);
    void Run();
};
