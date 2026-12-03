/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                   26.  CHEAPEST FLIGHTS WITHIN K STOPS                    ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Bellman-Ford (limited)      Source : LeetCode 787
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ n cities, flights[i] = [from, to, price]. Find the cheapest price
 *    from src to dst using AT MOST k stops (k stops = k+1 flights).
 *    Return -1 if impossible.
 *
 *  Example   (src 0, dst 3, k = 1)
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *                   100             600
 *           (0) ──────────► (1) ──────────► (3)
 *            ▲               │               ▲
 *        100 │           100 │               │ 200
 *            │               ▼               │
 *            └───────────── (2) ─────────────┘
 *
 *        flights: 0→1 100, 1→2 100, 2→0 100, 1→3 600, 2→3 200
 *
 *        0 → 1 → 3        = 700   (1 stop)   ✔ allowed
 *        0 → 1 → 2 → 3    = 400   (2 stops)  ✘ too many stops
 *
 *        Output : 700
 *
 *  How to identify  (WHY GRAPH? WHICH ALGORITHM?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal    : "cheapest" + "at most K stops / edges"
 *  ✔ Why graph : cities = nodes, flights = weighted directed edges
 *  ✔ Algorithm : plain Dijkstra picks the CHEAPEST path, which may use
 *    too many stops, and then never reconsiders. Bellman-Ford round i
 *    = best cost using at most i edges → run exactly k+1 rounds!
 *  ⚠ Use a COPY of dist each round, so one round can't chain many
 *    edges together
 *  ✔ Also possible: BFS / Dijkstra with state (city, stops used)
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME              SPACE
 *   ───────────────────────────────  ────────────────  ──────
 *   1. Bellman-Ford, k+1 rounds      O(k × E)          O(n)
 *   2. BFS by levels (stops)         O(k × E)          O(n + E)
 *
 *  Dry run of approach 1
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *   round   dist (city 0..3)          meaning
 *   ─────   ───────────────────────   ──────────────────────
 *   start   [0, ∞, ∞, ∞]
 *   1       [0, 100, ∞, ∞]            best with 1 flight
 *   2       [0, 100, 200, 700]        best with 2 flights ✔ (k+1 = 2)
 *   (round 3 would give 3: 400, but that needs 2 stops)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Bellman-Ford with k+1 rounds ->  relax all edges using last round's
│                                   copy of dist
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <array>
#include <climits>
using namespace std;

int cheapest(int n, const vector<array<int, 3>>& flights, int src, int dst,
             int k) {
    vector<int> dist(n, INT_MAX);
    dist[src] = 0;
    for (int i = 0; i <= k; i++) {
        vector<int> next = dist;            // copy!
        for (auto [u, v, w] : flights)
            if (dist[u] != INT_MAX && dist[u] + w < next[v])
                next[v] = dist[u] + w;
        dist = next;
    }
    return dist[dst] == INT_MAX ? -1 : dist[dst];
}

int main() {

    vector<array<int, 3>> f = {{0, 1, 100}, {1, 2, 100}, {2, 0, 100},
                               {1, 3, 600}, {2, 3, 200}};
    cout << cheapest(4, f, 0, 3, 1) << endl;    // 700
    cout << cheapest(4, f, 0, 3, 2) << endl;    // 400
    cout << cheapest(4, f, 0, 3, 0) << endl;    // -1

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  BFS by stops ->  queue of {city, cost}, one level = one more flight
│  ✔ Keep a city only if this cost beats the best seen so far
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <queue>
#include <climits>
using namespace std;

int cheapest(int n, const vector<vector<int>>& flights, int src, int dst,
             int k) {
    vector<vector<pair<int, int>>> adj(n);
    for (auto& f : flights) adj[f[0]].push_back({f[1], f[2]});
    vector<int> best(n, INT_MAX);
    best[src] = 0;
    queue<pair<int, int>> q;
    q.push({src, 0});
    int stops = 0;
    while (!q.empty() && stops <= k) {
        int sz = q.size();
        while (sz--) {
            auto [u, cost] = q.front(); q.pop();
            for (auto [v, w] : adj[u])
                if (cost + w < best[v]) {
                    best[v] = cost + w;
                    q.push({v, cost + w});
                }
        }
        stops++;
    }
    return best[dst] == INT_MAX ? -1 : best[dst];
}

int main() {

    vector<vector<int>> f = {{0, 1, 100}, {1, 2, 100}, {2, 0, 100},
                             {1, 3, 600}, {2, 3, 200}};
    cout << cheapest(4, f, 0, 3, 1) << endl;    // 700
    cout << cheapest(4, f, 0, 3, 2) << endl;    // 400

    return 0;
}
