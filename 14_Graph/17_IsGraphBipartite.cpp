/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                         17.  IS GRAPH BIPARTITE?                          ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : 2-colouring (BFS / DFS)     Source : LeetCode 785
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Can the nodes be split into TWO groups so that every edge goes
 *    from one group to the other (no edge inside a group)?
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        0 ─── 1                  0 ─── 1
 *        │     │                  │ \   │
 *        3 ─── 2                  3 ─── 2
 *
 *        groups {0,2} {1,3}       0-2 edge makes triangle 0-1-2
 *        → true ✔                 (odd cycle) → false ✘
 *
 *  How to identify  (WHY GRAPH? WHICH ALGORITHM?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal    : "two groups", "two teams", "no two connected in the
 *    same group", "possible bipartition", "dislike each other"
 *  ✔ Why graph : the conflicts / links between items are edges
 *  ✔ Algorithm : colour with 2 colours. Start RED; all neighbours BLUE;
 *    their neighbours RED... If a neighbour already has MY colour →
 *    impossible. Must run from EVERY uncoloured node (disconnected).
 *
 *        BFS colouring of the left graph:
 *
 *        0:R  →  1:B, 3:B   →  2:R (from 1)  → 3 is B, 2 is R ✔ OK
 *
 *        right graph:  0:R → 1:B, 2:B, 3:B → edge 1-2: both B ✘
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME        SPACE
 *   ───────────────────────────────  ──────────  ──────
 *   1. BFS colouring                 O(V + E)    O(V)
 *   2. DFS colouring                 O(V + E)    O(V)
 *   3. DSU: all neighbours of u in   O(E α(V))   O(V)
 *      one set, never with u
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  BFS colouring ->  color[v] = 1 - color[u]; same colour → false
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <queue>
using namespace std;

bool isBipartite(const vector<vector<int>>& g) {
    int n = g.size();
    vector<int> color(n, -1);
    for (int s = 0; s < n; s++) {
        if (color[s] != -1) continue;
        queue<int> q;
        q.push(s);
        color[s] = 0;
        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (int v : g[u]) {
                if (color[v] == -1) { color[v] = 1 - color[u]; q.push(v); }
                else if (color[v] == color[u]) return false;
            }
        }
    }
    return true;
}

int main() {

    cout << boolalpha;
    cout << isBipartite({{1, 3}, {0, 2}, {1, 3}, {0, 2}}) << endl;  // true
    cout << isBipartite({{1, 2, 3}, {0, 2}, {0, 1, 3}, {0, 2}}) << endl;
    // false

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  DFS colouring ->  paint(u, c): neighbours must get 1 - c
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

vector<int> color;

bool paint(const vector<vector<int>>& g, int u, int c) {
    color[u] = c;
    for (int v : g[u]) {
        if (color[v] == c) return false;
        if (color[v] == -1 && !paint(g, v, 1 - c)) return false;
    }
    return true;
}

bool isBipartite(const vector<vector<int>>& g) {
    color.assign(g.size(), -1);
    for (int u = 0; u < (int)g.size(); u++)
        if (color[u] == -1 && !paint(g, u, 0)) return false;
    return true;
}

int main() {

    cout << boolalpha;
    cout << isBipartite({{1, 3}, {0, 2}, {1, 3}, {0, 2}}) << endl;  // true
    cout << isBipartite({{1, 2, 3}, {0, 2}, {0, 1, 3}, {0, 2}}) << endl;
    // false

    return 0;
}


/*
┌── Approach 3 ─────────────────────────────────────────────────────────────┐
│  DSU ->  u must NOT be with any neighbour; all neighbours of u go in
│          the same set (they all get the opposite colour)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <numeric>
using namespace std;

vector<int> p;
int find(int x) { return p[x] == x ? x : p[x] = find(p[x]); }

bool isBipartite(const vector<vector<int>>& g) {
    int n = g.size();
    p.resize(n);
    iota(p.begin(), p.end(), 0);
    for (int u = 0; u < n; u++)
        for (int v : g[u]) {
            if (find(u) == find(v)) return false;   // same group ✘
            p[find(v)] = find(g[u][0]);             // neighbours together
        }
    return true;
}

int main() {

    cout << boolalpha;
    cout << isBipartite({{1, 3}, {0, 2}, {1, 3}, {0, 2}}) << endl;  // true
    cout << isBipartite({{1, 2, 3}, {0, 2}, {0, 1, 3}, {0, 2}}) << endl;
    // false

    return 0;
}
