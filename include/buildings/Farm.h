#ifndef FARM_H
#define FARM_H

#include "buildings/Building.h"

class Farm : public Building {
public:
    Farm(int level = 1);

    Resources getCost() const override;
    Resources getProduction() const override;

    unique_ptr<Building> clone() const override;
};

#endif