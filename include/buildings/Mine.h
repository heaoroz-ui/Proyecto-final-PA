#ifndef MINE_H
#define MINE_H

#include "buildings/Building.h"

class Mine : public Building {
public:
    Mine(int level = 1);

    Resources getCost() const override;
    Resources getProduction() const override;

    unique_ptr<Building> clone() const override;
};

#endif