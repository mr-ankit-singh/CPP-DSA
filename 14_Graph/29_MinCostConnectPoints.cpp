/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                    29.  MIN COST TO CONNECT ALL POINTS                    ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Minimum spanning tree       Source : LeetCode 1584
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Points on a 2D plane. Cost to connect two points = Manhattan
 *    distance |x1 - x2| + |y1 - y2|. Return the minimum cost to
 *    connect ALL points (any path between any two is enough).
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        points = [0,0] [2,2] [3,10] [5,2] [7,0]
 *
 *        y
 *        10 │        C(3,10)
 *           │          │ 9
 *         2 │     B(2,2) ── D(5,2)        chosen edges:
 *           │    /4    3        \4         A-B 4, B-D 3, D-E 4, B-C 9
 *         0 │ A(0,0)            E(7,0)
 *           └──────────────────────── x    total = 20
 *
 *  How to identify  (WHY GRAPH? WHICH ALGORITHM?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal    : "connect ALL" + "minimum total cost"
 *  ✔ Why graph : points are nodes; EVERY pair is an edge with weight =
 *    distance (a complete graph)
 *  ✔ Algorithm : that is exactly a MINIMUM SPANNING TREE
 *        dense graph (N² edges) → Prim with a simple array is O(N²)
 *        Kruskal must sort N² edges → O(N² log N)
 *
 *  Approaches  (N points)
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME              SPACE
 *   ───────────────────────────────  ────────────────  ──────
 *   1. Kruskal (all N² edges + DSU)  O(N² log N)       O(N²)
 *   2. Prim with array  (best)       O(N²)             O(N)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Kruskal ->  build all pairs, sort by cost, DSU skip cycles
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <array>
#include <numeric>
#include <algorithm>
#include <cstdlib>
using namespace std;

vector<int> p;
int find(int x) { return p[x] == x ? x : p[x] = find(p[x]); }

int minCost(const vector<vector<int>>& pts) {
    int n = pts.size();
    vector<array<int, 3>> edges;
    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++)
            edges.push_back({abs(pts[i][0] - pts[j][0]) +
                             abs(pts[i][1] - pts[j][1]), i, j});
    sort(edges.begin(), edges.end());
    p.resize(n);
    iota(p.begin(), p.end(), 0);
    int total = 0, used = 0;
    for (auto [w, a, b] : edges) {
        int ra = find(a), rb = find(b);
        if (ra == rb) continue;
        p[ra] = rb;
        total += w;
        if (++used == n - 1) break;
    }
    return total;
}

int main() {

    cout << minCost({{0, 0}, {2, 2}, {3, 10}, {5, 2}, {7, 0}}) << endl;  // 20
    cout << minCost({{3, 12}, {-2, 5}, {-4, 1}}) << endl;               // 18

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Prim with an array (BEST for dense) ->  best[v] = cheapest edge from
│                                          the tree to v
│  ✔ Each round: pick the cheapest unused point, update the others
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <climits>
#include <cstdlib>
#include <algorithm>
using namespace std;

int minCost(const vector<vector<int>>& pts) {
    int n = pts.size(), total = 0;
    vector<int> best(n, INT_MAX);
    vector<bool> inTree(n, false);
    best[0] = 0;
    for (int round = 0; round < n; round++) {
        int u = -1;
        for (int i = 0; i < n; i++)
            if (!inTree[i] && (u == -1 || best[i] < best[u])) u = i;
        inTree[u] = true;
        total += best[u];
        for (int v = 0; v < n; v++) {
            if (inTree[v]) continue;
            int d = abs(pts[u][0] - pts[v][0]) + abs(pts[u][1] - pts[v][1]);
            best[v] = min(best[v], d);
        }
    }
    return total;
}

int main() {

    cout << minCost({{0, 0}, {2, 2}, {3, 10}, {5, 2}, {7, 0}}) << endl;  // 20
    cout << minCost({{3, 12}, {-2, 5}, {-4, 1}}) << endl;               // 18

    return 0;
}
