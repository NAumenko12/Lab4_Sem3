#pragma once
#include <mutex>
#include <string>

using namespace std;

class Console{
private:
    mutex guard;

public:
    void Print(const string& line);
};
