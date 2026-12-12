#include "age_stats.h"

void AgeStats::Add(int age){
    ageSum += age;
    count++;
}

void AgeStats::Merge(const AgeStats& other){
    ageSum += other.ageSum;
    count += other.count;
}

double AgeStats::Average() const{
    if (count == 0){
        return 0;
    }
    return static_cast<double>(ageSum) / count;
}

int AgeStats::GetCount() const{
    return count;
}
