#include "philosopher.h"
#include <unistd.h>

Philosopher::Philosopher(int number, Fork& firstFork, Fork& secondFork, Console& console, int mealCount): number(number), firstFork(&firstFork), secondFork(&secondFork), console(&console), mealCount(mealCount), generator(number) {}

void Philosopher::Say(const string& text){
    console->Print("Философ " + to_string(number) + " " + text);
}

void Philosopher::Pause(){
    uniform_int_distribution<int> milliseconds(10, 50);
    usleep(milliseconds(generator) * 1000);
}

void Philosopher::Think(){
    Say("думает");
    Pause();
}

void Philosopher::Eat(int meal){
    firstFork->Take();
    secondFork->Take();
    string forks = to_string(firstFork->GetNumber()) + " и " + to_string(secondFork->GetNumber());
    Say("взял вилки " + forks + " и ест (обед " + to_string(meal) + " из " + to_string(mealCount) + ")");
    Pause();
    Say("положил вилки " + forks);
    secondFork->Put();
    firstFork->Put();
}

void Philosopher::Dine(){
    for (int meal = 1; meal <= mealCount; meal++){
        Think();
        Eat(meal);
    }
    Say("наелся и вышел из-за стола");
}
