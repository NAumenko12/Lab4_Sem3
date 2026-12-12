#pragma once
#include "date.h"

class Period{
private:
    Date from;
    Date to;

public:
    Period(const Date& from, const Date& to);
    bool Contains(const Date& date) const;
};
