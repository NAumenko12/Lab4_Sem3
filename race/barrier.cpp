#include "barrier.h"

Barrier::Barrier(int threadCount) : threadCount(threadCount) {}

void Barrier::Wait(){
    unique_lock<mutex> lock(guard);
    int myRound = round;
    waitingCount++;
    if (waitingCount == threadCount){
        waitingCount = 0;
        round++;
        allArrived.notify_all();
        return;
    }
    while (myRound == round){
        allArrived.wait(lock);
    }
}

void Barrier::Enter(){
    writeGuard.lock();
}

void Barrier::Exit(){
    writeGuard.unlock();
    Wait();
}
