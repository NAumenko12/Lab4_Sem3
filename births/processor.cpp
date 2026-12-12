#include "processor.h"

AgeStats Processor::ProcessRange(const Vector<Birth>& births, const Period& period, size_t begin, size_t end) const{
    AgeStats stats;
    for (size_t index = begin; index < end; index++){
        const Birth& birth = births[index];
        if (!period.Contains(birth.childBirthday)){
            continue;
        }
        int age = birth.motherBirthday.YearsUntil(birth.childBirthday);
        stats.Add(age);
    }
    return stats;
}
