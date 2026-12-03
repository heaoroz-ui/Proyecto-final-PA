#ifndef GRAPHALGORITHMS_H
#define GRAPHALGORITHMS_H

#include <vector>
#include <queue>
#include <stdexcept>
#include <limits>
#include <functional>
#include <utility>
using namespace std;
template <typename G>
vector<bool> bfs(const G& graph, int origin) {

    int n = graph.getVertexCount();

    if (origin < 0 || origin >= n) {
        throw out_of_range("Vertice invalido");
    }

    vector<bool> visited(n, false);
    queue<int> pending;

    visited[origin] = true;
    pending.push(origin);

    while (!pending.empty()) {

        int current = pending.front();
        pending.pop();

        for (const auto& edge : graph.getNeighbors(current)) {

            int neighbor = edge.getDestinationId();

            if (!visited[neighbor]) {

                visited[neighbor] = true;
                pending.push(neighbor);
            }
        }
    }

    return visited;
}


template <typename G>
bool isConnected(const G& graph) {

    if (graph.getVertexCount() == 0)
        return true;

    vector<bool> visited = bfs(graph, 0);

    for (bool value : visited) {

        if (!value)
            return false;
    }

    return true;
}
template <typename G>
vector<float> dijkstra(const G& graph, int origin) {

    int n = graph.getVertexCount();

    if (origin < 0 || origin >= n) {
        throw out_of_range("Vertice invalido");
    }

    vector<float> distances(n, numeric_limits<float>::infinity());

    using Element = pair<float, int>;

    priority_queue<
        Element,
        vector<Element>,
        greater<Element>
    > pending;

    distances[origin] = 0;
    pending.push({0, origin});

    while (!pending.empty()) {

        float distance = pending.top().first;
        int current = pending.top().second;

        pending.pop();

        if (distance > distances[current])
            continue;

        for (const auto& edge : graph.getNeighbors(current)) {

            int neighbor = edge.getDestinationId();
            float weight = edge.getWeight();

            if (weight < 0) {
                throw invalid_argument("Peso negativo");
            }

            float newDistance = distance + weight;

            if (newDistance < distances[neighbor]) {

                distances[neighbor] = newDistance;

                pending.push({newDistance, neighbor});
            }
        }
    }

    return distances;
}
#endif