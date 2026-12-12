#include <iostream>
#include "table.h"
#include "../common/arguments.h"

using namespace std;

int main(int argc, char** argv){
    try {
        Arguments arguments(argc, argv);
        int seatCount = arguments.GetPositive(1, 5);
        int mealCount = arguments.GetPositive(2, 3);
        Table table(seatCount, mealCount);
        table.Run();
    } catch (const exception& error){
        cerr << "Ошибка: " << error.what() << "\n";
        return 1;
    }
    return 0;
}
