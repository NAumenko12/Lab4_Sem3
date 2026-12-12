#pragma once
#include "../common/vector.h"
#include "birth.h"
#include "period.h"
#include "age_stats.h"

using namespace std;

class Processor{
protected:
    AgeStats ProcessRange(const Vector<Birth>& births, const Period& period, size_t begin, size_t end) const;

public:
    virtual ~Processor() = default;
    virtual AgeStats Process(const Vector<Birth>& births, const Period& period) const = 0;
};
