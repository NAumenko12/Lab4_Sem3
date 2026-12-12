#include "fork.h"

void Fork::SetNumber(int newNumber){
    number = newNumber;
}

void Fork::Take(){
    guard.lock();
}

void Fork::Put(){
    guard.unlock();
}

int Fork::GetNumber() const{
    return number;
}
