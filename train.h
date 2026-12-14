#pragma once
#include <iostream>
#include <string>

class TRAIN {
    std::wstring city;
    int number;
    int minutes;
public:
    TRAIN();
    TRAIN(const std::wstring& place, int n, int time);
    TRAIN(const TRAIN& other);
    ~TRAIN();

    const std::wstring& getCity() const;
    int getNumber() const;
    int getMinutes() const;
    void setCity(const std::wstring& place);
    void setNumber(int n);
    void setMinutes(int time);
};

int readTime(std::wistream& in);
std::wistream& operator>>(std::wistream& in, TRAIN& train);
std::wostream& operator<<(std::wostream& out, const TRAIN& train);
