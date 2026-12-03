/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                         27.  REDUNDANT CONNECTION                         ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : DSU cycle detection         Source : LeetCode 684
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ A tree with n nodes got ONE extra edge, so now it has a cycle.
 *    Edges are given in order. Return the edge that can be removed to
 *    make it a tree again (if many, the one that appears LAST).
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        edges = [[1,2], [1,3], [2,3]]
 *
 *            1
 *           / \             adding 2-3 closes the loop 1-2-3
 *          2 ─ 3            → answer [2, 3]
 *
 *  How to identify  (WHY GRAPH? WHICH ALGORITHM?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal    : "extra edge", "makes a cycle", edges added one by one
 *  ✔ Why graph : nodes and edges are given directly
 *  ✔ Algorithm : add edges one by one with DSU. The FIRST edge whose
 *    two ends are ALREADY in the same group closes a cycle → answer.
 *    (Because edges are processed in order, it is also the last one
 *    in the input that could be removed.)
 *
 *        DSU steps:
 *
 *        edge 1-2 : groups {1,2} {3}         unite
 *        edge 1-3 : groups {1,2,3}           unite
 *        edge 2-3 : find(2) == find(3) ✘     → REDUNDANT ✔
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME          SPACE
 *   ───────────────────────────────  ────────────  ──────
 *   1. for each edge, DFS "is v      O(n²)         O(n)
 *      already reachable from u?"
 *   2. DSU  (best)                   O(n α(n))     O(n)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  DFS check ->  before adding u-v, see if u can already reach v
│  ✔ If yes, u-v closes a cycle
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

bool reach(const vector<vector<int>>& adj, int u, int t, vector<bool>& vis) {
    if (u == t) return true;
    vis[u] = true;
    for (int v : adj[u])
        if (!vis[v] && reach(adj, v, t, vis)) return true;
    return false;
}

vector<int> redundant(const vector<vector<int>>& edges) {
    int n = edges.size();
    vector<vector<int>> adj(n + 1);
    for (auto& e : edges) {
        vector<bool> vis(n + 1, false);
        if (reach(adj, e[0], e[1], vis)) return e;
        adj[e[0]].push_back(e[1]);
        adj[e[1]].push_back(e[0]);
    }
    return {};
}

int main() {

    auto r = redundant({{1, 2}, {1, 3}, {2, 3}});
    cout << r[0] << " " << r[1] << endl;    // 2 3

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  DSU (BEST) ->  find(u) == find(v) before uniting → answer
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <numeric>
using namespace std;

vector<int> p;
int find(int x) { return p[x] == x ? x : p[x] = find(p[x]); }

vector<int> redundant(const vector<vector<int>>& edges) {
    p.resize(edges.size() + 1);
    iota(p.begin(), p.end(), 0);
    for (auto& e : edges) {
        int a = find(e[0]), b = find(e[1]);
        if (a == b) return e;               // already connected
        p[a] = b;
    }
    return {};
}

int main() {

    auto r1 = redundant({{1, 2}, {1, 3}, {2, 3}});
    cout << r1[0] << " " << r1[1] << endl;  // 2 3

    //   5 ─ 1 ─ 2
    //       │   │       edges: 1-2, 2-3, 3-4, 1-4, 1-5
    //       4 ─ 3       1-4 closes the square 1-2-3-4
    auto r2 = redundant({{1, 2}, {2, 3}, {3, 4}, {1, 4}, {1, 5}});
    cout << r2[0] << " " << r2[1] << endl;  // 1 4

    return 0;
}
