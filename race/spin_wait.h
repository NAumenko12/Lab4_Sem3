#pragma once
#include <atomic>
#include "primitive.h"

using namespace std;

class SpinWait : public Primitive{
private:
    atomic_flag isBusy = ATOMIC_FLAG_INIT;
    int spinLimit = 100;

public:
    void Enter() override;
    void Exit() override;
};
