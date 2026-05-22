/*
Is file mein hum forest ke mukhtalif zones (ilaqon) ka naqsha rakhte hain graph ki shakal mein.
Adjacency List aur Adjacency Matrix dono use ho rahi hain raste (routes) yaad rakhne ke liye.
Agar aag lagay to BFS chala kar dekhte hain kahan kahan phel sakti hai.
Kisi do zones ke darmian safe rasta dhundne ke liye greedy approach use hoti hai, jis mein distance aur danger dono count hote hain.
Agar koi rasta block ho jaye to usko list mein mark kar dete hain taake gaariyan wahan se na jayen.
 */

#include "SpatialRouting.h"

// graph setup kar rahe hain constructor mein
SpatialRouting::SpatialRouting() {
    totalZones = MAX_ZONES;
    
    int i = 0;
    while (i < MAX_ZONES) {
        adjList[i] = nullptr; // linked list clear ki
        zoneFireLevel[i] = 0; // aag shuru mein nai hai
        
        int j = 0;
        while (j < MAX_ZONES) {
            adjMatrix[i][j] = 0; // matrix bhi zero
            blockedRoutes[i][j] = false; // raste sab khulay hain
            j++;
        }
        i++;
    }
}

// memory free krne ka time
SpatialRouting::~SpatialRouting() {
    int i = 0;
    while (i < MAX_ZONES) {
        AdjListNode* curr = adjList[i];
        for(; curr != nullptr; ) { // while ko for me badla
            AdjListNode* t = curr;
            curr = curr->next;
            delete t; // dande ura diye
        }
        i++;
    }
}

// list k zariye link banana
// Time Complexity: O(1) - inserts at head of adjacency list
void SpatialRouting::addEdgeList(int src, int dest, double weight) {
    if (src < 0 || src >= totalZones || dest < 0 || dest >= totalZones) {
        return; // id galat tou wapis jao
    }
    
    // forward rasta
    AdjListNode* newNode = new AdjListNode(dest, weight);
    newNode->next = adjList[src];
    adjList[src] = newNode;
    
    // wapsi ka rasta kyu ke graph undirected hai
    AdjListNode* rev = new AdjListNode(src, weight);
    rev->next = adjList[dest];
    adjList[dest] = rev;
}

// matrix mein value dalna
// Time Complexity: O(1) - direct array access
void SpatialRouting::addEdgeMatrix(int src, int dest, double weight) {
    if (src < 0 || src >= totalZones || dest < 0 || dest >= totalZones) {
        return;
    }
    adjMatrix[src][dest] = weight;
    adjMatrix[dest][src] = weight; // dono taraf se barabar fasla
}

// puray jangal ka map load karo
void SpatialRouting::loadForestGraph() {
    cout<<"\n  Loading Forest Graph"<<endl;
    // connected nodes bna raha hu
    addEdgeList(0, 1, 5); addEdgeMatrix(0, 1, 5);
    addEdgeList(0, 2, 3); addEdgeMatrix(0, 2, 3);
    addEdgeList(1, 3, 4); addEdgeMatrix(1, 3, 4);
    addEdgeList(1, 4, 6); addEdgeMatrix(1, 4, 6);
    addEdgeList(2, 4, 2); addEdgeMatrix(2, 4, 2);
    addEdgeList(2, 5, 7); addEdgeMatrix(2, 5, 7);
    addEdgeList(3, 6, 3); addEdgeMatrix(3, 6, 3);
    addEdgeList(4, 6, 5); addEdgeMatrix(4, 6, 5);
    addEdgeList(4, 7, 4); addEdgeMatrix(4, 7, 4);
    addEdgeList(5, 7, 6); addEdgeMatrix(5, 7, 6);
    addEdgeList(6, 8, 2); addEdgeMatrix(6, 8, 2);
    addEdgeList(7, 8, 3); addEdgeMatrix(7, 8, 3);
    addEdgeList(7, 9, 5); addEdgeMatrix(7, 9, 5);
    addEdgeList(8, 9, 4); addEdgeMatrix(8, 9, 4);
    cout << "   Forest graph loaded (" << totalZones << " zones connected)" << endl;
}

// list ko print karta hai
// Time Complexity: O(V + E) - visits all vertices and edges
void SpatialRouting::displayAdjacencyList() {
    printHeader("G1: Adjacency List");
    
    int i = 0;
    while (i < totalZones) {
        cout << "  Zone " << i << " -> ";
        AdjListNode* curr = adjList[i];
        
        for(; curr != nullptr; ) { // change to for loop
            cout << "[Z" << curr->destZone << " w=" << curr->weight << "] ";
            curr = curr->next;
        }
        cout << endl;
        i++;
    }
}

// matrix ki surat me dikhana
// Time Complexity: O(V^2) - displays V x V matrix
void SpatialRouting::displayAdjacencyMatrix() {
    printHeader("G2: Adjacency Matrix");
    cout << "       ";
    
    int c = 0;
    while (c < totalZones) {
        cout << "Z" << c << "   ";
        c++;
    }
    cout << endl;
    
    int r = 0;
    while (r < totalZones) {
        cout << "  Z" << r << "  ";
        int c2 = 0;
        while (c2 < totalZones) {
            cout << adjMatrix[r][c2] << "   "; // har weight
            c2++;
        }
        cout << endl;
        r++;
    }
}

// BFS - level by level aag failne ka idea
// Time Complexity: O(V + E) where V = vertices (zones), E = edges (connections)
// Space Complexity: O(V) for queue and visited array
void SpatialRouting::BFS(int startZone) {
    printHeader("BFS Traversal (Fire Spread Simulation)");
    if (startZone < 0 || startZone >= totalZones) return;

    bool visited[MAX_ZONES] = {false};
    int queue[MAX_ZONES]; // apna desi queue
    int front = 0, rear = -1, count = 0;

    visited[startZone] = true; // shuru wali jagah jal gai
    queue[++rear] = startZone;
    count++;

    cout << "  Starting BFS from Zone " << startZone << ":" << endl;
    int level = 0;

    while (front <= rear) {
        int levelSize = rear - front + 1; // kitnay noes ikathay check hunge
        cout << "  Level " << level << ": ";
        
        int i = 0;
        while (i < levelSize && front <= rear) {
            int current = queue[front++];
            cout << "Z" << current << " ";

            AdjListNode* neighbor = adjList[current];
            for(; neighbor != nullptr; ) { // while ko for me badla
                // rasta block na ho aur pehle dekha na ho
                if (!visited[neighbor->destZone] && !blockedRoutes[current][neighbor->destZone]) {
                    visited[neighbor->destZone] = true;
                    queue[++rear] = neighbor->destZone;
                }
                neighbor = neighbor->next;
            }
            i++;
        }
        cout << endl;
        level++;
    }
}

// DFS - deep ja ke check karne k lie
// Time Complexity: O(V + E) where V = vertices, E = edges
// Space Complexity: O(V) for recursion stack and visited array
void SpatialRouting::DFS(int startZone) {
    printHeader("DFS Traversal (Deep Path Analysis)");
    if (startZone < 0 || startZone >= totalZones) return;

    bool visited[MAX_ZONES] = {false};
    cout << "  Starting DFS from Zone " << startZone << ":" << endl;
    cout << "  Path: ";
    DFSHelper(startZone, visited);
    cout << endl;
}

// DFS ka recursive helper
// Time Complexity: O(V + E) - visits each node and edge once
void SpatialRouting::DFSHelper(int zone, bool visited[]) {
    visited[zone] = true;
    cout << "Z" << zone << " -> "; // jahan kharay ho print kro

    AdjListNode* neighbor = adjList[zone];
    for(; neighbor != nullptr; ) { // changed from while
        if (!visited[neighbor->destZone] && !blockedRoutes[zone][neighbor->destZone]) {
            DFSHelper(neighbor->destZone, visited); // undar ghuste jao
        }
        neighbor = neighbor->next;
    }
}

// direct rasta kitna kharcha karaye ga (distance aur danger)
// Time Complexity: O(1) - direct matrix lookup
double SpatialRouting::getSimplePathCost(int src, int dest) {
    if (adjMatrix[src][dest] == 0) return -1; // rasta hi nai hai
    
    double distance = adjMatrix[src][dest];
    double danger = zoneFireLevel[dest] * 10; // khatra 10 guna bara diya
    double cost = distance + danger;
    
    cout << "  Path Z" << src << "->Z" << dest << ": Distance=" << distance
         << " + Danger=" << danger << " = Cost=" << cost << endl;
    return cost;
}

// sub se sasta (safe) rasta dhundne ki koshish (greedy approach)
// Time Complexity: O(V^2) - greedy selection with linear search for min cost
// Space Complexity: O(V) for visited array
void SpatialRouting::computeSafePath(int src, int dest) {
    printHeader("Computing Safe Path (Greedy)");
    bool visited[MAX_ZONES] = {false};
    int current = src;
    double totalCost = 0;

    cout << "  Path: Z" << current;
    visited[current] = true;

    while (current != dest) {
        double minCost = 99999;
        int nextZone = -1;

        int z = 0;
        while (z < totalZones) {
            // jahan rasta ho aur block na ho
            if (!visited[z] && adjMatrix[current][z] > 0 && !blockedRoutes[current][z]) {
                double cost = adjMatrix[current][z] * (1 + zoneFireLevel[z]); // risk factor add kiya
                if (cost < minCost) {
                    minCost = cost;
                    nextZone = z; // yeh best hai
                }
            }
            z++;
        }

        if (nextZone == -1) {
            // dead end agaya
            cout << " -> NO PATH FOUND!" << endl;
            return;
        }

        totalCost += minCost; // kharcha barha do
        visited[nextZone] = true;
        current = nextZone;
        cout << " -> Z" << current << "(cost=" << minCost << ")";
    }
    cout << endl << "  >> Total path cost: " << totalCost << endl;
}

// aag ki nayi information map par dalna
void SpatialRouting::updateFireAwarePaths(int zoneId, double fireLevel) {
    if (zoneId < 0 || zoneId >= totalZones) return;
    
    zoneFireLevel[zoneId] = fireLevel; // nai value lagai
    cout << "  [FIRE UPDATE] Zone " << zoneId << " fire level set to " << fireLevel << endl;
    cout << "  Updated costs for paths through Zone " << zoneId << ":" << endl;
    
    int z = 0;
    while (z < totalZones) {
        if (adjMatrix[zoneId][z] > 0) {
            double newCost = adjMatrix[zoneId][z] * (1 + fireLevel);
            cout << "    Z" << zoneId << "->Z" << z << ": " << newCost << endl; // nayi keemat
        }
        z++;
    }
}

// rasta block karna kion ke wahan shayed masla hai
// Time Complexity: O(1) - direct array access
void SpatialRouting::blockRoute(int src, int dest) {
    blockedRoutes[src][dest] = true;
    blockedRoutes[dest][src] = true;
    cout << "  [BLOCKED] Route Z" << src << " <-> Z" << dest << " is now blocked." << endl;
}

// naqli aag phelana ta k check karen system kaisa chalta hai
// Time Complexity: O(V + E) - BFS-based fire spread simulation
// Space Complexity: O(V) for queue and visited array
void SpatialRouting::simulateFireSpread(int startZone, int spreadSteps) {
    printHeader("Fire Spread Simulation");
    bool visited[MAX_ZONES] = {false};
    int queue[MAX_ZONES];
    int front = 0, rear = -1;

    visited[startZone] = true;
    queue[++rear] = startZone;
    int step = 0;

    while (front <= rear && step < spreadSteps) {
        int sz = rear - front + 1;
        cout << "  Step " << step + 1 << " - Fire in: ";
        
        int i = 0;
        while (i < sz && front <= rear) {
            int curr = queue[front++];
            cout << "Z" << curr << " ";
            zoneFireLevel[curr] = 0.5 + step * 0.1; // aag tez hoti ja rai
            
            AdjListNode* nb = adjList[curr];
            for(; nb != nullptr; ) { // while to for
                if (!visited[nb->destZone]) {
                    visited[nb->destZone] = true;
                    queue[++rear] = nb->destZone;
                }
                nb = nb->next;
            }
            i++;
        }
        cout << endl;
        step++;
    }
}

// kya 2 zones direct connected hain?
// Time Complexity: O(1) - direct matrix lookup
bool SpatialRouting::isConnected(int src, int dest) {
    return adjMatrix[src][dest] > 0;
}
