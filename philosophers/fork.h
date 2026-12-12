#pragma once
#include <mutex>

using namespace std;

class Fork{
private:
    mutex guard;
    int number = 0;

public:
    void SetNumber(int newNumber);
    void Take();
    void Put();
    int GetNumber() const;
};
