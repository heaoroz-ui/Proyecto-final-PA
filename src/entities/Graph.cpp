#include "entities/Graph.h"

Graph::Graph(int numberOfVertices): adjacencyList(numberOfVertices) {}

void Graph::addEdge(int origin, int destination,float weight) {

    if (origin == destination || hasEdge(origin, destination))
        return;

    adjacencyList.at(origin).emplace_back(destination, weight);

    adjacencyList.at(destination).emplace_back(origin, weight);
}

const vector<Edge>& Graph::getNeighbors(int id) const {
    return adjacencyList.at(id);
}

int Graph::getVertexCount() const {
    return adjacencyList.size();
}

bool Graph::hasEdge(int origin, int destination) const {
    for (const Edge& edge : adjacencyList.at(origin)) {
        if (edge.getDestinationId() == destination)
            return true;
    }

    return false;
}