#include "generator.h"

BirthGenerator::BirthGenerator(unsigned seed) : generator(seed) {
    surnames.PushBack("Иванова");
    surnames.PushBack("Петрова");
    surnames.PushBack("Смирнова");
    surnames.PushBack("Кузнецова");
    surnames.PushBack("Попова");
    names.PushBack("Анна");
    names.PushBack("Мария");
    names.PushBack("Елена");
    names.PushBack("Ольга");
    names.PushBack("Татьяна");
    patronymics.PushBack("Ивановна");
    patronymics.PushBack("Петровна");
    patronymics.PushBack("Сергеевна");
    patronymics.PushBack("Андреевна");
    patronymics.PushBack("Олеговна");
}

int BirthGenerator::RandomInt(int from, int to){
    uniform_int_distribution<int> distribution(from, to);
    return distribution(generator);
}

const string& BirthGenerator::Pick(const Vector<string>& words){
    int index = RandomInt(0, static_cast<int>(words.Size()) - 1);
    return words[index];
}

string BirthGenerator::RandomName(){
    string surname = Pick(surnames);
    string name = Pick(names);
    string patronymic = Pick(patronymics);
    return surname + " " + name + " " + patronymic;
}

Date BirthGenerator::RandomDate(int fromYear, int toYear){
    int day = RandomInt(1, 28);
    int month = RandomInt(1, 12);
    int year = RandomInt(fromYear, toYear);
    return Date(day, month, year);
}

Vector<Birth> BirthGenerator::Generate(int size){
    Vector<Birth> births(size);
    for (int index = 0; index < size; index++){
        int childYear = RandomInt(2000, 2025);
        Date childBirthday = RandomDate(childYear, childYear);
        Date motherBirthday = RandomDate(childYear - 45, childYear - 16);
        births[index] = Birth{RandomName(), motherBirthday, childBirthday};
    }
    return births;
}
