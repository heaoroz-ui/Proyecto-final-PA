#ifndef WORKSHOP_H
#define WORKSHOP_H

#include "buildings/Building.h"

class Workshop : public Building {
private:
    const int BASIC_PER_LEVEL = 100;
    const int SPECIAL_PER_LEVEL = 100;
public:
    Workshop(int level = 1);

    Resources getCost() const override;
    Resources getProduction() const override;

    unique_ptr<Building> clone() const override;

    UnitGroup getUnitProduction() const override;
};

#endif