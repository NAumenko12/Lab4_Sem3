#pragma once
#include <atomic>
#include "primitive.h"

using namespace std;

class SpinLock : public Primitive{
private:
    atomic_flag isBusy = ATOMIC_FLAG_INIT;

public:
    void Enter() override;
    void Exit() override;
};
