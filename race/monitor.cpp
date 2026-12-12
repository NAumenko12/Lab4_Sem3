#include "monitor.h"
#include <stdexcept>

void Monitor::Enter(){
    unique_lock<mutex> lock(guard);
    thread::id me = this_thread::get_id();
    if (owner == me){
        depth++;
        return;
    }
    while (depth > 0){
        freed.wait(lock);
    }
    owner = me;
    depth = 1;
}

void Monitor::Exit(){
    unique_lock<mutex> lock(guard);
    if (owner != this_thread::get_id()){
        throw runtime_error("Монитор освобождает поток, который его не захватывал");
    }
    depth--;
    if (depth > 0){
        return;
    }
    owner = thread::id();
    freed.notify_one();
}
