#include <iostream>
#include <string>
#include "../common/vector.h"
#include "mutex_primitive.h"
#include "semaphore.h"
#include "barrier.h"
#include "spin_lock.h"
#include "spin_wait.h"
#include "monitor.h"
#include "race.h"
#include "benchmark.h"
#include "../common/arguments.h"

using namespace std;

void ShowRace(const string& title, Primitive& primitive, int racerCount, int stepCount){
    Race race(primitive, racerCount, stepCount);
    race.Run();
    cout << "== " << title << " ==\n";
    cout << "Символы: " << race.GetTrack() << "\n";
    cout << "Потоки:  " << race.GetAuthors() << "\n";
    cout << "Финиш:  ";
    const Vector<int>& finishers = race.GetFinishers();
    for (size_t index = 0; index < finishers.Size(); index++){
        cout << " " << static_cast<char>('A' + finishers[index]);
    }
    cout << "\n\n";
}

int main(int argc, char** argv){
    try {
        Arguments arguments(argc, argv);
        int racerCount = arguments.GetPositive(1, 4);
        int stepCount = arguments.GetPositive(2, 100000);
        int repeatCount = arguments.GetPositive(3, 5);
        if (racerCount > 26){
            throw runtime_error("Потоков должно быть не больше 26");
        }

        MutexPrimitive mutexPrimitive;
        Semaphore semaphore(1);
        Barrier barrier(racerCount);
        SpinLock spinLock;
        SpinWait spinWait;
        Monitor monitor;

        Vector<string> titles;
        Vector<Primitive*> primitives;
        titles.PushBack("Mutex");
        primitives.PushBack(&mutexPrimitive);
        titles.PushBack("Semaphore");
        primitives.PushBack(&semaphore);
        titles.PushBack("Barrier");
        primitives.PushBack(&barrier);
        titles.PushBack("SpinLock");
        primitives.PushBack(&spinLock);
        titles.PushBack("SpinWait");
        primitives.PushBack(&spinWait);
        titles.PushBack("Monitor");
        primitives.PushBack(&monitor);

        for (size_t index = 0; index < primitives.Size(); index++){
            ShowRace(titles[index], *primitives[index], racerCount, 15);
        }

        Benchmark benchmark(racerCount, stepCount, repeatCount);
        benchmark.PrintHeader();
        for (size_t index = 0; index < primitives.Size(); index++){
            benchmark.Measure(titles[index], *primitives[index]);
        }
    } catch (const exception& error){
        cerr << "Ошибка: " << error.what() << "\n";
        return 1;
    }
    return 0;
}
