#ifndef GRAPH_H
#define GRAPH_H

#include <vector>

using namespace std;

// Represents a connection between two buildings.
struct Edge {
    int source;
    int destination;
    int weight;
};

// Stores the result of an MST algorithm.
struct MSTResult {
    vector<Edge> edges;
    long long totalCost = 0;
    bool connected = false;
};

class Graph {
private:
    int vertices;
    vector<Edge> edges;

public:
    Graph(int numberOfVertices);

    int getVertices() const;
    const vector<Edge>& getEdges() const;

    void addEdge(int source, int destination, int weight);
};

#endif