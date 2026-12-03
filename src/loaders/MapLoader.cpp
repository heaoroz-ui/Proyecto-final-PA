#include "loaders/MapLoader.h"
#include <fstream>
#include <iostream>
#include <stdexcept>

using namespace std;

void MapLoader::loadMap(array<Country, 15>& countries,vector<Province>& provinces) {

    countries = {};
    provinces.clear();

    loadCountries(countries);
    loadProvinces(countries, provinces);
    loadCenters(countries, provinces);
    loadGeometry(provinces);

    cout << "Mapa cargado correctamente" << endl;
}

int MapLoader::findCountry(const array<Country, 15>& countries,const string& name) {

    for (const Country& country : countries) {
        if (country.getName() == name) {
            return country.getId();
        }
    }

    throw runtime_error("Pais no encontrado: " + name);
}

int MapLoader::findProvince(const vector<Province>& provinces,const string& name) {

    for (const Province& province : provinces) {
        if (province.getName() == name) {
            return province.getId();
        }
    }

    throw runtime_error("Provincia no encontrada: " + name);
}
void MapLoader::loadCountries(array<Country, 15>& countries) {

    ifstream file("data/paises.txt");

    if (!file.is_open()) {
        throw runtime_error("No se pudo abrir paises.txt");
    }

    string name, hexColor;
    int id = 0;

    while (file >> name >> hexColor) {

        if (id >= countries.size()) {
            throw runtime_error("Demasiados paises");
        }

        if (hexColor.front() == '#') {
            hexColor.erase(0, 1);
        }

        unsigned int hex = stoul(hexColor, nullptr, 16);

        Color color = {
            (unsigned char)((hex >> 16) & 255),
            (unsigned char)((hex >> 8) & 255),
            (unsigned char)(hex & 255),
            255
        };

        countries[id] = Country(id, name, color);

        id++;
    }

    if (id != countries.size()) {
        throw runtime_error("Cantidad incorrecta de paises");
    }

    cout << "Paises cargados: " << id << endl;
}

void MapLoader::loadProvinces(array<Country, 15>& countries,vector<Province>& provinces) {

    ifstream file("data/provincias.txt");

    if (!file.is_open()) {
        throw runtime_error("No se pudo abrir provincias.txt");
    }

    string countryName, provinceName;

    while (file >> countryName >> provinceName) {

        int ownerId = findCountry(countries, countryName);
        int id = provinces.size();

        provinces.emplace_back(
            id,
            provinceName,
            ownerId,
            false,
            Vector2{0, 0}
        );

        countries[ownerId].addProvince(id);
    }

    cout << "Provincias cargadas: " << provinces.size() << endl;
}

void MapLoader::loadCenters(
    array<Country, 15>& countries,
    vector<Province>& provinces) {

    ifstream file("data/nucleos.txt");

    if (!file.is_open()) {
        throw runtime_error("No se pudo abrir nucleos.txt");
    }

    string countryName, provinceName;
    float x, y;
    bool capital;
    int count = 0;

    while (file >> countryName >> provinceName >> x >> y >> capital) {

        int countryId = findCountry(countries, countryName);
        int provinceId = findProvince(provinces, provinceName);

        if (provinces[provinceId].getOwnerId() != countryId) {
            throw runtime_error(
                "La provincia no pertenece al pais: " + provinceName
            );
        }

        provinces[provinceId].setCenter({x, y});
        provinces[provinceId].setCapital(capital);

        if (capital) {
            countries[countryId].setCapitalId(provinceId);
        }

        count++;
    }

    if (count != provinces.size()) {
        throw runtime_error("Cantidad incorrecta de nucleos");
    }

    cout << "Nucleos cargados: " << count << endl;
}

void MapLoader::loadGeometry(vector<Province>& provinces) {

    ifstream file("data/geometria.txt");

    if (!file.is_open()) {
        throw runtime_error("No se pudo abrir geometria.txt");
    }

    string name;
    int polygonCount;
    int count = 0;

    while (file >> name >> polygonCount) {

        int id = findProvince(provinces, name);

        if (polygonCount <= 0) {
            throw runtime_error("Cantidad invalida de poligonos");
        }

        for (int i = 0; i < polygonCount; i++) {

            int vertexCount;

            if (!(file >> vertexCount) || vertexCount < 3) {
                throw runtime_error("Poligono invalido: " + name);
            }

            vector<Vector2> polygon;

            polygon.reserve(vertexCount);

            for (int j = 0; j < vertexCount; j++) {

                Vector2 point;

                if (!(file >> point.x >> point.y)) {
                    throw runtime_error("Vertice invalido: " + name);
                }

                polygon.push_back(point);
            }

            provinces[id].addPolygon(polygon);
        }

        count++;
    }

    cout << "Geometrias cargadas: " << count << endl;
}