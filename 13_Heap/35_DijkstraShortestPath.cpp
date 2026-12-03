/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║              35.  DIJKSTRA  —  SHORTEST PATH FROM ONE SOURCE              ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Graph + min-heap            Source : GFG "Dijkstra"
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Weighted graph (all weights >= 0) and a source node. Find the
 *    shortest distance from the source to EVERY node.
 *
 *  Example   (undirected, source = 0)
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *              4
 *         (0)─────(1)
 *          │ \     │
 *        1 │  \ 8  │ 2          shortest from 0:
 *          │   \   │              0 → 0
 *         (2)───(3)─────(4)       1 → 4     (0-1)
 *              5     3            2 → 1     (0-2)
 *                                 3 → 6     (0-2-3 or 0-1-3)
 *                                 4 → 9     (0-2-3-4)
 *
 *  How to identify  (WHY HEAP?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal : "shortest path / minimum cost / minimum time" with
 *    WEIGHTS that are >= 0
 *  ✔ Reason : Dijkstra's rule = always finalize the unvisited node with
 *    the SMALLEST distance so far. Distances keep getting updated as
 *    we relax edges. "Smallest of a changing set, again and again"
 *    → MIN-heap of {distance, node}.
 *  ✔ Which heap? closest node next → MIN-heap {dist, node}
 *  ⚠ Not for negative weights → use Bellman-Ford
 *  ⚠ All weights equal (1) → plain BFS with a queue is enough
 *  ✔ Real-world: Google Maps routes, network packet routing
 *
 *  Approaches  (V = nodes, E = edges)
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME              SPACE
 *   ───────────────────────────────  ────────────────  ──────
 *   1. array scan for min each time  O(V^2)            O(V)
 *   2. min-heap  (best for sparse)   O((V + E) log V)  O(V + E)
 *
 *  Dry run of approach 2
 *  ────────────────────────────────────────────────────────────────────────────
 *   pop {d,u}   relax edges of u                heap after
 *   ─────────   ─────────────────────────────   ─────────────────
 *   {0,0}       1→4, 2→1, 3→8                   {1,2} {4,1} {8,3}
 *   {1,2}       3: 1+5=6 < 8 → 6                {4,1} {6,3} {8,3}
 *   {4,1}       3: 4+2=6 (not smaller)          {6,3} {8,3}
 *   {6,3}       4: 6+3=9                        {8,3} {9,4}
 *   {8,3}       stale (8 > dist[3]=6) → skip    {9,4}
 *   {9,4}       done
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Array version ->  each round, scan all nodes for the smallest dist
│  ✔ Time O(V^2). Good for DENSE graphs (E close to V^2).
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <climits>
using namespace std;

vector<int> dijkstra(int V, const vector<vector<pair<int, int>>>& adj,
                     int src) {
    vector<int> dist(V, INT_MAX);
    vector<bool> done(V, false);
    dist[src] = 0;
    for (int round = 0; round < V; round++) {
        int u = -1;
        for (int i = 0; i < V; i++)         // find closest unvisited
            if (!done[i] && (u == -1 || dist[i] < dist[u])) u = i;
        if (dist[u] == INT_MAX) break;      // rest unreachable
        done[u] = true;
        for (auto [v, w] : adj[u])
            if (dist[u] + w < dist[v]) dist[v] = dist[u] + w;
    }
    return dist;
}

int main() {

    int V = 5;
    vector<vector<pair<int, int>>> adj(V);
    auto addEdge = [&](int a, int b, int w) {
        adj[a].push_back({b, w});
        adj[b].push_back({a, w});
    };
    addEdge(0, 1, 4); addEdge(0, 2, 1); addEdge(0, 3, 8);
    addEdge(1, 3, 2); addEdge(2, 3, 5); addEdge(3, 4, 3);

    for (int d : dijkstra(V, adj, 0)) cout << d << " ";    // 0 4 1 6 9
    cout << endl;

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Min-heap version (BEST) ->  priority_queue of {dist, node}
│  ✔ Skip stale entries: if d > dist[u] → continue
│  ✔ Time O((V + E) log V)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <queue>
#include <climits>
#include <functional>
using namespace std;

vector<int> dijkstra(int V, const vector<vector<pair<int, int>>>& adj,
                     int src) {
    vector<int> dist(V, INT_MAX);
    using P = pair<int, int>;               // {dist, node}
    priority_queue<P, vector<P>, greater<P>> pq;
    dist[src] = 0;
    pq.push({0, src});

    while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();
        if (d > dist[u]) continue;          // old (stale) entry
        for (auto [v, w] : adj[u]) {
            if (d + w < dist[v]) {
                dist[v] = d + w;
                pq.push({dist[v], v});
            }
        }
    }
    return dist;
}

int main() {

    int V = 5;
    vector<vector<pair<int, int>>> adj(V);
    auto addEdge = [&](int a, int b, int w) {
        adj[a].push_back({b, w});
        adj[b].push_back({a, w});
    };
    addEdge(0, 1, 4); addEdge(0, 2, 1); addEdge(0, 3, 8);
    addEdge(1, 3, 2); addEdge(2, 3, 5); addEdge(3, 4, 3);

    for (int d : dijkstra(V, adj, 0)) cout << d << " ";    // 0 4 1 6 9
    cout << endl;

    return 0;
}


/*
┌── Approach 3 ─────────────────────────────────────────────────────────────┐
│  Dijkstra + print the path ->  parent[v] = u when dist[v] improves
│  ✔ Walk back from the target using parent[], then reverse
│  ✔ Tie: 0-1-3 and 0-2-3 both cost 6; the first one found is kept
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <queue>
#include <climits>
#include <algorithm>
#include <functional>
using namespace std;

int main() {

    int V = 5;
    vector<vector<pair<int, int>>> adj(V);
    auto addEdge = [&](int a, int b, int w) {
        adj[a].push_back({b, w});
        adj[b].push_back({a, w});
    };
    addEdge(0, 1, 4); addEdge(0, 2, 1); addEdge(0, 3, 8);
    addEdge(1, 3, 2); addEdge(2, 3, 5); addEdge(3, 4, 3);

    vector<int> dist(V, INT_MAX), parent(V, -1);
    using P = pair<int, int>;
    priority_queue<P, vector<P>, greater<P>> pq;
    dist[0] = 0;
    pq.push({0, 0});
    while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();
        if (d > dist[u]) continue;
        for (auto [v, w] : adj[u])
            if (d + w < dist[v]) {
                dist[v] = d + w;
                parent[v] = u;
                pq.push({dist[v], v});
            }
    }

    vector<int> path;
    for (int v = 4; v != -1; v = parent[v]) path.push_back(v);
    reverse(path.begin(), path.end());
    for (int v : path) cout << v << " ";    // 0 2 3 4
    cout << "(cost " << dist[4] << ")" << endl;     // (cost 9)

    return 0;
}
