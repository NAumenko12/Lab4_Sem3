#pragma once

class AgeStats{
private:
    long long ageSum = 0;
    int count = 0;

public:
    void Add(int age);
    void Merge(const AgeStats& other);
    double Average() const;
    int GetCount() const;
};
