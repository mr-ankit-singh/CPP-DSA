/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║              36.  PRIM'S ALGORITHM  —  MINIMUM SPANNING TREE              ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Graph + min-heap            Source : GFG "Prim's MST"
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Connected, undirected, weighted graph. Pick edges that connect
 *    ALL nodes with the MINIMUM total weight (no cycles). Return the
 *    total weight.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *              2           3
 *         (0)─────(1)─────────(2)
 *          │     / │
 *        6 │   8/  │5           MST edges: 0-1 (2), 1-2 (3),
 *          │  /    │                       1-4 (5), 0-3 (6)
 *         (3)─────(4)           total = 16
 *              9
 *
 *  How to identify  (WHY HEAP?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal : "connect all with minimum cost" (cables, roads, pipes)
 *  ✔ Reason : Prim grows ONE tree. At each step it adds the CHEAPEST
 *    edge that goes from the tree to a new node. As the tree grows,
 *    new edges become available. "Cheapest of a growing set, again
 *    and again" → MIN-heap of {weight, node}.
 *  ✔ Which heap? cheapest edge next → MIN-heap {weight, node}
 *  ✔ Prim vs Dijkstra: same code shape! Dijkstra pushes the TOTAL
 *    distance (d + w), Prim pushes only the EDGE weight (w).
 *  ✔ Other way: Kruskal = sort edges + DSU (no heap needed)
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME              SPACE
 *   ───────────────────────────────  ────────────────  ──────
 *   1. array scan (no heap)          O(V^2)            O(V)
 *   2. min-heap  (best for sparse)   O(E log V)        O(V + E)
 *
 *  Dry run of approach 2   (start at 0)
 *  ────────────────────────────────────────────────────────────────────────────
 *   pop {w,u}   in tree?   add w   push neighbours {w, v}
 *   ─────────   ────────   ─────   ──────────────────────────
 *   {0,0}       no         0       {2,1} {6,3}
 *   {2,1}       no         2       {3,2} {8,3} {5,4}
 *   {3,2}       no         5
 *   {5,4}       no         10      {9,3}
 *   {6,3}       no         16
 *   {8,3} {9,3}  yes → skip        total = 16  ✔
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Array version ->  key[v] = cheapest edge to the tree, scan for min
│  ✔ Time O(V^2). Good for dense graphs.
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <climits>
using namespace std;

int primArray(int V, const vector<vector<pair<int, int>>>& adj) {
    vector<int> key(V, INT_MAX);
    vector<bool> inTree(V, false);
    key[0] = 0;
    int total = 0;
    for (int round = 0; round < V; round++) {
        int u = -1;
        for (int i = 0; i < V; i++)
            if (!inTree[i] && (u == -1 || key[i] < key[u])) u = i;
        inTree[u] = true;
        total += key[u];
        for (auto [v, w] : adj[u])
            if (!inTree[v] && w < key[v]) key[v] = w;
    }
    return total;
}

int main() {

    int V = 5;
    vector<vector<pair<int, int>>> adj(V);
    auto addEdge = [&](int a, int b, int w) {
        adj[a].push_back({b, w});
        adj[b].push_back({a, w});
    };
    addEdge(0, 1, 2); addEdge(1, 2, 3); addEdge(0, 3, 6);
    addEdge(1, 3, 8); addEdge(1, 4, 5); addEdge(3, 4, 9);

    cout << primArray(V, adj) << endl;      // 16

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Min-heap version (BEST) ->  pop cheapest {w, u}; skip if in tree
│  ✔ Time O(E log V)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <queue>
#include <functional>
using namespace std;

int prim(int V, const vector<vector<pair<int, int>>>& adj) {
    vector<bool> inTree(V, false);
    using P = pair<int, int>;               // {edge weight, node}
    priority_queue<P, vector<P>, greater<P>> pq;
    pq.push({0, 0});
    int total = 0;

    while (!pq.empty()) {
        auto [w, u] = pq.top();
        pq.pop();
        if (inTree[u]) continue;            // already connected
        inTree[u] = true;
        total += w;
        for (auto [v, wt] : adj[u])
            if (!inTree[v]) pq.push({wt, v});
    }
    return total;
}

int main() {

    int V = 5;
    vector<vector<pair<int, int>>> adj(V);
    auto addEdge = [&](int a, int b, int w) {
        adj[a].push_back({b, w});
        adj[b].push_back({a, w});
    };
    addEdge(0, 1, 2); addEdge(1, 2, 3); addEdge(0, 3, 6);
    addEdge(1, 3, 8); addEdge(1, 4, 5); addEdge(3, 4, 9);

    cout << prim(V, adj) << endl;           // 16

    return 0;
}


/*
┌── Approach 3 ─────────────────────────────────────────────────────────────┐
│  Prim + list the MST edges ->  push {w, node, parent}
│  ✔ Real-world: cheapest way to lay internet cable between offices
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <queue>
#include <tuple>
#include <functional>
using namespace std;

int main() {

    int V = 5;
    vector<vector<pair<int, int>>> adj(V);
    auto addEdge = [&](int a, int b, int w) {
        adj[a].push_back({b, w});
        adj[b].push_back({a, w});
    };
    addEdge(0, 1, 2); addEdge(1, 2, 3); addEdge(0, 3, 6);
    addEdge(1, 3, 8); addEdge(1, 4, 5); addEdge(3, 4, 9);

    vector<bool> inTree(V, false);
    using T = tuple<int, int, int>;         // {weight, node, parent}
    priority_queue<T, vector<T>, greater<T>> pq;
    pq.push({0, 0, -1});

    while (!pq.empty()) {
        auto [w, u, par] = pq.top();
        pq.pop();
        if (inTree[u]) continue;
        inTree[u] = true;
        if (par != -1) cout << par << "-" << u << "(" << w << ") ";
        for (auto [v, wt] : adj[u])
            if (!inTree[v]) pq.push({wt, v, u});
    }
    cout << endl;                           // 0-1(2) 1-2(3) 1-4(5) 0-3(6)

    return 0;
}
