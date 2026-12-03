#include "entities/Province.h"
#include <algorithm>

using namespace std;

// Constructores

Province::Province(): id(-1), name(""), ownerId(-1),capital(false), morale(100.0f),center{0.0f, 0.0f} {}

Province::Province(int id, const string& name,int ownerId, bool capital,Vector2 center): id(id), name(name), ownerId(ownerId),  capital(capital), morale(100.0f),  center(center) {}

Province::Province(const Province& other)
    : id(other.id),
      name(other.name),
      ownerId(other.ownerId),
      capital(other.capital),
      morale(other.morale),
      center(other.center),
      polygons(other.polygons),
      neighbors(other.neighbors),
      triangles(other.triangles),
      units(other.units) {

    for (const auto& building : other.buildings) {
        buildings.push_back(building->clone());
    }
}
Province::~Province() = default;
// Getters

int Province::getId() const {
    return id;
}

string Province::getName() const {
    return name;
}

int Province::getOwnerId() const {
    return ownerId;
}

bool Province::isCapital() const {
    return capital;
}

float Province::getMorale() const {
    return morale;
}

Vector2 Province::getCenter() const {
    return center;
}

const vector<vector<Vector2>>&Province::getPolygons() const {
    return polygons;
}

const vector<int>& Province::getNeighbors() const {
    return neighbors;
}

// Setters

void Province::setOwnerId(int ownerId) {
    this->ownerId = ownerId;
}

void Province::setMorale(float morale) {
    this->morale = clamp(morale, 0.0f, 100.0f);
}

// Geometria

void Province::addPolygon(const vector<Vector2>& polygon) {
    polygons.push_back(polygon);
}

// Vecinos

void Province::addNeighbor(int provinceId) {
    if (provinceId == id) {
        return;
    }

    if (find(neighbors.begin(), neighbors.end(), provinceId)
        == neighbors.end()) {
        neighbors.push_back(provinceId);
    }
}
void Province::setCenter(Vector2 center) {
    this->center = center;
}

void Province::setCapital(bool capital) {
    this->capital = capital;
}
void Province::generateTriangles() {
    triangles.clear();

    for (const auto& polygon : polygons) {
        vector<Triangle> result =Triangulator::triangulate(polygon);

        triangles.insert(
            triangles.end(),
            result.begin(),
            result.end()
        );
    }
}

const vector<Triangle>& Province::getTriangles() const {
    return triangles;
}

bool Province::containsPoint(Vector2 point) const {
    for (const auto& triangle : triangles) {
        if (CheckCollisionPointTriangle(
                point,
                triangle.a,
                triangle.b,
                triangle.c)) {
            return true;
        }
    }

    return false;
}

void Province::addBuilding(unique_ptr<Building> building) {
    buildings.push_back(move(building));
}

const vector<unique_ptr<Building>>& Province::getBuildings() const {
    return buildings;
}
Resources Province::getProduction() const {
    Resources total;
 
    for (const auto& building : buildings) {
        total += building->getProduction();
    }

    return total;
}

void Province::updateBuildings() {
    for (auto& building : buildings) {
        building->updateWeek();
    }
}

bool Province::hasBuilding(const string& name) const {
    for (const auto& building : buildings) {
        if (building->getName() == name) {
            return true;
        }
    }

    return false;
}
const UnitGroup& Province::getUnits() const {
    return units;
}

void Province::addUnits(const UnitGroup& amount) {
    units += amount;
}

void Province::setUnits(const UnitGroup& amount) {
    units = amount;
}

bool Province::hasUnits() const {
    return !units.isEmpty();
}


Province& Province::operator=(const Province& other) {
    if (this == &other) {
        return *this;
    }

    vector<unique_ptr<Building>> newBuildings;

    for (const auto& building : other.buildings) {
        newBuildings.push_back(building->clone());
    }

    id = other.id;
    name = other.name;
    ownerId = other.ownerId;
    capital = other.capital;
    morale = other.morale;
    center = other.center;
    polygons = other.polygons;
    neighbors = other.neighbors;
    triangles = other.triangles;
    units = other.units;

    buildings = move(newBuildings);

    return *this;
}

UnitGroup Province::getUnitProduction() const {

    UnitGroup total(0, 0);

    for (const auto& building : buildings) {

        total += building->getUnitProduction();
    }

    return total;
}