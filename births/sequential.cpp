#include "sequential.h"

AgeStats SequentialProcessor::Process(const Vector<Birth>& births, const Period& period) const{
    return ProcessRange(births, period, 0, births.Size());
}
