#include "entities/Edge.h"

Edge::Edge(int destinationId, float weight): destinationId(destinationId),weight(weight) {}

int Edge::getDestinationId() const {
    return destinationId;
}

float Edge::getWeight() const {
    return weight;
}