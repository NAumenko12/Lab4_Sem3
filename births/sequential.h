#pragma once
#include "processor.h"

class SequentialProcessor : public Processor{
public:
    AgeStats Process(const Vector<Birth>& births, const Period& period) const override;
};
