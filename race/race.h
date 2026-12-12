#pragma once
#include <string>
#include "../common/vector.h"
#include <mutex>
#include <condition_variable>
#include "primitive.h"

using namespace std;

class Race{
private:
    Primitive& primitive;
    int racerCount;
    int stepCount;
    string track;
    string authors;
    Vector<int> finishers;
    mutex gateGuard;
    condition_variable gateOpened;
    bool isGateOpen = false;

    void WaitForStart();
    void OpenGate();
    void RunRacer(int racer);

public:
    Race(Primitive& primitive, int racerCount, int stepCount);
    void Run();
    bool IsComplete() const;
    const string& GetTrack() const;
    const string& GetAuthors() const;
    const Vector<int>& GetFinishers() const;
};
