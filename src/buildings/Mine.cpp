#include "buildings/Mine.h"

Mine::Mine(int level): Building("Mine", level, 2) {}

Resources Mine::getCost() const {
    return Resources(300, 0, 0, 50);
}

Resources Mine::getProduction() const {
    if (!isCompleted()) {
        return Resources();
    }

    return Resources(100*level, 0, 80 * level, 0);
}

unique_ptr<Building> Mine::clone() const {
    return make_unique<Mine>(*this);
}