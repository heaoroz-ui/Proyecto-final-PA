#ifndef MAPLOADER_H
#define MAPLOADER_H

#include <array>
#include <vector>
#include <string>
#include "entities/Country.h"
#include "entities/Province.h"

using namespace std;

class MapLoader {
private:
    static void loadCountries(array<Country, 15>& countries);

    static void loadProvinces(array<Country, 15>& countries,vector<Province>& provinces);

    static void loadCenters(array<Country, 15>& countries,vector<Province>& provinces);

    static void loadGeometry(vector<Province>& provinces);

    static int findCountry(const array<Country, 15>& countries,const string& name);

    static int findProvince(const vector<Province>& provinces,const string& name);

public:
    static void loadMap(array<Country, 15>& countries,vector<Province>& provinces);
};

#endif