#ifndef TRIANGULATOR_H
#define TRIANGULATOR_H

#include <vector>
#include "raylib.h"
#include "geometry/Triangle.h"
using namespace std;
class Triangulator {
private:
    static double cross(Vector2 a, Vector2 b, Vector2 c);

    static double signedArea(const vector<Vector2>& polygon);

    

public:
    static vector<Triangle> triangulate(const vector<Vector2>& polygon);
    static bool pointInTriangle(Vector2 p, Vector2 a, Vector2 b, Vector2 c);
};

#endif