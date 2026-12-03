#include "entities/Country.h"
#include <algorithm>

using namespace std;

// Constructores

Country::Country(): id(-1), name(""), color(GRAY), capitalId(-1), controlledByPlayer(false) {}

Country::Country(int id, const string& name, Color color): id(id), name(name), color(color), capitalId(-1), controlledByPlayer(false),resources(1000, 500, 300, 200) {}

// Getters

int Country::getId() const {
    return id; 
}

string Country::getName() const {
    return name;
}

Color Country::getColor() const {
    return color;
}

int Country::getCapitalId() const {
    return capitalId;
}

bool Country::isControlledByPlayer() const {
    return controlledByPlayer;
}

const vector<int>& Country::getProvinces() const {
    return provinces;
}

// Setters

void Country::setCapitalId(int provinceId) {
    capitalId = provinceId;
}

void Country::setControlledByPlayer(bool value) {
    controlledByPlayer = value;
}

// Administracion de provincias

void Country::addProvince(int provinceId) {
    if (find(provinces.begin(), provinces.end(), provinceId)== provinces.end()) {
        provinces.push_back(provinceId);
    }
}

void Country::removeProvince(int provinceId) {
    auto it = find(provinces.begin(),provinces.end(), provinceId);

    if (it != provinces.end()) {
        provinces.erase(it);
    }
}

const Resources& Country::getResources() const {
    return resources;
}

void Country::addResources(const Resources& amount) {
    resources += amount;
}

bool Country::canAfford(const Resources& cost) const {
    return resources >= cost;
}

bool Country::spendResources(const Resources& amount) {
    if (!canAfford(amount)) {
        return false;
    }

    resources -= amount;
    return true;
}