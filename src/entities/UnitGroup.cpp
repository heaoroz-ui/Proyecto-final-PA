#include "entities/UnitGroup.h"
#include <stdexcept>

UnitGroup::UnitGroup(int basicUnits, int specialUnits): basicUnits(basicUnits), specialUnits(specialUnits) {

    if (basicUnits < 0 || specialUnits < 0) {
        throw invalid_argument("Cantidad negativa de unidades");
    }
}

int UnitGroup::getBasicUnits() const {
    return basicUnits;
}

int UnitGroup::getSpecialUnits() const {
    return specialUnits;
}

int UnitGroup::getTotalUnits() const {
    return basicUnits + specialUnits;
}

bool UnitGroup::isEmpty() const {
    return getTotalUnits() == 0;
}

UnitGroup UnitGroup::operator+(const UnitGroup& other) const {
    return UnitGroup(
        basicUnits + other.basicUnits,
        specialUnits + other.specialUnits
    );
}

UnitGroup& UnitGroup::operator+=(const UnitGroup& other) {
    basicUnits += other.basicUnits;
    specialUnits += other.specialUnits;

    return *this;
}

ostream& operator<<(ostream& os, const UnitGroup& group) {
    os << "Unidades basicas: " << group.basicUnits
       << " | Unidades especiales: " << group.specialUnits;

    return os;
}
int UnitGroup::getScore()const{
    return basicUnits + specialUnits * 5;
}