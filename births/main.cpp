#include <iostream>
#include <iomanip>
#include <string>
#include "../common/vector.h"
#include "date.h"
#include "period.h"
#include "generator.h"
#include "sequential.h"
#include "parallel.h"
#include "../common/arguments.h"
#include "../common/stopwatch.h"

using namespace std;

void PrintExamples(const Vector<Birth>& births, size_t limit){
    cout << "Первые записи массива:\n";
    for (size_t index = 0; index < births.Size() && index < limit; index++){
        const Birth& birth = births[index];
        cout << "  " << birth.motherName << ", родилась " << birth.motherBirthday.ToString() << ", ребёнок " << birth.childBirthday.ToString() << "\n";
    }
}

AgeStats MeasureProcessor(const string& title, const Processor& processor, const Vector<Birth>& births, const Period& period){
    Stopwatch stopwatch;
    stopwatch.Start();
    AgeStats stats = processor.Process(births, period);
    double elapsed = stopwatch.ElapsedMs();
    cout << fixed << setprecision(3);
    cout << title << ": " << elapsed << " мс, найдено " << stats.GetCount() << ", средний возраст " << stats.Average() << "\n";
    return stats;
}

int main(int argc, char** argv){
    try {
        Arguments arguments(argc, argv);
        int size = arguments.GetPositive(1, 1000000);
        int threadCount = arguments.GetPositive(2, 4);
        Date from = Date::Parse(arguments.GetText(3, "01.01.2010"));
        Date to = Date::Parse(arguments.GetText(4, "31.12.2015"));
        Period period(from, to);

        BirthGenerator generator(42);
        Vector<Birth> births = generator.Generate(size);
        cout << "Размер массива: " << size << ", потоков: " << threadCount << "\n";
        cout << "Период родов: " << from.ToString() << " - " << to.ToString() << "\n";
        PrintExamples(births, 3);

        SequentialProcessor sequential;
        ParallelProcessor parallel(threadCount);
        AgeStats single = MeasureProcessor("Без потоков", sequential, births, period);
        AgeStats multi = MeasureProcessor("С потоками ", parallel, births, period);
        if (single.GetCount() != multi.GetCount()){
            throw runtime_error("Результаты без потоков и с потоками не совпали");
        }
        cout << "Средний возраст женщин, родивших в период: " << multi.Average() << " лет\n";
    } catch (const exception& error){
        cerr << "Ошибка: " << error.what() << "\n";
        return 1;
    }
    return 0;
}
