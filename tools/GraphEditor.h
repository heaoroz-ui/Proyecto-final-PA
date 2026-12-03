#ifndef GRAPHEDITOR_H
#define GRAPHEDITOR_H

#include <vector>
#include <utility>
#include <string>

using namespace std;

class GraphEditor {
private:
    bool active;
    int originId;

    vector<pair<int, int>> connections;

    bool hasConnection(int a, int b) const;

public:
    GraphEditor();

    void toggle();
    bool isActive() const;

    int getOriginId() const;

    void selectProvince(int id);
    void undo();

    void save(const string& filename) const;

    const vector<pair<int, int>>& getConnections() const;

    void load(const string& filename);
};

#endif