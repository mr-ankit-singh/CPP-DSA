/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                      31.  FIND EVENTUAL SAFE STATES                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Reverse topo sort / colours Source : LeetCode 802
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Directed graph. A node is SAFE if EVERY path starting from it
 *    ends at a terminal node (no out-edges), i.e. it can never get
 *    stuck in a cycle. Return all safe nodes in sorted order.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        graph = [[1,2], [2,3], [5], [0], [5], [], []]
 *
 *            ┌──────────────────┐
 *            ▼                  │
 *           (0) ───► (1) ───► (3)      cycle 0 → 1 → 3 → 0  (unsafe)
 *            │        │
 *            ▼        │
 *           (2) ◄─────┘                2 → 5 only           (safe)
 *            │
 *            ▼
 *           (5) ◄─── (4)               4 → 5 only           (safe)
 *                                      5, 6 terminal        (safe)
 *           (6)
 *
 *        Output : [2, 4, 5, 6]
 *
 *  How to identify  (WHY GRAPH? WHICH ALGORITHM?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal    : directed graph + "every path ends", "never reaches a
 *    cycle", "terminal"
 *  ✔ Why graph : given as an adjacency list
 *  ✔ Algorithm 1 (DFS 3 colours): a node is UNSAFE if its DFS reaches
 *    a GRAY node (a cycle) or an unsafe node. Nodes that finish BLACK
 *    are safe.
 *  ✔ Algorithm 2 (reverse Kahn): reverse all edges. Terminal nodes now
 *    have in-degree 0. Kahn's BFS from them reaches exactly the nodes
 *    whose every path ends at a terminal → safe.
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME        SPACE
 *   ───────────────────────────────  ──────────  ──────────
 *   1. DFS with 3 colours            O(V + E)    O(V)
 *   2. reverse graph + Kahn          O(V + E)    O(V + E)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  DFS 3 colours ->  safe(u) = all neighbours safe and no gray reached
│  ✔ Node left GRAY after a cycle is found = unsafe forever
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

vector<vector<int>> g;
vector<int> color;                          // 0 white 1 gray 2 safe

bool safe(int u) {
    if (color[u] != 0) return color[u] == 2;
    color[u] = 1;
    for (int v : g[u])
        if (!safe(v)) return false;         // stays gray = unsafe
    color[u] = 2;
    return true;
}

int main() {

    g = {{1, 2}, {2, 3}, {5}, {0}, {5}, {}, {}};
    color.assign(g.size(), 0);
    for (int u = 0; u < (int)g.size(); u++)
        if (safe(u)) cout << u << " ";
    cout << endl;                           // 2 4 5 6

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Reverse graph + Kahn ->  out-degree 0 nodes start; remove them,
│                           whoever reaches out-degree 0 is safe too
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <queue>
using namespace std;

int main() {

    vector<vector<int>> g = {{1, 2}, {2, 3}, {5}, {0}, {5}, {}, {}};
    int n = g.size();
    vector<vector<int>> rev(n);
    vector<int> outdeg(n, 0);
    for (int u = 0; u < n; u++) {
        outdeg[u] = g[u].size();
        for (int v : g[u]) rev[v].push_back(u);
    }
    queue<int> q;
    for (int u = 0; u < n; u++) if (outdeg[u] == 0) q.push(u);
    vector<bool> isSafe(n, false);
    while (!q.empty()) {
        int u = q.front(); q.pop();
        isSafe[u] = true;
        for (int p : rev[u]) if (--outdeg[p] == 0) q.push(p);
    }
    for (int u = 0; u < n; u++) if (isSafe[u]) cout << u << " ";
    cout << endl;                           // 2 4 5 6

    return 0;
}
