#pragma once
#include "processor.h"

class ParallelProcessor : public Processor{
private:
    int threadCount;

    void RunWorker(const Vector<Birth>& births, const Period& period, size_t begin, size_t end, AgeStats& stats) const;

public:
    explicit ParallelProcessor(int threadCount);
    AgeStats Process(const Vector<Birth>& births, const Period& period) const override;
};
