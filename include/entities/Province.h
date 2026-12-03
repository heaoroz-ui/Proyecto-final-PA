#ifndef PROVINCE_H
#define PROVINCE_H

#include <string>
#include <vector>
#include "raylib.h"
#include <memory>
#include "buildings/Building.h"
#include "geometry/Triangulator.h"
#include "entities/UnitGroup.h"
using namespace std;

class Province {
private:
    int id;
    string name;
    int ownerId;
    bool capital;
    float morale;

    Vector2 center;

    vector<vector<Vector2>> polygons;
    vector<int> neighbors;

    vector<Triangle> triangles;

    vector<unique_ptr<Building>> buildings;

    UnitGroup units;

public:
    Province();

    Province(int id, const string& name, int ownerId, bool capital, Vector2 center);

    int getId() const;
    string getName() const;
    int getOwnerId() const;
    bool isCapital() const;
    float getMorale() const;
    Vector2 getCenter() const;

    void setOwnerId(int ownerId);
    void setMorale(float morale);

    void addPolygon(const vector<Vector2>& polygon);
    void addNeighbor(int provinceId);

    const vector<vector<Vector2>>&getPolygons() const;

    const vector<int>& getNeighbors() const;

    
    void setCenter(Vector2 center);
    void setCapital(bool capital);

    void generateTriangles();
    const vector<Triangle>& getTriangles() const;

    bool containsPoint(Vector2 point) const;

    // Regla de tres
    Province(const Province& other);
    Province& operator=(const Province& other);
    ~Province();

    // Gestion de edificios
    void addBuilding(unique_ptr<Building> building);

    const vector<unique_ptr<Building>>& getBuildings() const;

    Resources getProduction() const;

    void updateBuildings();

    bool hasBuilding(const string& name) const;

    // Gestion de unidades
    const UnitGroup& getUnits() const;

    void addUnits(const UnitGroup& amount);

    void setUnits(const UnitGroup& amount);

    bool hasUnits() const;

    UnitGroup getUnitProduction() const;

    //????????
    Province(Province&& other) noexcept = default;
    Province& operator=(Province&& other) noexcept = default;
};

#endif