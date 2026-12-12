#pragma once
#include <ctime>

class Stopwatch{
private:
    timespec start{};

public:
    void Start();
    double ElapsedMs() const;
};
