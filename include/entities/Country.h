#ifndef COUNTRY_H
#define COUNTRY_H

#include <string>
#include <vector>
#include "entities/Resources.h"
#include "raylib.h"
using namespace std;

class Country {
private:
    int id;
    string name;
    Color color;
    int capitalId;

    vector<int> provinces;

    bool controlledByPlayer;

    Resources resources;

public:
    Country();

    Country(int id, const string& name,Color color);

    int getId() const;
    string getName() const;
    Color getColor() const;
    int getCapitalId() const;
    bool isControlledByPlayer() const;

    void setCapitalId(int provinceId);
    void setControlledByPlayer(bool value);

    void addProvince(int provinceId);
    void removeProvince(int provinceId);

    const vector<int>& getProvinces() const;

    // Gestion de recursos
    const Resources& getResources() const;

    void addResources(const Resources& amount);
    bool spendResources(const Resources& amount);
    bool canAfford(const Resources& cost) const;
};

#endif