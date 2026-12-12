#include "date.h"
#include <sstream>
#include <iomanip>
#include <stdexcept>

Date::Date() : day(1), month(1), year(2000) {}

Date::Date(int day, int month, int year) : day(day), month(month), year(year) {}

bool Date::IsLeapYear(int year){
    if (year % 400 == 0){
        return true;
    }
    if (year % 100 == 0){
        return false;
    }
    return year % 4 == 0;
}

int Date::DaysInMonth(int month, int year){
    if (month == 2 && IsLeapYear(year)){
        return 29;
    }
    if (month == 2){
        return 28;
    }
    if (month == 4 || month == 6 || month == 9 || month == 11){
        return 30;
    }
    return 31;
}

Date Date::Parse(const string& text){
    istringstream stream(text);
    int day = 0;
    int month = 0;
    int year = 0;
    char firstDot = ' ';
    char secondDot = ' ';
    stream >> day >> firstDot >> month >> secondDot >> year;
    if (stream.fail() || firstDot != '.' || secondDot != '.'){
        throw runtime_error("Дата '" + text + "' должна быть в формате ДД.ММ.ГГГГ");
    }
    if (month < 1 || month > 12){
        throw runtime_error("В дате '" + text + "' нет такого месяца");
    }
    if (day < 1 || day > DaysInMonth(month, year)){
        throw runtime_error("В дате '" + text + "' нет такого дня");
    }
    return Date(day, month, year);
}

bool Date::IsBefore(const Date& other) const{
    if (year != other.year){
        return year < other.year;
    }
    if (month != other.month){
        return month < other.month;
    }
    return day < other.day;
}

int Date::YearsUntil(const Date& later) const{
    int years = later.year - year;
    Date birthdayThatYear(day, month, later.year);
    if (later.IsBefore(birthdayThatYear)){
        years--;
    }
    return years;
}

string Date::ToString() const{
    ostringstream stream;
    stream << setfill('0') << setw(2) << day << "." << setw(2) << month << "." << year;
    return stream.str();
}
