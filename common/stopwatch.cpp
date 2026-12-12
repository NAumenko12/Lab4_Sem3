#include "stopwatch.h"

void Stopwatch::Start(){
    clock_gettime(CLOCK_MONOTONIC, &start);
}

double Stopwatch::ElapsedMs() const{
    timespec now{};
    clock_gettime(CLOCK_MONOTONIC, &now);
    double seconds = now.tv_sec - start.tv_sec;
    double nanoseconds = now.tv_nsec - start.tv_nsec;
    return seconds * 1000.0 + nanoseconds / 1000000.0;
}
