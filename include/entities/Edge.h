#ifndef EDGE_H
#define EDGE_H

class Edge {
private:
    int destinationId;
    float weight;

public:
    Edge(int destinationId, float weight);

    int getDestinationId() const;
    float getWeight() const;
};

#endif