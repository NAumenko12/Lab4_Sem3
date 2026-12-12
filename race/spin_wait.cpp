#include "spin_wait.h"
#include <thread>

void SpinWait::Enter(){
    int spins = 0;
    while (isBusy.test_and_set()){
        spins++;
        if (spins == spinLimit){
            this_thread::yield();
            spins = 0;
        }
    }
}

void SpinWait::Exit(){
    isBusy.clear();
}
