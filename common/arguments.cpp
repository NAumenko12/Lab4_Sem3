#include "arguments.h"
#include <stdexcept>

Arguments::Arguments(int count, char** values) : count(count), values(values) {}

int Arguments::GetPositive(int index, int defaultValue) const{
    if (index >= count){
        return defaultValue;
    }
    int value = 0;
    try {
        value = stoi(values[index]);
    } catch (const logic_error&){
        throw runtime_error("Аргумент " + to_string(index) + " не является числом");
    }
    if (value <= 0){
        throw runtime_error("Аргумент " + to_string(index) + " должен быть больше нуля");
    }
    return value;
}

string Arguments::GetText(int index, const string& defaultValue) const{
    if (index >= count){
        return defaultValue;
    }
    return values[index];
}
