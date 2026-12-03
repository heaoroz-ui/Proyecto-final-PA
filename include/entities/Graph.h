#ifndef GRAPH_H
#define GRAPH_H

#include <vector>
#include "entities/Edge.h"

using namespace std;

class Graph {
private:
    vector<vector<Edge>> adjacencyList;

public:
    Graph(int numberOfVertices);

    void addEdge(int origin, int destination, float weight);

    const vector<Edge>& getNeighbors(int id) const;

    int getVertexCount() const;

    bool hasEdge(int origin, int destination) const;
};

#endif