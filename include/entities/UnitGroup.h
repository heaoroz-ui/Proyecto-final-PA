#ifndef UNITGROUP_H
#define UNITGROUP_H

#include <iostream>
using namespace std;

class UnitGroup {
private:
    int basicUnits;
    int specialUnits;

public:
    UnitGroup(int basicUnits = 0, int specialUnits = 0);

    // Getters
    int getBasicUnits() const;
    int getSpecialUnits() const;
    int getTotalUnits() const;

    bool isEmpty() const;
    int getScore() const;

    // Sobrecarga de operadores
    UnitGroup operator+(const UnitGroup& other) const;

    UnitGroup& operator+=(const UnitGroup& other);

    friend ostream& operator<<(ostream& os,const UnitGroup& group);
};

#endif
