#ifndef BUILDING_H
#define BUILDING_H

#include <string>
#include <memory>
#include "entities/Resources.h"
#include "../entities/UnitGroup.h"


using namespace std;

class Building {
protected:
    string name;
    int level;
    int weeksRemaining;

public:
    Building(const string& name, int level, int weeksRemaining);

    virtual ~Building() = default;

    // Getters
    string getName() const;
    int getLevel() const;
    int getWeeksRemaining() const;

    // Estado del edificio
    bool isCompleted() const;
    void updateWeek();

    // Metodos virtuales puros
    virtual Resources getCost() const = 0;
    virtual Resources getProduction() const = 0;

    virtual unique_ptr<Building> clone() const = 0;

    virtual UnitGroup getUnitProduction() const;
};

#endif