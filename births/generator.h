#pragma once
#include <random>
#include <string>
#include "../common/vector.h"
#include "birth.h"

using namespace std;

class BirthGenerator{
private:
    mt19937 generator;
    Vector<string> surnames;
    Vector<string> names;
    Vector<string> patronymics;

    int RandomInt(int from, int to);
    const string& Pick(const Vector<string>& words);
    string RandomName();
    Date RandomDate(int fromYear, int toYear);

public:
    explicit BirthGenerator(unsigned seed);
    Vector<Birth> Generate(int size);
};
