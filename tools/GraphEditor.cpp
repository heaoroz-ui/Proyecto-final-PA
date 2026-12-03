#include "GraphEditor.h"
#include <fstream>
#include <stdexcept>

GraphEditor::GraphEditor(): active(false), originId(-1) {}

void GraphEditor::toggle() {
    active = !active;
    originId = -1;
}

bool GraphEditor::isActive() const {
    return active;
}

int GraphEditor::getOriginId() const {
    return originId;
}

bool GraphEditor::hasConnection(int a, int b) const {
    for (const auto& connection : connections) {

        if ((connection.first == a && connection.second == b) ||
            (connection.first == b && connection.second == a)) {

            return true;
        }
    }

    return false;
}

void GraphEditor::selectProvince(int id) {
    if (!active || id < 0)
        return;

    if (originId == -1) {
        originId = id;
        return;
    }

    if (originId != id && !hasConnection(originId, id)) {

        connections.emplace_back(originId, id);
    }

    originId = -1;
}

void GraphEditor::undo() {
    if (!connections.empty()) {
        connections.pop_back();
    }

    originId = -1;
}

void GraphEditor::save(const string& filename) const {
    ofstream file(filename);

    if (!file.is_open()) {
        throw runtime_error(
            "No se pudieron guardar las conexiones"
        );
    }

    for (const auto& connection : connections) {
        file << connection.first << " " << connection.second << "\n";
    }

    if (!file) {
        throw runtime_error("Error de escritura");
    }
}

const vector<pair<int, int>>&GraphEditor::getConnections() const {
    return connections;
}

void GraphEditor::load(const string& filename) {

    ifstream file(filename);

    if (!file.is_open()) {
        return;
    }

    vector<pair<int, int>> loaded;
    int a, b;

    while (file >> a) {

        if (!(file >> b)) {
            throw runtime_error("Conexion incompleta");
        }

        if (a < 0 || b < 0 || a == b) {
            throw runtime_error("Conexion invalida");
        }

        loaded.emplace_back(a, b);
    }

    if (!file.eof()) {
        throw runtime_error("Error al leer conexiones");
    }

    connections = move(loaded);
    originId = -1;
}