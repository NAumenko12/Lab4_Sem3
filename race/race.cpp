#include "race.h"
#include <thread>
#include <random>

Race::Race(Primitive& primitive, int racerCount, int stepCount) : primitive(primitive), racerCount(racerCount), stepCount(stepCount) {}

void Race::WaitForStart(){
    unique_lock<mutex> lock(gateGuard);
    while (!isGateOpen){
        gateOpened.wait(lock);
    }
}

void Race::OpenGate(){
    unique_lock<mutex> lock(gateGuard);
    isGateOpen = true;
    gateOpened.notify_all();
}

void Race::RunRacer(int racer){
    random_device device;
    mt19937 generator(device());
    uniform_int_distribution<int> symbols(33, 126);
    WaitForStart();
    for (int step = 0; step < stepCount; step++){
        char symbol = static_cast<char>(symbols(generator));
        primitive.Enter();
        track.push_back(symbol);
        authors.push_back(static_cast<char>('A' + racer));
        primitive.Exit();
    }
    primitive.Enter();
    finishers.PushBack(racer);
    primitive.Exit();
}

void Race::Run(){
    track.clear();
    authors.clear();
    finishers = Vector<int>();
    isGateOpen = false;
    Vector<thread> racers(racerCount);
    for (int racer = 0; racer < racerCount; racer++){
        racers[racer] = thread(&Race::RunRacer, this, racer);
    }
    OpenGate();
    for (int racer = 0; racer < racerCount; racer++){
        racers[racer].join();
    }
}

bool Race::IsComplete() const{
    size_t expected = static_cast<size_t>(racerCount) * stepCount;
    if (track.size() != expected){
        return false;
    }
    return finishers.Size() == static_cast<size_t>(racerCount);
}

const string& Race::GetTrack() const{
    return track;
}

const string& Race::GetAuthors() const{
    return authors;
}

const Vector<int>& Race::GetFinishers() const{
    return finishers;
}
