#pragma once
#include <string>
#include "primitive.h"

using namespace std;

class Benchmark{
private:
    int racerCount;
    int stepCount;
    int repeatCount;

public:
    Benchmark(int racerCount, int stepCount, int repeatCount);
    void PrintHeader() const;
    void Measure(const string& title, Primitive& primitive) const;
};
