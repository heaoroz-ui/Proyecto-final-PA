#ifndef FACTORY_H
#define FACTORY_H

#include "buildings/Building.h"

class Factory : public Building {
public:
    Factory(int level = 1);

    Resources getCost() const override;
    Resources getProduction() const override;

    unique_ptr<Building> clone() const override;
};

#endif