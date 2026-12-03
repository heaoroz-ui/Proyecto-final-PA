#include "buildings/Farm.h"

Farm::Farm(int level): Building("Farm", level, 1) {}

Resources Farm::getCost() const {
    return Resources(200, 0, 50, 20);
}

Resources Farm::getProduction() const {
    if (!isCompleted()) {
        return Resources();
    }

    return Resources(100*level, 100 * level, 0, 0);
}

unique_ptr<Building> Farm::clone() const {
    return make_unique<Farm>(*this);
}