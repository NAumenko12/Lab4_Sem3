#pragma once
#include <mutex>
#include <condition_variable>
#include "primitive.h"

using namespace std;

class Barrier : public Primitive{
private:
    mutex writeGuard;
    mutex guard;
    condition_variable allArrived;
    int threadCount;
    int waitingCount = 0;
    int round = 0;

public:
    explicit Barrier(int threadCount);
    void Wait();
    void Enter() override;
    void Exit() override;
};
