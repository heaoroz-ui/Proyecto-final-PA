#include "buildings/Factory.h"

Factory::Factory(int level): Building("Factory", level, 3) {}

Resources Factory::getCost() const {return Resources(500, 0, 150, 100);
}

Resources Factory::getProduction() const {
    if (!isCompleted()) {
        return Resources();
    }

    return Resources(300 * level,0, 0, 100*level);
}

unique_ptr<Building> Factory::clone() const {
    return make_unique<Factory>(*this);
}