#include "spin_lock.h"

void SpinLock::Enter(){
    while (isBusy.test_and_set()){
    }
}

void SpinLock::Exit(){
    isBusy.clear();
}
