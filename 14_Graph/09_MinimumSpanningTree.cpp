/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                        MINIMUM SPANNING TREE (MST)                        ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  What is an MST?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Connected, undirected, weighted graph. A SPANNING TREE uses
 *    V-1 edges to connect ALL vertices with no cycle.
 *  ✔ The MINIMUM spanning tree has the smallest total weight.
 *  ✔ Real-world: cheapest cable / road / pipe network to connect
 *    every city
 *
 *        the graph used in this file (6 cities, 8 roads):
 *
 *                1           4
 *          A ─────── B ─────────── C
 *          │       / │             │
 *        3 │    5 /  │ 2           │ 6
 *          │     /   │             │
 *          D ─────── E ─────────── F
 *                7           4
 *
 *        edges: A-B 1, B-E 2, A-D 3, B-C 4, E-F 4, B-D 5, C-F 6, D-E 7
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  KRUSKAL  —  cheapest edges first, skip cycles (DSU)                 ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Sort all edges by weight. Take an edge if it joins two DIFFERENT
 *    groups (no cycle). Stop at V-1 edges.
 *
 *        edges sorted:  A-B 1, B-E 2, A-D 3, B-C 4, E-F 4, B-D 5,
 *                       C-F 6, D-E 7
 *
 *   edge    weight   same group?    take?   total
 *   ─────   ──────   ───────────    ─────   ─────
 *   A-B     1        no             ✔       1
 *   B-E     2        no             ✔       3
 *   A-D     3        no             ✔       6
 *   B-C     4        no             ✔       10
 *   E-F     4        no             ✔       14   ← 5 edges = V-1, stop
 *   B-D     5        (yes, skip)
 *
 *        MST:   A ─1─ B ─4─ C
 *               │     │
 *               3     2
 *               │     │
 *               D     E ─4─ F           total = 14
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  PRIM  —  grow one tree, add the cheapest edge out of it             ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Start at any node. Min-heap of edges leaving the tree. Pop the
 *    cheapest edge to a NEW node, add it, push that node's edges.
 *    (Same code shape as Dijkstra, but push the EDGE weight.)
 *
 *   pop {w, node}   in tree?   add    tree
 *   ─────────────   ────────   ────   ─────────────────
 *   {0, A}          no         0      A
 *   {1, B}          no         1      A B
 *   {2, E}          no         2      A B E
 *   {3, D}          no         3      A B E D
 *   {4, C}          no         4      A B E D C
 *   {4, F}          no         4      A B E D C F   total 14 ✔
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  KRUSKAL vs PRIM                                                     ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   FEATURE              KRUSKAL                 PRIM
 *   ───────────────────  ──────────────────────  ──────────────────────
 *   idea                 global cheapest edge    grow from one node
 *   needs                edge list + DSU         adjacency list + heap
 *   time                 O(E log E)              O(E log V)
 *   best for             sparse graphs,          dense graphs,
 *                        edges given as a list   adjacency list given
 *
 *  ✔ Both give the same total (MST may not be unique if weights tie)
 */


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  Kruskal ->  sort edges, DSU, take edge if find(u) != find(v)
│  ✔ Time O(E log E)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <array>
#include <numeric>
#include <algorithm>
#include <string>
using namespace std;

vector<int> parent;
int find(int x) { return parent[x] == x ? x : parent[x] = find(parent[x]); }

int main() {

    string name = "ABCDEF";
    int V = 6;
    vector<array<int, 3>> edges = {          // {w, u, v}
        {1, 0, 1}, {4, 1, 2}, {3, 0, 3}, {5, 1, 3}, {2, 1, 4},
        {6, 2, 5}, {7, 3, 4}, {4, 4, 5}};
    sort(edges.begin(), edges.end());

    parent.resize(V);
    iota(parent.begin(), parent.end(), 0);
    int total = 0, used = 0;
    for (auto [w, u, v] : edges) {
        int ru = find(u), rv = find(v);
        if (ru == rv) continue;             // would make a cycle
        parent[ru] = rv;
        total += w;
        cout << name[u] << "-" << name[v] << "(" << w << ") ";
        if (++used == V - 1) break;
    }
    cout << endl;          // A-B(1) B-E(2) A-D(3) B-C(4) E-F(4)
    cout << "total = " << total << endl;    // total = 14

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  Prim ->  min-heap of {weight, node}; skip nodes already in the tree
│  ✔ Time O(E log V)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <queue>
#include <functional>
using namespace std;

int main() {

    int V = 6;
    vector<vector<pair<int, int>>> adj(V);
    auto add = [&](int u, int v, int w) {
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    };
    add(0, 1, 1); add(1, 2, 4); add(0, 3, 3); add(1, 3, 5);
    add(1, 4, 2); add(2, 5, 6); add(3, 4, 7); add(4, 5, 4);

    vector<bool> inTree(V, false);
    using P = pair<int, int>;
    priority_queue<P, vector<P>, greater<P>> pq;
    pq.push({0, 0});
    int total = 0;
    while (!pq.empty()) {
        auto [w, u] = pq.top(); pq.pop();
        if (inTree[u]) continue;
        inTree[u] = true;
        total += w;
        for (auto [v, wt] : adj[u])
            if (!inTree[v]) pq.push({wt, v});
    }
    cout << "total = " << total << endl;    // total = 14

    return 0;
}
