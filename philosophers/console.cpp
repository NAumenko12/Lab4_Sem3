#include "console.h"
#include <iostream>

void Console::Print(const string& line){
    lock_guard<mutex> lock(guard);
    cout << line << "\n";
}
