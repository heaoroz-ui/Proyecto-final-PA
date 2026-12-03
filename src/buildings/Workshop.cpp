#include "buildings/Workshop.h"

Workshop::Workshop(int level): Building("Workshop", level, 2) {}

Resources Workshop::getCost() const {
    return Resources(400, 0, 100, 100);
}

Resources Workshop::getProduction() const {
    if (!isCompleted()) {
        return Resources();
    }

    return Resources(30*level, 0, 0, 50*level);
}

unique_ptr<Building> Workshop::clone() const {
    return make_unique<Workshop>(*this);
}

UnitGroup Workshop::getUnitProduction() const {

    if (!isCompleted()) {
        return UnitGroup(0, 0);
    }

    return UnitGroup(BASIC_PER_LEVEL * level,SPECIAL_PER_LEVEL * level);
}