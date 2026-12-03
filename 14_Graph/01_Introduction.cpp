/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                          GRAPH  —  INTRODUCTION                           ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  What is a Graph?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ A graph G = (V, E) is a set of VERTICES (nodes) connected by
 *    EDGES (links)
 *  ✔ Unlike a tree: no root, any node can link to any node, and
 *    CYCLES are allowed
 *  ✔ A graph models RELATIONSHIPS / CONNECTIONS
 *
 *  Real-life pictures
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *     Cities + roads          Friends (social)        Web pages
 *
 *     Delhi ──── Jaipur        Aman ── Riya           Home ──► About
 *       │    \     │             │   \   │              │    ↗
 *       │     \    │             │    \  │              ▼   /
 *     Agra ─── Lucknow         Karan ─ Neha           Blog ──► Contact
 *
 *     (undirected, weighted     (undirected)          (directed: a link
 *      by distance)                                    goes one way)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  ALL TERMS                                                           ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *              A ─────── B
 *              │ \       │
 *              │   \     │          V = {A, B, C, D, E}
 *              │     \   │          E = {A-B, A-C, A-D, B-D, C-D}
 *              C ─────── D    E     E is ISOLATED (no edges)
 *
 *   TERM               MEANING                             EXAMPLE
 *   ─────────────────  ──────────────────────────────────  ───────────
 *   vertex / node      a point                             A
 *   edge               a link between two vertices         A-B
 *   adjacent           directly connected                  A and B
 *   neighbours         all vertices adjacent to v          A: B, C, D
 *   degree             number of edges at a vertex         deg(D) = 3
 *   in / out degree    (directed) edges coming in / out
 *   path               sequence of connected vertices      C-A-B-D
 *   cycle              path that starts and ends at the    A-B-D-A
 *                      same vertex
 *   connected          a path exists between every pair    (not here:
 *                                                           E is alone)
 *   component          a maximal connected piece           {A,B,C,D}, {E}
 *   self loop          edge from a vertex to itself        A-A
 *   parallel edges     2+ edges between the same pair
 *
 *  ✔ Sum of all degrees = 2 × E (each edge touches 2 vertices)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  TYPES OF GRAPHS                                                     ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *     UNDIRECTED                DIRECTED (digraph)       WEIGHTED
 *     edge goes both ways       edge has a direction     edge has a cost
 *
 *     A ──── B                  A ────► B                A ──5── B
 *     │      │                  ▲       │                │       │
 *     │      │                  │       ▼                2       1
 *     C ──── D                  C ◄──── D                │       │
 *                                                        C ──3── D
 *
 *     CYCLIC                    ACYCLIC (DAG = directed  CONNECTED vs
 *                               acyclic graph)           DISCONNECTED
 *
 *     A ──► B                   A ──► B ──► D            A ── B   C ── D
 *     ▲     │                   │           ▲            (2 components)
 *     └─ C ◄┘                   └──► C ─────┘
 *
 *     COMPLETE                  BIPARTITE                TREE
 *     every pair connected      2 groups, edges only     connected,
 *     E = V(V-1)/2              between groups           no cycle
 *
 *     A ─── B                   1   2   (group X)        A
 *     │ \ / │                   │ \ │                   / \
 *     │  X  │                   a   b   (group Y)       B   C
 *     │ / \ │                                              │
 *     C ─── D                                              D
 *
 *  ✔ Sparse graph → E is close to V   (road maps, most real graphs)
 *  ✔ Dense graph  → E is close to V²  (everyone knows everyone)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  GRAPH vs TREE                                                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   FEATURE            TREE                 GRAPH
 *   ─────────────────  ───────────────────  ──────────────────────────
 *   root               yes, one             no
 *   cycles             never                allowed
 *   edges (V nodes)    exactly V - 1        0 to V(V-1)/2 (undirected)
 *   parent             each node has 1      no idea of parent
 *   connected          always               maybe not
 *   traversal needs    nothing extra        a VISITED array
 *                                           (or you loop forever)
 *
 *  ✔ Tree = connected graph with no cycles
 *  ⚠ The #1 graph bug: forgetting visited[] → infinite loop on cycles
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   4)  WHY USE A GRAPH?                                                    ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ When things are connected in a NETWORK, not a line or hierarchy:
 *        many-to-many links, cycles, one-way links, costs on links
 *  ✔ Many problems become easy once you see the graph:
 *        "is there a way from A to B?"       → BFS / DFS
 *        "fastest way from A to B?"          → BFS / Dijkstra
 *        "which order to do tasks?"          → topological sort
 *        "cheapest way to connect all?"      → MST
 *        "how many separate groups?"         → components / DSU
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   5)  WHERE TO USE A GRAPH  (use cases)                                   ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Maps + navigation        → Google Maps routes (Dijkstra, A*)
 *  ✔ Social networks          → friend suggestions, "people you may
 *                               know" (BFS 2 steps away)
 *  ✔ Internet / networks      → packet routing, critical links
 *  ✔ Build systems, courses   → dependency order (topological sort)
 *  ✔ Recommendations          → user ↔ product bipartite graph
 *  ✔ Games / puzzles          → states as nodes, moves as edges
 *                               (shortest moves = BFS)
 *  ✔ Grids / mazes / images   → every cell is a node (flood fill)
 *  ✔ Electric / cable layout  → minimum spanning tree
 *  ✔ Compilers                → call graphs, deadlock detection
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   6)  WHERE NOT TO USE A GRAPH                                            ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✘ Data is a simple list / sequence      → array, list
 *  ✘ Data is a strict hierarchy            → tree (simpler, no visited)
 *  ✘ You only need key → value lookups     → hash map
 *  ✘ Only need min / max repeatedly        → heap
 *  ✘ Very dense graph with V = 10^5        → adjacency matrix is too
 *                                            big (10^10 cells); find a
 *                                            smarter model
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   7)  COMPLEXITY CHEAT SHEET  (V vertices, E edges)                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   ALGORITHM                    TIME                 SPACE
 *   ───────────────────────────  ───────────────────  ──────────
 *   BFS / DFS                    O(V + E)             O(V)
 *   topological sort             O(V + E)             O(V)
 *   Dijkstra (heap)              O((V + E) log V)     O(V + E)
 *   Bellman-Ford                 O(V × E)             O(V)
 *   Floyd-Warshall               O(V³)                O(V²)
 *   Kruskal                      O(E log E)           O(V)
 *   Prim (heap)                  O(E log V)           O(V + E)
 *   DSU (per operation)          ~O(1)  (α(N))        O(V)
 *   Tarjan bridges / Kosaraju    O(V + E)             O(V)
 */


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  A graph in C++ ->  vector<vector<int>> adj(V);  adj[u].push_back(v);
│  ✔ The graph from the terms section, with degrees and neighbours
│  ✔ More ways to store a graph in 02_Representation.cpp
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
using namespace std;

int main() {

    string name = "ABCDE";
    int V = 5;
    vector<vector<int>> adj(V);
    auto addEdge = [&](int u, int v) {      // undirected
        adj[u].push_back(v);
        adj[v].push_back(u);
    };
    addEdge(0, 1); addEdge(0, 2); addEdge(0, 3);
    addEdge(1, 3); addEdge(2, 3);

    int degreeSum = 0;
    for (int u = 0; u < V; u++) {
        cout << name[u] << " (deg " << adj[u].size() << "): ";
        for (int v : adj[u]) cout << name[v] << " ";
        cout << endl;
        degreeSum += adj[u].size();
    }
    // A (deg 3): B C D
    // B (deg 2): A D
    // C (deg 2): A D
    // D (deg 3): A B C
    // E (deg 0):
    cout << "sum of degrees = " << degreeSum << " = 2 x 5 edges" << endl;
    // sum of degrees = 10 = 2 x 5 edges

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Why visited[] matters ->  walking a graph with a cycle
│  ✔ Without visited the walk A→B→C→A→B... never stops
│  ✔ With visited every node is processed once
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
using namespace std;

vector<vector<int>> adj;
vector<bool> visited;
string name = "ABC";

void walk(int u) {
    visited[u] = true;
    cout << name[u] << " ";
    for (int v : adj[u])
        if (!visited[v]) walk(v);           // skip already seen
}

int main() {

    // A → B → C → A   (a cycle)
    adj = {{1}, {2}, {0}};
    visited.assign(3, false);
    walk(0);                                // A B C
    cout << endl;

    // without the check it would print A B C A B C A ... forever

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Directed graph ->  in-degree and out-degree
│  ✔ Web pages: out-degree = links on a page, in-degree = links to it
│  ✔ A page with high in-degree is "popular" (idea behind PageRank)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
using namespace std;

int main() {

    vector<string> page = {"Home", "About", "Blog", "Contact"};
    vector<vector<int>> adj(4);
    adj[0] = {1, 2};                        // Home → About, Blog
    adj[1] = {3};                           // About → Contact
    adj[2] = {3, 1};                        // Blog → Contact, About

    vector<int> in(4, 0);
    for (int u = 0; u < 4; u++)
        for (int v : adj[u]) in[v]++;

    for (int u = 0; u < 4; u++)
        cout << page[u] << ": out " << adj[u].size() << ", in " << in[u]
             << endl;
    // Home: out 2, in 0
    // About: out 1, in 2
    // Blog: out 2, in 1
    // Contact: out 0, in 2

    return 0;
}
