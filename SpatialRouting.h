/*
IFAMDS — Department 6: Spatial Connectivity & Routing
File   : SpatialRouting.h
Purpose: Graph-based routing layer.
G1: Adjacency List Graph
G2: Adjacency Matrix Graph
Operations: BFS, DFS, Simple Path Cost,
Fire-Aware Path Update

Time Complexities:
- Add Edge:       O(1)
- BFS:            O(V + E)
- DFS:            O(V + E)
- Path Cost:      O(V^2) with matrix
- Display List:   O(V + E)
- Display Matrix: O(V^2)
 */

#ifndef SPATIAL_ROUTING_H
#define SPATIAL_ROUTING_H

#include "../core/types.h"

// For adjacency list
struct AdjListNode {
    int destZone;
    double weight;     // Distance or danger cost
    AdjListNode* next;

    AdjListNode() : destZone(0), weight(1.0), next(nullptr) {}
    AdjListNode(int dest, double w) : destZone(dest), weight(w), next(nullptr) {}
};

class SpatialRouting {
private:
    // ---- G1: Adjacency List Graph ----
    AdjListNode* adjList[MAX_ZONES];  // Array of linked list heads

    // ---- G2: Adjacency Matrix Graph ----
    double adjMatrix[MAX_ZONES][MAX_ZONES];

    // Zone fire levels for fire-aware routing
    double zoneFireLevel[MAX_ZONES];

    // Blocked routes
    bool blockedRoutes[MAX_ZONES][MAX_ZONES];

    int totalZones;

public:
    SpatialRouting();
    ~SpatialRouting();

    // GRAPH CONSTRUCTION

    // Add edge to adjacency list (G1) — O(1)
    void addEdgeList(int src, int dest, double weight);

    // Add edge to adjacency matrix (G2) — O(1)
    void addEdgeMatrix(int src, int dest, double weight);

    // Load predefined forest graph
    void loadForestGraph();

    // DISPLAY

    void displayAdjacencyList();    // Menu 7.1
    void displayAdjacencyMatrix();  // Menu 7.2

    // TRAVERSALS

    // BFS - Breadth First Search — O(V + E)
    // Used to simulate fire spread level by level
    void BFS(int startZone);        // Menu 7.3

    // DFS - Depth First Search — O(V + E)
    // Used to explore one deep path (e.g., escape route testing)
    void DFS(int startZone);        // Menu 7.4

    // PATH CALCULATIONS

    // Simple Path Cost = Distance + Danger — O(1) per edge
    double getSimplePathCost(int src, int dest);

    // Compute safest path (greedy approach) — O(V^2)
    void computeSafePath(int src, int dest);    // Menu 7.5

    // Fire-Aware Path Update: Cost = Distance * (1 + FireLevel)
    void updateFireAwarePaths(int zoneId, double fireLevel);  // Menu 7.6

    // Block a route between two zones
    void blockRoute(int src, int dest);

    // FIRE SPREAD SIMULATION

    // Simulate fire spreading from one zone using BFS
    void simulateFireSpread(int startZone, int spreadSteps);

    // GETTERS

    bool isConnected(int src, int dest);
    int getTotalZones() { return totalZones; }

private:
    // DFS recursive helper
    void DFSHelper(int zone, bool visited[]);
};

#endif // SPATIAL_ROUTING_H
