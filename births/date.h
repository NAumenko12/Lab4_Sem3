#pragma once
#include <string>

using namespace std;

class Date{
private:
    int day;
    int month;
    int year;

    static bool IsLeapYear(int year);
    static int DaysInMonth(int month, int year);

public:
    Date();
    Date(int day, int month, int year);
    static Date Parse(const string& text);
    bool IsBefore(const Date& other) const;
    int YearsUntil(const Date& later) const;
    string ToString() const;
};
