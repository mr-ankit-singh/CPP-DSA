/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                         SHORTEST PATH ALGORITHMS                          ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Which one do I use?  (THE most important table)
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *   EDGE WEIGHTS                 SOURCES     ALGORITHM        TIME
 *   ───────────────────────────  ──────────  ───────────────  ────────────
 *   all equal (or no weights)    one / many  BFS              O(V + E)
 *   only 0 and 1                 one         0-1 BFS (deque)  O(V + E)
 *   non-negative (>= 0)          one         Dijkstra (heap)  O(E log V)
 *   can be NEGATIVE              one         Bellman-Ford     O(V × E)
 *   any, small V (<= 400)        ALL pairs   Floyd-Warshall   O(V³)
 *   DAG (no cycle), any weights  one         topo order + relax O(V + E)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  RELAXATION  (the idea behind all of them)                           ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ dist[v] = best known distance to v (start: infinity)
 *  ✔ Relax edge u → v with weight w:
 *        if (dist[u] + w < dist[v])  dist[v] = dist[u] + w
 *    "Is going through u a shorter way to v?"
 *
 *            dist 3        w = 2        dist 9
 *             (u) ─────────────────────► (v)
 *
 *        3 + 2 = 5 < 9  →  dist[v] = 5  ✔ improved
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  DIJKSTRA  —  always expand the CLOSEST unfinished node              ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        graph (undirected):
 *
 *               4           1
 *          (0) ───── (1) ───── (3)
 *           │       / │
 *         1 │    2 /  │ 5
 *           │     /   │
 *          (2) ───────(4)
 *                 8
 *
 *   pop {d,u}   relax                                dist [0,1,2,3,4]
 *   ─────────   ──────────────────────────────────   ──────────────────
 *   {0,0}       1:4, 2:1                             [0,4,1,∞,∞]
 *   {1,2}       1: 1+2=3 < 4 ✔, 4: 1+8=9             [0,3,1,∞,9]
 *   {3,1}       3: 3+1=4, 4: 3+5=8 < 9 ✔             [0,3,1,4,8]
 *   {4,1}       stale (4 > dist[1]=3) → skip
 *   {4,3}       nothing better
 *   {8,4}       done                                 [0,3,1,4,8]
 *
 *  ⚠ Why not negative weights? Dijkstra "finalises" a node when it is
 *    popped. A negative edge found later could make it cheaper → wrong.
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  BELLMAN-FORD  —  relax EVERY edge, V-1 times                        ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ A shortest path has at most V-1 edges. Round i fixes all paths
 *    with i edges. After V-1 rounds everything is final.
 *  ✔ One more round still improves something → NEGATIVE CYCLE
 *
 *        round 1 → correct for paths with 1 edge
 *        round 2 → correct for paths with up to 2 edges
 *        ...
 *        round V-1 → correct for all simple paths
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   4)  FLOYD-WARSHALL  —  all pairs, try every middle node k               ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        for k:  for i:  for j:
 *            dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j])
 *
 *            i ───────────────► j        direct
 *             \               ↗
 *              └──► k ───────┘           through k: maybe shorter
 *
 *  ⚠ k must be the OUTER loop
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   5)  0-1 BFS  —  weights only 0 or 1                                     ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ deque: weight 0 edge → push_FRONT (same distance),
 *           weight 1 edge → push_BACK (one more)
 *  ✔ Deque stays sorted by distance → like Dijkstra without a heap
 *  ✔ Example: grid where moving straight is free, turning costs 1
 */


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  BFS (unweighted) ->  dist[v] = dist[u] + 1
│  ✔ All edges count as 1. Fastest and simplest.
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <queue>
using namespace std;

int main() {

    vector<vector<int>> adj = {{1, 2}, {0, 3}, {0, 3}, {1, 2, 4}, {3}};
    vector<int> dist(5, -1);
    queue<int> q;
    dist[0] = 0;
    q.push(0);
    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (int v : adj[u])
            if (dist[v] == -1) { dist[v] = dist[u] + 1; q.push(v); }
    }
    for (int d : dist) cout << d << " ";    // 0 1 1 2 3
    cout << endl;

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  Dijkstra ->  min-heap of {dist, node}; skip stale entries
│  ✔ Weights must be >= 0. Time O((V + E) log V)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <queue>
#include <climits>
#include <functional>
using namespace std;

int main() {

    int V = 5;
    vector<vector<pair<int, int>>> adj(V);
    auto add = [&](int u, int v, int w) {
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    };
    add(0, 1, 4); add(0, 2, 1); add(2, 1, 2);
    add(1, 3, 1); add(1, 4, 5); add(2, 4, 8);

    vector<int> dist(V, INT_MAX);
    using P = pair<int, int>;
    priority_queue<P, vector<P>, greater<P>> pq;
    dist[0] = 0;
    pq.push({0, 0});
    while (!pq.empty()) {
        auto [d, u] = pq.top(); pq.pop();
        if (d > dist[u]) continue;          // stale
        for (auto [v, w] : adj[u])
            if (d + w < dist[v]) {
                dist[v] = d + w;
                pq.push({dist[v], v});
            }
    }
    for (int d : dist) cout << d << " ";    // 0 3 1 4 8
    cout << endl;

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  Bellman-Ford ->  relax all edges V-1 times, 1 more to find neg cycle
│  ✔ Works with negative weights. Time O(V × E)
│  ✔ Real-world: currency exchange (negative cycle = free money loop)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <array>
#include <climits>
using namespace std;

int main() {

    int V = 4;
    vector<array<int, 3>> edges = {{0, 1, 4}, {0, 2, 5}, {1, 2, -3},
                                   {2, 3, 2}};
    vector<long long> dist(V, LLONG_MAX);
    dist[0] = 0;
    for (int i = 0; i < V - 1; i++)
        for (auto [u, v, w] : edges)
            if (dist[u] != LLONG_MAX && dist[u] + w < dist[v])
                dist[v] = dist[u] + w;

    bool negCycle = false;
    for (auto [u, v, w] : edges)
        if (dist[u] != LLONG_MAX && dist[u] + w < dist[v]) negCycle = true;

    for (auto d : dist) cout << d << " ";   // 0 4 1 3
    cout << endl;
    cout << boolalpha << negCycle << endl;  // false

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  Floyd-Warshall ->  dist[i][j] = min(dist[i][j], dist[i][k]+dist[k][j])
│  ✔ All pairs. Time O(V³) → only for small V (<= ~400)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {

    const int INF = 1e9;
    int V = 4;
    vector<vector<int>> d(V, vector<int>(V, INF));
    for (int i = 0; i < V; i++) d[i][i] = 0;
    d[0][1] = 3; d[1][2] = 1; d[0][3] = 10; d[2][3] = 2;   // directed

    for (int k = 0; k < V; k++)             // middle node OUTSIDE
        for (int i = 0; i < V; i++)
            for (int j = 0; j < V; j++)
                if (d[i][k] < INF && d[k][j] < INF)
                    d[i][j] = min(d[i][j], d[i][k] + d[k][j]);

    for (int i = 0; i < V; i++) {
        for (int j = 0; j < V; j++)
            cout << (d[i][j] == INF ? -1 : d[i][j]) << " ";
        cout << endl;
    }
    // 0 3 4 6
    // -1 0 1 3
    // -1 -1 0 2
    // -1 -1 -1 0

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  0-1 BFS ->  deque: weight 0 → push_front, weight 1 → push_back
│  ✔ Time O(V + E), faster than Dijkstra for 0/1 weights
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <deque>
#include <climits>
using namespace std;

int main() {

    int V = 5;
    vector<vector<pair<int, int>>> adj(V);
    auto add = [&](int u, int v, int w) {
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    };
    add(0, 1, 1); add(0, 2, 0); add(2, 3, 0); add(3, 1, 0); add(1, 4, 1);

    vector<int> dist(V, INT_MAX);
    deque<int> dq;
    dist[0] = 0;
    dq.push_back(0);
    while (!dq.empty()) {
        int u = dq.front(); dq.pop_front();
        for (auto [v, w] : adj[u]) {
            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                if (w == 0) dq.push_front(v);
                else dq.push_back(v);
            }
        }
    }
    for (int d : dist) cout << d << " ";    // 0 0 0 0 1
    cout << endl;

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Shortest path in a DAG ->  topological order, then relax once
│  ✔ Works with negative weights (no cycles), O(V + E)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <queue>
#include <climits>
using namespace std;

int main() {

    int V = 5;
    vector<vector<pair<int, int>>> adj(V);
    adj[0] = {{1, 2}, {2, 6}};
    adj[1] = {{2, -3}, {3, 4}};
    adj[2] = {{3, 1}};
    adj[3] = {{4, 2}};

    vector<int> indeg(V, 0), order;
    for (int u = 0; u < V; u++) for (auto [v, w] : adj[u]) indeg[v]++;
    queue<int> q;
    for (int u = 0; u < V; u++) if (!indeg[u]) q.push(u);
    while (!q.empty()) {
        int u = q.front(); q.pop();
        order.push_back(u);
        for (auto [v, w] : adj[u]) if (--indeg[v] == 0) q.push(v);
    }

    vector<long long> dist(V, LLONG_MAX);
    dist[0] = 0;
    for (int u : order)
        if (dist[u] != LLONG_MAX)
            for (auto [v, w] : adj[u])
                dist[v] = min(dist[v], dist[u] + w);

    for (auto d : dist) cout << d << " ";   // 0 2 -1 0 2
    cout << endl;

    return 0;
}
