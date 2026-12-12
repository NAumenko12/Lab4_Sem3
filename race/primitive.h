#pragma once

class Primitive{
public:
    virtual ~Primitive() = default;
    virtual void Enter() = 0;
    virtual void Exit() = 0;
};
