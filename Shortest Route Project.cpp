/*
    ╔══════════════════════════════════════════════════════════════╗
    ║              UCP ROUTE MAP - DSA C++ Project                 ║
    ║                                                              ║
    ║  Data Structures:                                            ║
    ║   • LinkedList.h  → Adjacency list edges (Graph)            ║
    ║   • Stack.h       → DFS path tracking + path reversal       ║
    ║   • Queue.h       → BFS for fewest-stops path               ║
    ║   • BST.h         → Location name → index lookup            ║
    ║   • fstream       → Save/load route history to file         ║
    ╚══════════════════════════════════════════════════════════════╝
*/

#include <iostream>
#include <fstream>
#include <string>
#include "Stack.h"
#include "Queue.h"
#include "LinkedList.h"
#include "BST.h"

using namespace std;

// ─────────────────────────────────────────────────────────────
//  CONSTANTS
// ─────────────────────────────────────────────────────────────
const int  MAX_NODES = 15;
const int  MAX_PATHS = 60;
const int  TOP_ROUTES = 5;      // ← kitne routes dikhane hain
const int  INF = 999999;
const string SAVE_FILE = "ucp_routes.txt";

// ─────────────────────────────────────────────────────────────
//  EDGE
// ─────────────────────────────────────────────────────────────
struct Edge {
    int dest;
    int weight;

    bool operator<(const Edge& o)  const { return dest < o.dest; }
    bool operator>(const Edge& o)  const { return dest > o.dest; }
    bool operator==(const Edge& o) const { return dest == o.dest; }
};

// ─────────────────────────────────────────────────────────────
//  LOCATION RECORD
// ─────────────────────────────────────────────────────────────
struct Location {
    string name;
    int    index;

    bool operator<(const Location& o)  const { return name < o.name; }
    bool operator>(const Location& o)  const { return name > o.name; }
    bool operator==(const Location& o) const { return name == o.name; }
};

// ─────────────────────────────────────────────────────────────
//  GRAPH CLASS
// ─────────────────────────────────────────────────────────────
class Graph {
    int    numNodes;
    string locationNames[MAX_NODES];

    LinkedList<Edge> adjList[MAX_NODES];
    BST<Location>    locationBST;

    int  allPaths[MAX_PATHS][MAX_NODES];
    int  pathLen[MAX_PATHS];
    int  pathDist[MAX_PATHS];
    int  pathCount;

    bool visited[MAX_NODES];

    int  dfsPath[MAX_NODES];
    int  dfsDist[MAX_NODES];
    int  dfsDepth;

public:
    Graph() : numNodes(0), pathCount(0), dfsDepth(0) {
        for (int i = 0; i < MAX_NODES; i++) visited[i] = false;
    }

    void addLocation(const string& name) {
        locationNames[numNodes] = name;
        Location loc;
        loc.name = name;
        loc.index = numNodes;
        locationBST.insert(loc);
        numNodes++;
    }

    void addEdge(int u, int v, int w) {
        Edge e1; e1.dest = v; e1.weight = w;
        adjList[u].insertEnd(e1);

        Edge e2; e2.dest = u; e2.weight = w;
        adjList[v].insertEnd(e2);
    }

    int getIndex(const string& name) {
        Location target;
        target.name = name;
        target.index = -1;
        BNode<Location>* result =
            locationBST.search_rec(locationBST.getRoot(), target);
        if (result == NULL) return -1;
        return result->data.index;
    }

    string getName(int idx) {
        if (idx >= 0 && idx < numNodes) return locationNames[idx];
        return "?";
    }

    void printLocations() {
        cout << "\n +------------------------------------------+\n";
        cout << " |        UCP CAMPUS LOCATIONS              |\n";
        cout << " +------------------------------------------+\n";
        for (int i = 0; i < numNodes; i++)
            cout << "   [" << i << "] " << locationNames[i] << "\n";
        cout << "\n";
    }

    // ══════════════════════════════════════════
    //  DFS — find ALL possible paths
    // ══════════════════════════════════════════
    void dfs(int curr, int dest, int cumDist) {
        dfsPath[dfsDepth] = curr;
        dfsDist[dfsDepth] = cumDist;
        visited[curr] = true;

        if (curr == dest) {
            if (pathCount < MAX_PATHS) {
                for (int i = 0; i <= dfsDepth; i++)
                    allPaths[pathCount][i] = dfsPath[i];
                pathLen[pathCount] = dfsDepth + 1;
                pathDist[pathCount] = cumDist;
                pathCount++;
            }
        }
        else {
            Node<Edge>* edgeNode = adjList[curr].getHead();
            while (edgeNode != nullptr) {
                int nbr = edgeNode->data.dest;
                int wt = edgeNode->data.weight;
                if (!visited[nbr]) {
                    dfsDepth++;
                    dfs(nbr, dest, cumDist + wt);
                    dfsDepth--;
                }
                edgeNode = edgeNode->next;
            }
        }
        visited[curr] = false;
    }

    void findAllPaths(int src, int dest) {
        pathCount = 0;
        dfsDepth = 0;
        for (int i = 0; i < MAX_NODES; i++) visited[i] = false;
        dfs(src, dest, 0);
    }

    // ══════════════════════════════════════════
    //  SORT paths by distance ascending
    //  Sabse chhota pehle, bara baad
    // ══════════════════════════════════════════
    void sortPathsByDistance() {
        for (int i = 0; i < pathCount - 1; i++) {
            for (int j = 0; j < pathCount - i - 1; j++) {
                if (pathDist[j] > pathDist[j + 1]) {
                    // swap distances
                    int tempD = pathDist[j];
                    pathDist[j] = pathDist[j + 1];
                    pathDist[j + 1] = tempD;

                    // swap lengths
                    int tempL = pathLen[j];
                    pathLen[j] = pathLen[j + 1];
                    pathLen[j + 1] = tempL;

                    // swap full path arrays
                    for (int k = 0; k < MAX_NODES; k++) {
                        int tempP = allPaths[j][k];
                        allPaths[j][k] = allPaths[j + 1][k];
                        allPaths[j + 1][k] = tempP;
                    }
                }
            }
        }
    }

    // ══════════════════════════════════════════
    //  BFS — fewest stops
    // ══════════════════════════════════════════
    int bfs(int src, int dest, int parent[]) {
        bool bVisited[MAX_NODES] = { false };
        int  hops[MAX_NODES];
        for (int i = 0; i < MAX_NODES; i++) { parent[i] = -1; hops[i] = 0; }

        Queue<int> q(MAX_NODES);
        q.enqueue(src);
        bVisited[src] = true;

        while (!q.isEmpty()) {
            int curr = q.dequeue();
            if (curr == dest) return hops[dest];

            Node<Edge>* edgeNode = adjList[curr].getHead();
            while (edgeNode != nullptr) {
                int nbr = edgeNode->data.dest;
                if (!bVisited[nbr]) {
                    bVisited[nbr] = true;
                    parent[nbr] = curr;
                    hops[nbr] = hops[curr] + 1;
                    q.enqueue(nbr);
                }
                edgeNode = edgeNode->next;
            }
        }
        return -1;
    }

    // ══════════════════════════════════════════
    //  DIJKSTRA — shortest distance
    // ══════════════════════════════════════════
    int dijkstra(int src, int dest, int prev[]) {
        int  dist[MAX_NODES];
        bool settled[MAX_NODES];
        for (int i = 0; i < MAX_NODES; i++) {
            dist[i] = INF;
            settled[i] = false;
            prev[i] = -1;
        }
        dist[src] = 0;

        for (int iter = 0; iter < numNodes - 1; iter++) {
            int u = -1;
            for (int i = 0; i < numNodes; i++)
                if (!settled[i] && dist[i] != INF)
                    if (u == -1 || dist[i] < dist[u]) u = i;

            if (u == -1 || u == dest) break;
            settled[u] = true;

            Node<Edge>* edgeNode = adjList[u].getHead();
            while (edgeNode != nullptr) {
                int v = edgeNode->data.dest;
                int wt = edgeNode->data.weight;
                if (!settled[v] && dist[u] + wt < dist[v]) {
                    dist[v] = dist[u] + wt;
                    prev[v] = u;
                }
                edgeNode = edgeNode->next;
            }
        }
        return (dist[dest] == INF) ? -1 : dist[dest];
    }

    void printPath(int src, int dest, int prev[]) {
        Stack<int> s(MAX_NODES);
        int cur = dest;
        while (cur != -1) {
            s.push(cur);
            cur = prev[cur];
        }
        bool first = true;
        while (!s.isEmpty()) {
            if (!first) cout << "  ->  ";
            cout << getName(s.pop());
            first = false;
        }
    }

    void writePathToFile(ofstream& file, int src, int dest, int prev[]) {
        Stack<int> s(MAX_NODES);
        int cur = dest;
        while (cur != -1) { s.push(cur); cur = prev[cur]; }
        bool first = true;
        while (!s.isEmpty()) {
            if (!first) file << " -> ";
            file << getName(s.pop());
            first = false;
        }
    }

    // ══════════════════════════════════════════
    //  MAIN ROUTE DISPLAY
    // ══════════════════════════════════════════
    void showRoutes(int src, int dest) {
        cout << "\n ==================================================\n";
        cout << "  FROM : " << getName(src) << "\n";
        cout << "  TO   : " << getName(dest) << "\n";
        cout << " ==================================================\n";

        findAllPaths(src, dest);

        if (pathCount == 0) {
            cout << "\n  [!] No route found between these locations.\n";
            return;
        }

        // Sort: chhota pehle, bara baad
        sortPathsByDistance();

        // Top 5 ya jitne hain
        int displayCount = (pathCount < TOP_ROUTES) ? pathCount : TOP_ROUTES;

        // ── 1. Top routes ──
        cout << "\n  TOP " << displayCount << " ROUTES  "
            << "(shortest to longest | " << pathCount << " total found)\n";
        cout << "  --------------------------------------------------\n";
        for (int i = 0; i < displayCount; i++) {
            cout << "  Route " << (i + 1)
                << "  [" << pathDist[i] << "m] : ";
            for (int j = 0; j < pathLen[i]; j++) {
                cout << getName(allPaths[i][j]);
                if (j < pathLen[i] - 1) cout << "  ->  ";
            }
            cout << "\n";
        }

        // ── 2. Dijkstra ──
        int prevD[MAX_NODES];
        int shortDist = dijkstra(src, dest, prevD);

        cout << "\n ==================================================\n";
        cout << "  [*] SHORTEST PATH  (by distance - Dijkstra)\n";
        cout << " ==================================================\n";
        if (shortDist == -1) {
            cout << "  No path found.\n";
        }
        else {
            cout << "  Distance : " << shortDist << " metres\n";
            cout << "  Path     : ";
            printPath(src, dest, prevD);
            cout << "\n";
        }

        // ── 3. BFS ──
        int prevB[MAX_NODES];
        int hops = bfs(src, dest, prevB);

        cout << "\n  [*] FEWEST STOPS PATH  (by hops - BFS)\n";
        cout << " --------------------------------------------------\n";
        if (hops == -1) {
            cout << "  No path found.\n";
        }
        else {
            cout << "  Stops    : " << hops << "\n";
            cout << "  Path     : ";
            printPath(src, dest, prevB);
            cout << "\n";
        }

        cout << "\n ==================================================\n";

        // ── 4. Save ──
        saveToFile(src, dest, shortDist, prevD, prevB, hops, displayCount);
    }

    // ══════════════════════════════════════════
    //  FILE I/O — Save
    // ══════════════════════════════════════════
    void saveToFile(int src, int dest, int shortDist,
        int prevD[], int prevB[], int hops, int displayCount) {
        ofstream file(SAVE_FILE.c_str(), ios::app);
        if (!file.is_open()) {
            cout << "\n  [!] Could not open file for saving.\n";
            return;
        }

        file << "==================================================\n";
        file << "FROM: " << getName(src)
            << "  ->  TO: " << getName(dest) << "\n";
        file << "--------------------------------------------------\n";
        file << "TOP " << displayCount << " ROUTES "
            << "(" << pathCount << " total):\n";

        for (int i = 0; i < displayCount; i++) {
            file << "  Route " << (i + 1)
                << " [" << pathDist[i] << "m]: ";
            for (int j = 0; j < pathLen[i]; j++) {
                file << getName(allPaths[i][j]);
                if (j < pathLen[i] - 1) file << " -> ";
            }
            file << "\n";
        }

        file << "\nSHORTEST (Dijkstra): " << shortDist << "m\n";
        file << "Path: ";
        writePathToFile(file, src, dest, prevD);
        file << "\n";

        file << "\nFEWEST STOPS (BFS): " << hops << " stops\n";
        file << "Path: ";
        writePathToFile(file, src, dest, prevB);
        file << "\n\n";

        file.close();
        cout << "\n  [+] Results saved to '" << SAVE_FILE << "'\n";
    }

    // ══════════════════════════════════════════
    //  FILE I/O — Load
    // ══════════════════════════════════════════
    void loadSavedRoutes() {
        ifstream file(SAVE_FILE.c_str());
        if (!file.is_open()) {
            cout << "\n  No saved routes found.\n";
            return;
        }
        cout << "\n +------------------------------------------+\n";
        cout << " |         SAVED ROUTE HISTORY              |\n";
        cout << " +------------------------------------------+\n";
        string line;
        while (getline(file, line))
            cout << "  " << line << "\n";
        file.close();
    }

    // ══════════════════════════════════════════
    //  FILE I/O — Clear
    // ══════════════════════════════════════════
    void clearSavedRoutes() {
        ofstream file(SAVE_FILE.c_str(), ios::trunc);
        file.close();
        cout << "\n  [+] Route history cleared.\n";
    }
};

// ─────────────────────────────────────────────────────────────
//  BUILD UCP CAMPUS MAP
// ─────────────────────────────────────────────────────────────
void buildMap(Graph& g) {
    g.addLocation("Main Gate");       // 0
    g.addLocation("Admin Block");     // 1
    g.addLocation("CS Department");   // 2
    g.addLocation("Library");         // 3
    g.addLocation("Cafeteria");       // 4
    g.addLocation("Sports Complex");  // 5
    g.addLocation("Hostel Block");    // 6
    g.addLocation("Parking Area");    // 7
    g.addLocation("Auditorium");      // 8
    g.addLocation("Medical Center");  // 9

    g.addEdge(0, 1, 150);
    g.addEdge(0, 7, 80);
    g.addEdge(0, 9, 500);
    g.addEdge(1, 2, 200);
    g.addEdge(1, 3, 120);
    g.addEdge(1, 7, 100);
    g.addEdge(1, 8, 180);
    g.addEdge(2, 3, 100);
    g.addEdge(2, 4, 90);
    g.addEdge(3, 4, 130);
    g.addEdge(3, 8, 110);
    g.addEdge(4, 5, 250);
    g.addEdge(4, 6, 300);
    g.addEdge(5, 6, 150);
    g.addEdge(5, 9, 200);
    g.addEdge(6, 9, 170);
    g.addEdge(8, 9, 220);
}

// ─────────────────────────────────────────────────────────────
//  MAIN
// ─────────────────────────────────────────────────────────────
int main() {
    Graph g;
    buildMap(g);

    cout << "\n";
    cout << " +==================================================+\n";
    cout << " |           UCP ROUTE MAP NAVIGATOR               |\n";
    cout << " |  Stack | Queue | LinkedList | BST | File I/O    |\n";
    cout << " +==================================================+\n";

    int choice;
    do {
        cout << "\n +----------------------------+\n";
        cout << " |         MAIN MENU          |\n";
        cout << " +----------------------------+\n";
        cout << " |  1. Find Routes            |\n";
        cout << " |  2. View All Locations     |\n";
        cout << " |  3. View Saved History     |\n";
        cout << " |  4. Clear Saved History    |\n";
        cout << " |  0. Exit                   |\n";
        cout << " +----------------------------+\n";
        cout << " Enter choice: ";
        cin >> choice;
        cin.ignore();

        if (choice == 1) {
            g.printLocations();

            string srcName, destName;
            cout << " Enter Starting Point : ";
            getline(cin, srcName);
            cout << " Enter Destination    : ";
            getline(cin, destName);

            int src = g.getIndex(srcName);
            int dest = g.getIndex(destName);

            if (src == -1)
                cout << "\n  [!] '" << srcName << "' not found. Check spelling.\n";
            else if (dest == -1)
                cout << "\n  [!] '" << destName << "' not found. Check spelling.\n";
            else if (src == dest)
                cout << "\n  [!] Start and destination are the same!\n";
            else
                g.showRoutes(src, dest);
        }
        else if (choice == 2) {
            g.printLocations();
        }
        else if (choice == 3) {
            g.loadSavedRoutes();
        }
        else if (choice == 4) {
            g.clearSavedRoutes();
        }
        else if (choice != 0) {
            cout << "\n  [!] Invalid choice.\n";
        }

    } while (choice != 0);

    cout << "\n  Goodbye! Safe travels on campus.\n\n";
    return 0;
}