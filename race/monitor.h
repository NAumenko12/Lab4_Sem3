#pragma once
#include <mutex>
#include <condition_variable>
#include <thread>
#include "primitive.h"

using namespace std;

class Monitor : public Primitive{
private:
    mutex guard;
    condition_variable freed;
    thread::id owner;
    int depth = 0;

public:
    void Enter() override;
    void Exit() override;
};
