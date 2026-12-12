#include "benchmark.h"
#include <iostream>
#include <iomanip>
#include "race.h"
#include "../common/stopwatch.h"

Benchmark::Benchmark(int racerCount, int stepCount, int repeatCount) : racerCount(racerCount), stepCount(stepCount), repeatCount(repeatCount) {}

void Benchmark::PrintHeader() const{
    cout << "Бенчмарк: потоков " << racerCount << ", символов на поток " << stepCount << ", повторов " << repeatCount << "\n";
    cout << "Примитив         мин, мс    сред, мс    макс, мс  проверка\n";
}

void Benchmark::Measure(const string& title, Primitive& primitive) const{
    Race race(primitive, racerCount, stepCount);
    Stopwatch stopwatch;
    double total = 0;
    double fastest = 0;
    double slowest = 0;
    bool isCorrect = true;
    for (int repeat = 0; repeat < repeatCount; repeat++){
        stopwatch.Start();
        race.Run();
        double elapsed = stopwatch.ElapsedMs();
        total += elapsed;
        if (repeat == 0 || elapsed < fastest){
            fastest = elapsed;
        }
        if (elapsed > slowest){
            slowest = elapsed;
        }
        if (!race.IsComplete()){
            isCorrect = false;
        }
    }
    double average = total / repeatCount;
    string verdict = "ошибка";
    if (isCorrect){
        verdict = "ok";
    }
    cout << left << setw(12) << title << right << fixed << setprecision(2) << setw(12) << fastest << setw(12) << average << setw(12) << slowest << "  " << verdict << "\n";
}
