#include "geometry/Triangulator.h"
#include <algorithm>
#include <cmath>
#include <stdexcept>

using namespace std;

constexpr double EPS = 1e-8;

double Triangulator::cross(Vector2 a, Vector2 b, Vector2 c) {
    return (double(b.x) - a.x) * (double(c.y) - a.y) - (double(b.y) - a.y) * (double(c.x) - a.x);//Checar porque funciona
}
double Triangulator::signedArea(const vector<Vector2>& polygon) {
    double area = 0;

    for (size_t i = 0; i < polygon.size(); i++) {
        size_t j = (i + 1) % polygon.size();

        area += double(polygon[i].x) * polygon[j].y  - double(polygon[j].x) * polygon[i].y;
    }

    return area / 2.0;
}

bool Triangulator::pointInTriangle(Vector2 p, Vector2 a, Vector2 b, Vector2 c) {
    double c1 = cross(a, b, p);
    double c2 = cross(b, c, p);
    double c3 = cross(c, a, p);

    bool negative =c1 < -EPS || c2 < -EPS || c3 < -EPS;

    bool positive =c1 > EPS || c2 > EPS || c3 > EPS;

    return !(negative && positive);
}

vector<Triangle> Triangulator::triangulate(const vector<Vector2>& polygon) {
    vector<Triangle> triangles;
    vector<Vector2> points;

    // Eliminar puntos consecutivos repetidos
    for (const Vector2& p : polygon) {
        if (points.empty() ||p.x != points.back().x ||p.y != points.back().y) {
            points.push_back(p);
        }
    }

    // Eliminar el ultimo punto si repite al primero
    if (points.size() > 1 &&points.front().x == points.back().x &&points.front().y == points.back().y) {
        points.pop_back();
    }

    // Eliminar vertices colineales intermedios
    bool changed = true;

    while (changed && points.size() > 3) {
        changed = false;

        for (size_t i = 0; i < points.size(); i++) {
            size_t n = points.size();

            Vector2 a = points[(i + n - 1) % n];
            Vector2 b = points[i];
            Vector2 c = points[(i + 1) % n];

            double dot =
                double(b.x - a.x) * (b.x - c.x) +
                double(b.y - a.y) * (b.y - c.y);

            bool spike = (a.x == c.x && a.y == c.y);

            if (spike || (abs(cross(a, b, c)) <= EPS && dot <= 0)) {

                points.erase(points.begin() + i);

                // Si era un pico, quedaron dos puntos iguales
                if (spike) {
                    points.erase(
                        points.begin() + (i % points.size())
                    );
                }

                changed = true;
                break;
            }
        }
    }

    if (points.size() < 3)
        return triangles;

    if (abs(signedArea(points)) <= EPS)
        return triangles;

    // Orden antihorario en pantalla
    if (signedArea(points) > 0) {
        reverse(points.begin(), points.end());
    }

    while (points.size() > 3) {
        bool earFound = false;
        size_t n = points.size();

        for (size_t i = 0; i < n; i++) {
            size_t prev = (i + n - 1) % n;
            size_t next = (i + 1) % n;

            Vector2 a = points[prev];
            Vector2 b = points[i];
            Vector2 c = points[next];

            // Comprobar que el vertice sea convexo
            if (cross(a, b, c) >= -EPS)
                continue;

            bool containsPoint = false;

            for (size_t j = 0; j < n; j++) {
                if (j == prev || j == i || j == next)
                    continue;

                if (pointInTriangle(points[j], a, b, c)) {
                    containsPoint = true;
                    break;
                }
            }

            if (containsPoint)
                continue;

            // Encontramos una oreja valida
            triangles.push_back({a, b, c});

            points.erase(points.begin() + i);

            earFound = true;
            break;
        }

        if (!earFound) {
            throw runtime_error(
                "No se pudo triangular el poligono"
            );
        }
    }

    // Guardar el ultimo triangulo
    if (cross(points[0], points[1], points[2]) < -EPS) {
        triangles.push_back({
            points[0], points[1], points[2]
        });
    }

    return triangles;
}