#include "period.h"
#include <stdexcept>

Period::Period(const Date& from, const Date& to) : from(from), to(to) {
    if (to.IsBefore(from)){
        throw runtime_error("Начало периода позже его конца");
    }
}

bool Period::Contains(const Date& date) const{
    if (date.IsBefore(from)){
        return false;
    }
    return !to.IsBefore(date);
}
