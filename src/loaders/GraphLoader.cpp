#include "loaders/GraphLoader.h"
#include <fstream>
#include <cmath>
#include <stdexcept>
#include <iostream>

void GraphLoader::loadGraph(Graph& graph,const vector<Province>& provinces,const string& filename) {

    ifstream file(filename);

    if (!file.is_open()) {
        throw runtime_error(
            "No se pudo abrir el archivo de conexiones"
        );
    }

    int a, b;

    while (file >> a) {

        if (!(file >> b)) {
            throw runtime_error("Conexion incompleta");
        }

        if (a < 0 || b < 0 ||a >= static_cast<int>(provinces.size()) ||b >= static_cast<int>(provinces.size())) {
            throw runtime_error("ID de provincia invalido");
        }

        if (a == b || graph.hasEdge(a, b)) {
            continue;
        }

        Vector2 start = provinces[a].getCenter();
        Vector2 end = provinces[b].getCenter();

        float dx = end.x - start.x;
        float dy = end.y - start.y;

        float weight = sqrt(dx * dx + dy * dy);

        graph.addEdge(a, b, weight);
    }

    if (!file.eof()) {
        throw runtime_error("Error al leer conexiones");
    }

    cout << "Grafo cargado correctamente" << endl;
}