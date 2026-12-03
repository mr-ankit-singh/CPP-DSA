/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                          37.  NETWORK DELAY TIME                          ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Dijkstra (graph + min-heap) Source : LeetCode 743
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ n computers (1..n). times[i] = (u, v, w): a signal from u reaches
 *    v after w time (directed). A signal is sent from computer k.
 *    Return the time until ALL computers get it, or -1 if some never do.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        times = [[2,1,1], [2,3,1], [3,4,1]],  n = 4,  k = 2
 *        Output : 2
 *
 *              1           1
 *        (1) ◄──── (2) ────► (3) ────► (4)
 *                                 1
 *        arrival: 1 → 1,  3 → 1,  4 → 2    → last one = 2
 *
 *  How to identify  (WHY HEAP?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal : "time for a signal to reach", weights >= 0, one source
 *  ✔ Reason : the time a computer gets the signal = its SHORTEST path
 *    from k. So this is Dijkstra, and the answer is the MAX of all
 *    shortest distances. Dijkstra needs the closest unvisited node
 *    again and again → MIN-heap of {time, node}.
 *  ✔ Which heap? earliest arrival next → MIN-heap {time, node}
 *  ✔ Trick: "time until ALL" = max over shortest distances
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME              SPACE
 *   ───────────────────────────────  ────────────────  ──────
 *   1. Bellman-Ford (no heap)        O(V * E)          O(V)
 *   2. Dijkstra + min-heap  (best)   O(E log V)        O(V + E)
 *
 *  Dry run of approach 2   (k = 2)
 *  ────────────────────────────────────────────────────────────────────────────
 *   pop {t,u}   relax                        dist [1, 2, 3, 4]
 *   ─────────   ──────────────────────────   ──────────────────
 *   {0,2}       1 → 1,  3 → 1                [1, 0, 1, inf]
 *   {1,1}       (no out edges)
 *   {1,3}       4 → 2                        [1, 0, 1, 2]
 *   {2,4}       (no out edges)
 *   max = 2  ✔
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Bellman-Ford ->  relax ALL edges n-1 times
│  ✔ Time O(V * E). Simple, also works with negative weights.
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <climits>
#include <algorithm>
using namespace std;

int networkDelay(const vector<vector<int>>& times, int n, int k) {
    vector<long long> dist(n + 1, LLONG_MAX);
    dist[k] = 0;
    for (int i = 0; i < n - 1; i++)
        for (auto& e : times) {
            int u = e[0], v = e[1], w = e[2];
            if (dist[u] != LLONG_MAX && dist[u] + w < dist[v])
                dist[v] = dist[u] + w;
        }
    long long ans = *max_element(dist.begin() + 1, dist.end());
    return ans == LLONG_MAX ? -1 : ans;
}

int main() {

    cout << networkDelay({{2, 1, 1}, {2, 3, 1}, {3, 4, 1}}, 4, 2) << endl;
    // 2
    cout << networkDelay({{1, 2, 1}}, 2, 2) << endl;    // -1

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Dijkstra + min-heap (BEST) ->  shortest time to every node, take max
│  ✔ Time O(E log V)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <queue>
#include <climits>
#include <algorithm>
#include <functional>
using namespace std;

int networkDelay(const vector<vector<int>>& times, int n, int k) {
    vector<vector<pair<int, int>>> adj(n + 1);
    for (auto& e : times) adj[e[0]].push_back({e[1], e[2]});

    vector<int> dist(n + 1, INT_MAX);
    using P = pair<int, int>;               // {time, node}
    priority_queue<P, vector<P>, greater<P>> pq;
    dist[k] = 0;
    pq.push({0, k});

    while (!pq.empty()) {
        auto [t, u] = pq.top();
        pq.pop();
        if (t > dist[u]) continue;
        for (auto [v, w] : adj[u])
            if (t + w < dist[v]) {
                dist[v] = t + w;
                pq.push({dist[v], v});
            }
    }
    int ans = *max_element(dist.begin() + 1, dist.end());
    return ans == INT_MAX ? -1 : ans;
}

int main() {

    cout << networkDelay({{2, 1, 1}, {2, 3, 1}, {3, 4, 1}}, 4, 2) << endl;
    // 2
    cout << networkDelay({{1, 2, 1}}, 2, 2) << endl;    // -1
    cout << networkDelay({{1, 2, 4}, {1, 3, 1}, {3, 2, 1}}, 3, 1) << endl;
    // 2

    return 0;
}
