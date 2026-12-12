#include "semaphore.h"

Semaphore::Semaphore(int freeSlots) : freeSlots(freeSlots) {}

void Semaphore::Enter(){
    unique_lock<mutex> lock(guard);
    while (freeSlots == 0){
        released.wait(lock);
    }
    freeSlots--;
}

void Semaphore::Exit(){
    unique_lock<mutex> lock(guard);
    freeSlots++;
    released.notify_one();
}
