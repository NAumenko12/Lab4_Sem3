#pragma once
#include <string>

using namespace std;

class Arguments{
private:
    int count;
    char** values;

public:
    Arguments(int count, char** values);
    int GetPositive(int index, int defaultValue) const;
    string GetText(int index, const string& defaultValue) const;
};
