#ifndef RESOURCES_H
#define RESOURCES_H

#include <iostream>
using namespace std;

class Resources {
private:
    int money;
    int food;
    int iron;
    int industry;

public:
    Resources(int money = 0, int food = 0,int iron = 0, int industry = 0);

    // Getters
    int getMoney() const;
    int getFood() const;
    int getIron() const;
    int getIndustry() const;

    // Sobrecarga de operadores
    Resources operator+(const Resources& other) const;
    Resources operator-(const Resources& other) const;

    Resources& operator+=(const Resources& other);
    Resources& operator-=(const Resources& other);

    bool operator>=(const Resources& other) const;

    friend ostream& operator<<(ostream& os, const Resources& resources);
};

#endif