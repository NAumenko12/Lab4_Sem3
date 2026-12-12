#include "mutex_primitive.h"

void MutexPrimitive::Enter(){
    guard.lock();
}

void MutexPrimitive::Exit(){
    guard.unlock();
}
