#include "table.h"
#include <thread>
#include <stdexcept>
#include "philosopher.h"

Table::Table(int seatCount, int mealCount) : seatCount(seatCount), mealCount(mealCount), forks(seatCount) {
    if (seatCount < 2){
        throw runtime_error("За столом должно быть хотя бы два философа");
    }
    for (int seat = 0; seat < seatCount; seat++){
        forks[seat].SetNumber(seat + 1);
    }
}

void Table::Run(){
    Vector<Philosopher> philosophers(seatCount);
    for (int seat = 0; seat < seatCount; seat++){
        int leftFork = seat;
        int rightFork = (seat + 1) % seatCount;
        int lowerFork = min(leftFork, rightFork);
        int upperFork = max(leftFork, rightFork);
        philosophers[seat] = Philosopher(seat + 1, forks[lowerFork], forks[upperFork], console, mealCount);
    }
    Vector<thread> threads(seatCount);
    for (int seat = 0; seat < seatCount; seat++){
        threads[seat] = thread(&Philosopher::Dine, &philosophers[seat]);
    }
    for (int seat = 0; seat < seatCount; seat++){
        threads[seat].join();
    }
    console.Print("Все философы поели, взаимной блокировки не было");
}
