/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║             33.  CITY WITH THE SMALLEST NUMBER OF NEIGHBOURS              ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : All-pairs shortest path     Source : LeetCode 1334
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ n cities, weighted undirected roads, and a distanceThreshold.
 *    For each city, count how many OTHER cities are reachable with
 *    shortest distance <= threshold. Return the city with the FEWEST
 *    such cities (tie → the city with the bigger number).
 *
 *  Example   (threshold = 4)
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *                 3
 *          (0) ───────── (1)
 *                       /   \           shortest distances <= 4:
 *                    1 /     \ 4        city 0 → {1, 2}       = 2
 *                     /       \         city 1 → {0, 2, 3}    = 3
 *                  (2) ─────── (3)      city 2 → {0, 1, 3}    = 3
 *                         1             city 3 → {1, 2}       = 2
 *
 *        fewest = 2 (cities 0 and 3) → tie → bigger number → 3
 *
 *  How to identify  (WHY GRAPH? WHICH ALGORITHM?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal    : need shortest distances between ALL pairs, small n
 *  ✔ Why graph : cities = nodes, roads = weighted edges
 *  ✔ Algorithm : Floyd-Warshall gives every dist[i][j] in O(n³) with
 *    10 lines of code. (n <= 100 here, so n³ = 10^6 is fine.)
 *    Or run Dijkstra from EVERY city: O(n × E log n).
 *
 *        Floyd idea: for each middle city k, try i → k → j
 *
 *            i ─────────── j        dist[i][j]
 *             \           ↗
 *              └─► k ────┘          dist[i][k] + dist[k][j]  (shorter?)
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME              SPACE
 *   ───────────────────────────────  ────────────────  ──────
 *   1. Dijkstra from every city      O(n × E log n)    O(n + E)
 *   2. Floyd-Warshall  (simplest)    O(n³)             O(n²)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Dijkstra from every city ->  count cities with dist <= threshold
│  ✔ Better when n is big and the graph is sparse
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <queue>
#include <climits>
#include <functional>
using namespace std;

int findCity(int n, const vector<vector<int>>& edges, int th) {
    vector<vector<pair<int, int>>> adj(n);
    for (auto& e : edges) {
        adj[e[0]].push_back({e[1], e[2]});
        adj[e[1]].push_back({e[0], e[2]});
    }
    int bestCity = -1, bestCount = INT_MAX;
    for (int s = 0; s < n; s++) {
        vector<int> dist(n, INT_MAX);
        using P = pair<int, int>;
        priority_queue<P, vector<P>, greater<P>> pq;
        dist[s] = 0;
        pq.push({0, s});
        while (!pq.empty()) {
            auto [d, u] = pq.top(); pq.pop();
            if (d > dist[u]) continue;
            for (auto [v, w] : adj[u])
                if (d + w < dist[v]) { dist[v] = d + w; pq.push({dist[v], v}); }
        }
        int cnt = 0;
        for (int v = 0; v < n; v++) if (v != s && dist[v] <= th) cnt++;
        if (cnt <= bestCount) { bestCount = cnt; bestCity = s; }   // <= : tie
    }
    return bestCity;
}

int main() {

    cout << findCity(4, {{0, 1, 3}, {1, 2, 1}, {1, 3, 4}, {2, 3, 1}}, 4)
         << endl;                           // 3

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Floyd-Warshall ->  dist[i][j] = min(dist[i][j], dist[i][k]+dist[k][j])
│  ✔ k is the OUTER loop
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <climits>
#include <algorithm>
using namespace std;

int findCity(int n, const vector<vector<int>>& edges, int th) {
    const int INF = 1e9;
    vector<vector<int>> d(n, vector<int>(n, INF));
    for (int i = 0; i < n; i++) d[i][i] = 0;
    for (auto& e : edges) d[e[0]][e[1]] = d[e[1]][e[0]] = e[2];

    for (int k = 0; k < n; k++)
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++)
                d[i][j] = min(d[i][j], d[i][k] + d[k][j]);

    int bestCity = -1, bestCount = INT_MAX;
    for (int i = 0; i < n; i++) {
        int cnt = 0;
        for (int j = 0; j < n; j++) if (i != j && d[i][j] <= th) cnt++;
        if (cnt <= bestCount) { bestCount = cnt; bestCity = i; }
    }
    return bestCity;
}

int main() {

    cout << findCity(4, {{0, 1, 3}, {1, 2, 1}, {1, 3, 4}, {2, 3, 1}}, 4)
         << endl;                           // 3
    cout << findCity(5, {{0, 1, 2}, {0, 4, 8}, {1, 2, 3}, {1, 4, 2},
                         {2, 3, 1}, {3, 4, 1}}, 2) << endl;   // 0

    return 0;
}
