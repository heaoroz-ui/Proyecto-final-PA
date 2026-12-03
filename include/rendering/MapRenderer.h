#ifndef MAP_RENDERER_H
#define MAP_RENDERER_H

#include "raylib.h"
#include <array>
#include "entities/Province.h"
#include "entities/Country.h" 
#include <vector>
#include "entities/Graph.h"
#include <iostream>
using namespace std;
class MapRenderer {
private:
    float scale;
    Vector2 offset;

    Color getCountryColor(int ownerId,const array<Country, 15>& countries) const;

    void drawPolygon(const vector<Vector2>& polygon,Color color) const;
public:
    MapRenderer(float scale, Vector2 offset);

    Vector2 worldToScreen(Vector2 point) const;

    void drawNuclei(const vector<Province>& provinces) const;

    // Dibuja las fronteras de todas las provincias
    void drawBorders(const vector<Province>& provinces) const;
    // Dibuja los polígonos de una provincia
    void drawBorder(const vector<vector<Vector2>>& borders)const;

    void drawProvinces(const vector<Province>& provinces,const array<Country, 15>& countries,int selectedProvinceId = -1) const;

    Vector2 screenToWorld(Vector2 point) const;
    int selectProvince(const vector<Province>& provinces) const;
    

    void drawConnections(const vector<Province>& provinces,const Graph& graph) const;
    
};

#endif