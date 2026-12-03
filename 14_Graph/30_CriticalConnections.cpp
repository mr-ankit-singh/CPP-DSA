/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                  30.  CRITICAL CONNECTIONS IN A NETWORK                   ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Bridges (Tarjan)            Source : LeetCode 1192
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ n servers, undirected connections. A connection is CRITICAL if
 *    removing it makes some server unable to reach another. Return all
 *    critical connections.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *            3
 *            │               1-3 has no backup → CRITICAL ✔
 *            1
 *          /   \             0-1-2 form a cycle → each of those links
 *         0 ─── 2            has a backup path → NOT critical
 *
 *        connections = [[0,1], [1,2], [2,0], [1,3]]
 *        Output : [[1, 3]]
 *
 *  How to identify  (WHY GRAPH? WHICH ALGORITHM?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal    : "critical edge", "single point of failure", "removing
 *    it disconnects the network"
 *  ✔ Why graph : servers = nodes, cables = edges
 *  ✔ Algorithm : these are BRIDGES. Tarjan's algorithm in one DFS:
 *        tin[u] = discovery time, low[u] = earliest tin reachable from
 *        u's subtree using one back edge
 *        tree edge u → v is a bridge  ⇔  low[v] > tin[u]
 *
 *        DFS from 0:   tin 0:0  1:1  2:2  3:3
 *                      2 has back edge to 0 → low[2] = 0 → low[1] = 0
 *                      3 has no back edge   → low[3] = 3
 *                      edge 1-3: low[3]=3 > tin[1]=1 → BRIDGE ✔
 *                      edge 1-2: low[2]=0 > tin[1]=1? no
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME              SPACE
 *   ───────────────────────────────  ────────────────  ──────
 *   1. remove each edge, check       O(E × (V + E))    O(V + E)
 *      connectivity with DFS
 *   2. Tarjan bridges  (best)        O(V + E)          O(V + E)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Brute force ->  remove one edge, DFS from 0, all reached? if not →
│                  critical
│  ✔ Easy to understand, too slow for big networks
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int countReach(int u, int skipA, int skipB,
               const vector<vector<int>>& adj, vector<bool>& vis) {
    vis[u] = true;
    int cnt = 1;
    for (int v : adj[u]) {
        if ((u == skipA && v == skipB) || (u == skipB && v == skipA)) continue;
        if (!vis[v]) cnt += countReach(v, skipA, skipB, adj, vis);
    }
    return cnt;
}

int main() {

    int n = 4;
    vector<vector<int>> conns = {{0, 1}, {1, 2}, {2, 0}, {1, 3}};
    vector<vector<int>> adj(n);
    for (auto& c : conns) {
        adj[c[0]].push_back(c[1]);
        adj[c[1]].push_back(c[0]);
    }
    for (auto& c : conns) {
        vector<bool> vis(n, false);
        if (countReach(0, c[0], c[1], adj, vis) < n)
            cout << c[0] << "-" << c[1] << " ";
    }
    cout << endl;                           // 1-3

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Tarjan (BEST) ->  low[v] > tin[u] → bridge
│  ✔ One DFS, O(V + E)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

vector<vector<int>> adj;
vector<int> tin, low;
vector<vector<int>> bridges;
int timer = 0;

void dfs(int u, int parent) {
    tin[u] = low[u] = timer++;
    for (int v : adj[u]) {
        if (v == parent) continue;
        if (tin[v] != -1) {
            low[u] = min(low[u], tin[v]);           // back edge
        } else {
            dfs(v, u);
            low[u] = min(low[u], low[v]);
            if (low[v] > tin[u]) bridges.push_back({u, v});
        }
    }
}

int main() {

    int n = 4;
    vector<vector<int>> conns = {{0, 1}, {1, 2}, {2, 0}, {1, 3}};
    adj.assign(n, {});
    for (auto& c : conns) {
        adj[c[0]].push_back(c[1]);
        adj[c[1]].push_back(c[0]);
    }
    tin.assign(n, -1);
    low.assign(n, -1);
    for (int u = 0; u < n; u++) if (tin[u] == -1) dfs(u, -1);

    for (auto& b : bridges) cout << b[0] << "-" << b[1] << " ";
    cout << endl;                           // 1-3

    return 0;
}
