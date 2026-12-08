#ifndef GRAPH_H
#define GRAPH_H

#include <iostream>
#include <iomanip>
#include <limits>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

/**
 * ============================================================================
 * MEMBER 1 DELIVERABLE: Graph Representation & Network Input Module
 * ============================================================================
 * Member 1: Introduction, Problem Analysis, and Graph Representation
 *
 * Concepts Covered:
 * - Weighted Undirected Graph G = (V, E)
 * - Vertices (V): Communication stations / cities
 * - Edges (E): Possible bidirectional cable/link connections with costs
 * - Adjacency List: Space-efficient representation storing neighbors & weights
 * ============================================================================
 */

namespace NetworkDesign {

/**
 * @struct Edge
 * @brief Represents a weighted bidirectional connection between two stations.
 */
struct Edge {
    int u;       // Source station index (0 to V-1)
    int v;       // Destination station index (0 to V-1)
    int weight;  // Installation cost of the connection

    // Comparator for sorting edges in ascending order of cost (used by Kruskal's)
    bool operator<(const Edge& other) const {
        if (weight != other.weight) {
            return weight < other.weight;
        }
        if (u != other.u) {
            return u < other.u;
        }
        return v < other.v;
    }
};

/**
 * @struct Neighbor
 * @brief Represents an adjacent station and the link cost in an adjacency list.
 */
struct Neighbor {
    int vertex;  // Index of the neighboring station
    int weight;  // Cost to connect to that station
};

/**
 * @struct MSTResult
 * @brief Holds the output of an MST algorithm execution for uniform reporting.
 */
struct MSTResult {
    std::string algorithmName;
    std::vector<Edge> selectedEdges;
    long long totalCost = 0;
    bool isConnected = false;
    std::string statusMessage;
};

/**
 * @class NetworkGraph
 * @brief Models a communication network as a weighted undirected graph
 *        using an adjacency list, while also supporting edge-list export.
 */
class NetworkGraph {
private:
    int numVertices;
    std::vector<std::string> stationNames;
    std::vector<std::vector<Neighbor>> adjList;
    std::vector<Edge> edgeList;

public:
    /**
     * @brief Constructs a graph with a given number of stations.
     * @param vertices Number of stations (V). Defaults to 0.
     */
    explicit NetworkGraph(int vertices = 0) {
        reset(vertices);
    }

    /**
     * @brief Re-initializes the graph with `vertices` stations and default names (A, B, ... or S1, S2, ...).
     */
    void reset(int vertices) {
        numVertices = (vertices > 0) ? vertices : 0;
        adjList.assign(numVertices, std::vector<Neighbor>());
        edgeList.clear();
        stationNames.resize(numVertices);

        for (int i = 0; i < numVertices; ++i) {
            if (numVertices <= 26) {
                stationNames[i] = std::string(1, static_cast<char>('A' + i));
            } else {
                stationNames[i] = "S" + std::to_string(i + 1);
            }
        }
    }

    /**
     * @brief Assigns a custom name to a station index.
     */
    bool setStationName(int index, const std::string& name) {
        if (index < 0 || index >= numVertices || name.empty()) {
            return false;
        }
        stationNames[index] = name;
        return true;
    }

    /**
     * @brief Adds an undirected weighted link between station u and station v.
     *        Rejects out-of-range indices, self-loops (u == v), and negative weights.
     * @return true if the edge was valid and added, false otherwise.
     */
    bool addEdge(int u, int v, int weight) {
        if (u < 0 || u >= numVertices || v < 0 || v >= numVertices) {
            return false;
        }
        if (u == v) {
            // A station does not need a cable to itself in network design.
            return false;
        }
        if (weight < 0) {
            // Installation costs cannot be negative.
            return false;
        }

        // Because the network link is bidirectional (undirected),
        // we add v to u's adjacency list AND u to v's adjacency list.
        adjList[u].push_back({v, weight});
        adjList[v].push_back({u, weight});

        // Store canonical edge representation (smaller index first) in edge list.
        int first = (u < v) ? u : v;
        int second = (u < v) ? v : u;
        edgeList.push_back({first, second, weight});
        return true;
    }

    // Accessors
    int getNumVertices() const { return numVertices; }
    int getNumEdges() const { return static_cast<int>(edgeList.size()); }

    const std::vector<std::vector<Neighbor>>& getAdjacencyList() const {
        return adjList;
    }

    const std::vector<Edge>& getEdgeList() const {
        return edgeList;
    }

    std::string getStationName(int index) const {
        if (index >= 0 && index < numVertices) {
            return stationNames[index];
        }
        return "?";
    }

    /**
     * @brief Resolves a user-entered station identifier (either name like "A"
     *        or 1-based number like "1") to a 0-based vertex index.
     * @return 0-based index, or -1 if not found.
     */
    int findStationIndex(const std::string& token) const {
        for (int i = 0; i < numVertices; ++i) {
            if (stationNames[i] == token) {
                return i;
            }
        }
        // Fallback: check if user entered a 1-based station number
        std::istringstream iss(token);
        int oneBased = 0;
        char extra = '\0';
        if ((iss >> oneBased) && !(iss >> extra)) {
            if (oneBased >= 1 && oneBased <= numVertices) {
                return oneBased - 1;
            }
        }
        return -1;
    }

    /**
     * @brief Loads the assignment's built-in 5-station sample communication network:
     *        A-B: 4, A-C: 3, B-C: 2, B-D: 5, C-D: 7, C-E: 8, D-E: 6
     */
    void loadSampleNetwork() {
        reset(5);
        // Stations automatically named A (0), B (1), C (2), D (3), E (4)
        addEdge(0, 1, 4);  // A - B : 4
        addEdge(0, 2, 3);  // A - C : 3
        addEdge(1, 2, 2);  // B - C : 2
        addEdge(1, 3, 5);  // B - D : 5
        addEdge(2, 3, 7);  // C - D : 7
        addEdge(2, 4, 8);  // C - E : 8
        addEdge(3, 4, 6);  // D - E : 6
    }

    /**
     * @brief Displays all network stations, links, and the Adjacency List.
     */
    void displayNetworkInfo() const {
        std::cout << "\n============================================================\n";
        std::cout << "               COMMUNICATION NETWORK SUMMARY                \n";
        std::cout << "============================================================\n";
        if (numVertices == 0) {
            std::cout << "  The network is currently empty (0 stations).\n";
            std::cout << "============================================================\n";
            return;
        }

        std::cout << "  Total Stations (V): " << numVertices << "\n";
        std::cout << "  Total Possible Links (E): " << edgeList.size() << "\n\n";

        std::cout << "  Stations:\n    ";
        for (int i = 0; i < numVertices; ++i) {
            std::cout << "[" << (i + 1) << ":" << stationNames[i] << "]";
            if (i + 1 < numVertices) std::cout << "  ";
        }
        std::cout << "\n\n";

        std::cout << "  Adjacency List Representation:\n";
        for (int i = 0; i < numVertices; ++i) {
            std::cout << "    " << std::setw(4) << std::left << stationNames[i] << " -> ";
            if (adjList[i].empty()) {
                std::cout << "(no connections)";
            } else {
                for (size_t j = 0; j < adjList[i].size(); ++j) {
                    const Neighbor& nb = adjList[i][j];
                    std::cout << stationNames[nb.vertex] << "(cost=" << nb.weight << ")";
                    if (j + 1 < adjList[i].size()) std::cout << ", ";
                }
            }
            std::cout << "\n";
        }
        std::cout << "============================================================\n";
    }
};

/**
 * @brief Safely reads an integer from std::cin using line-based parsing.
 * @return true if a valid integer was read, false on EOF.
 */
inline bool readIntSafe(const std::string& prompt, int& outValue, int minVal, int maxVal) {
    while (true) {
        std::cout << prompt;
        std::string line;
        if (!std::getline(std::cin, line)) {
            return false;  // EOF reached
        }

        std::istringstream iss(line);
        int val = 0;
        char extra = '\0';
        if ((iss >> val) && !(iss >> extra) && val >= minVal && val <= maxVal) {
            outValue = val;
            return true;
        }
        std::cout << "  [Invalid Input] Please enter an integer between "
                  << minVal << " and " << maxVal << ".\n";
    }
}

/**
 * @brief Interactive function (Member 1 Deliverable) to input a custom network.
 * @return true if input completed, false if EOF interrupted input.
 */
inline bool inputCustomNetwork(NetworkGraph& graph) {
    std::cout << "\n--- Create Custom Communication Network ---\n";
    int v = 0;
    if (!readIntSafe("Enter number of stations (V, 1 to 100): ", v, 1, 100)) {
        return false;
    }

    graph.reset(v);

    // Optional custom station names
    std::cout << "Would you like to enter custom station names? (y/n, default n): ";
    std::string choiceLine;
    if (!std::getline(std::cin, choiceLine)) {
        return false;
    }
    if (!choiceLine.empty() && (choiceLine[0] == 'y' || choiceLine[0] == 'Y')) {
        std::unordered_map<std::string, int> usedNames;
        for (int i = 0; i < v; ++i) {
            while (true) {
                std::cout << "  Name for station " << (i + 1) << " (no spaces): ";
                std::string nameLine;
                if (!std::getline(std::cin, nameLine)) {
                    return false;
                }
                std::istringstream iss(nameLine);
                std::string name;
                char extra = '\0';
                if ((iss >> name) && !(iss >> extra) && usedNames.find(name) == usedNames.end()) {
                    graph.setStationName(i, name);
                    usedNames[name] = i;
                    break;
                }
                std::cout << "  [Invalid Input] Enter a unique, single-word station name.\n";
            }
        }
    } else {
        std::cout << "  Using default station names: ";
        for (int i = 0; i < v; ++i) {
            std::cout << graph.getStationName(i) << (i + 1 < v ? ", " : "\n");
        }
    }

    int maxPossibleEdges = (v == 1) ? 0 : 10000;
    int e = 0;
    if (!readIntSafe("Enter number of possible cable links (E, 0 to " +
                         std::to_string(maxPossibleEdges) + "): ",
                     e, 0, maxPossibleEdges)) {
        return false;
    }

    if (e > 0) {
        std::cout << "\nEnter each link as: <Station1> <Station2> <Cost>\n";
        std::cout << "(You may use station names like 'A B 4' or numbers like '1 2 4')\n";
    }

    for (int i = 0; i < e; ++i) {
        while (true) {
            std::cout << "  Link " << (i + 1) << " of " << e << ": ";
            std::string line;
            if (!std::getline(std::cin, line)) {
                return false;
            }

            std::istringstream iss(line);
            std::string tokU, tokV;
            int cost = 0;
            char extra = '\0';
            if (!(iss >> tokU >> tokV >> cost) || (iss >> extra)) {
                std::cout << "  [Invalid Input] Format must be: <Station1> <Station2> <NonNegativeCost>\n";
                continue;
            }

            int u = graph.findStationIndex(tokU);
            int w = graph.findStationIndex(tokV);
            if (u == -1 || w == -1) {
                std::cout << "  [Invalid Station] Unknown station name or index. Try again.\n";
                continue;
            }
            if (u == w) {
                std::cout << "  [Invalid Link] Self-loops are not allowed (station cannot link to itself).\n";
                continue;
            }
            if (cost < 0) {
                std::cout << "  [Invalid Cost] Installation cost must be 0 or positive.\n";
                continue;
            }

            graph.addEdge(u, w, cost);
            break;
        }
    }

    std::cout << "\nCustom network created successfully!\n";
    return true;
}

}  // namespace NetworkDesign

#endif  // GRAPH_H

