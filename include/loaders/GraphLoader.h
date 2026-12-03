#ifndef GRAPHLOADER_H
#define GRAPHLOADER_H

#include "entities/Graph.h"
#include "entities/Province.h"
#include <vector>
#include <string>

using namespace std;

class GraphLoader {
public:
    static void loadGraph(Graph& graph,const vector<Province>& provinces,const string& filename);
};

#endif