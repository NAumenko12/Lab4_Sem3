#pragma once
#include <mutex>
#include <condition_variable>
#include "primitive.h"

using namespace std;

class Semaphore : public Primitive{
private:
    mutex guard;
    condition_variable released;
    int freeSlots;

public:
    explicit Semaphore(int freeSlots);
    void Enter() override;
    void Exit() override;
};
