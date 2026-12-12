#pragma once
#include <mutex>
#include "primitive.h"

using namespace std;

class MutexPrimitive : public Primitive{
private:
    mutex guard;

public:
    void Enter() override;
    void Exit() override;
};
