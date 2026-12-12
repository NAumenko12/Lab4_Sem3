#include "parallel.h"
#include <thread>
#include <functional>

ParallelProcessor::ParallelProcessor(int threadCount) : threadCount(threadCount) {}

void ParallelProcessor::RunWorker(const Vector<Birth>& births, const Period& period, size_t begin, size_t end, AgeStats& stats) const{
    stats = ProcessRange(births, period, begin, end);
}

AgeStats ParallelProcessor::Process(const Vector<Birth>& births, const Period& period) const{
    Vector<AgeStats> parts(threadCount);
    Vector<thread> workers(threadCount);
    size_t chunk = births.Size() / threadCount;
    for (int worker = 0; worker < threadCount; worker++){
        size_t begin = worker * chunk;
        size_t end = begin + chunk;
        if (worker == threadCount - 1){
            end = births.Size();
        }
        workers[worker] = thread(&ParallelProcessor::RunWorker, this, cref(births), cref(period), begin, end, ref(parts[worker]));
    }
    for (int worker = 0; worker < threadCount; worker++){
        workers[worker].join();
    }
    AgeStats total;
    for (int worker = 0; worker < threadCount; worker++){
        total.Merge(parts[worker]);
    }
    return total;
}
