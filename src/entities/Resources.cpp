#include "entities/Resources.h"

Resources::Resources(int money, int food,int iron, int industry): money(money), food(food),iron(iron), industry(industry) {}

// Getters

int Resources::getMoney() const {
    return money;
}

int Resources::getFood() const {
    return food;
}

int Resources::getIron() const {
    return iron;
}

int Resources::getIndustry() const {
    return industry;
}

// Operadores

Resources Resources::operator+(const Resources& other) const {
    return Resources(
        money + other.money,
        food + other.food,
        iron + other.iron,
        industry + other.industry
    );
}

Resources Resources::operator-(const Resources& other) const {
    return Resources(
        money - other.money,
        food - other.food,
        iron - other.iron,
        industry - other.industry
    );
}

Resources& Resources::operator+=(const Resources& other) {
    money += other.money;
    food += other.food;
    iron += other.iron;
    industry += other.industry;

    return *this;
}

Resources& Resources::operator-=(const Resources& other) {
    money -= other.money;
    food -= other.food;
    iron -= other.iron;
    industry -= other.industry;

    return *this;
}

bool Resources::operator>=(const Resources& other) const {
    return money >= other.money &&
           food >= other.food &&
           iron >= other.iron &&
           industry >= other.industry;
}

ostream& operator<<(ostream& os, const Resources& resources) {
    os << "Dinero: " << resources.money
       << " | Alimentos: " << resources.food
       << " | Hierro: " << resources.iron
       << " | Industria: " << resources.industry;

    return os;
}