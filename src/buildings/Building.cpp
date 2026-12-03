#include "buildings/Building.h"

Building::Building(const string& name,int level,   int weeksRemaining): name(name),  level(level), weeksRemaining(weeksRemaining) {}

// Getters

string Building::getName() const {
    return name;
}

int Building::getLevel() const {
    return level;
}

int Building::getWeeksRemaining() const {
    return weeksRemaining;
}

// Estado del edificio

bool Building::isCompleted() const {
    return weeksRemaining == 0;
}

void Building::updateWeek() {
    if (weeksRemaining > 0) {
        weeksRemaining--;
    }
}
UnitGroup Building::getUnitProduction() const {
    return UnitGroup(0, 0);
}