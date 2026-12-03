/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                    24.  SHORTEST PATH IN BINARY MATRIX                    ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : BFS, 8 directions           Source : LeetCode 1091
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ n x n grid of 0 (open) and 1 (blocked). Go from top-left to
 *    bottom-right moving in 8 directions (diagonals allowed). Return
 *    the number of CELLS on the shortest path, or -1.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        0 0 0            1 2 .          path: (0,0) → (0,1) → (1,2)
 *        1 1 0    ──►     # # 3                → (2,2)
 *        1 1 0            # # 4          cells = 4
 *
 *        8 directions:   ↖ ↑ ↗
 *                        ←   →
 *                        ↙ ↓ ↘
 *
 *  How to identify  (WHY GRAPH? WHICH ALGORITHM?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal    : grid + "shortest path" + every move costs the same
 *  ✔ Why graph : open cells are nodes, the 8 moves are edges
 *  ✔ Algorithm : all moves cost 1 → BFS (NOT DFS: DFS finds A path,
 *    not the shortest, and is exponential if you try all paths)
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME              SPACE
 *   ───────────────────────────────  ────────────────  ────────
 *   1. DFS trying all paths          exponential ✘     O(n²)
 *   2. BFS  (best)                   O(n²)             O(n²)
 *
 *  Dry run of approach 2   (distance written in each cell)
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *   after layer 1      after layer 2      after layer 3      after 4
 *   1 . .              1 2 .              1 2 3              1 2 3
 *   # # .              # # .              # # 3              # # 3
 *   # # .              # # .              # # .              # # 4 ✔
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  DFS all paths (what NOT to do) ->  try every path, keep the minimum
│  ✔ Correct but exponential; only for tiny grids
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <climits>
#include <algorithm>
using namespace std;

int n, best = INT_MAX;
vector<vector<int>> g;

void dfs(int r, int c, int len) {
    if (r < 0 || r >= n || c < 0 || c >= n || g[r][c] != 0) return;
    if (len >= best) return;                // prune
    if (r == n - 1 && c == n - 1) { best = len; return; }
    g[r][c] = 2;                            // on current path
    for (int dr = -1; dr <= 1; dr++)
        for (int dc = -1; dc <= 1; dc++)
            if (dr || dc) dfs(r + dr, c + dc, len + 1);
    g[r][c] = 0;                            // backtrack
}

int main() {

    g = {{0, 0, 0}, {1, 1, 0}, {1, 1, 0}};
    n = 3;
    dfs(0, 0, 1);
    cout << (best == INT_MAX ? -1 : best) << endl;  // 4

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  BFS (BEST) ->  start (0,0) with distance 1, 8 neighbours each step
│  ✔ Blocked start or end → -1 right away
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <queue>
using namespace std;

int shortestPath(vector<vector<int>> g) {
    int n = g.size();
    if (g[0][0] || g[n - 1][n - 1]) return -1;
    queue<pair<int, int>> q;
    q.push({0, 0});
    g[0][0] = 1;                            // store distance in grid
    while (!q.empty()) {
        auto [r, c] = q.front(); q.pop();
        int d = g[r][c];
        if (r == n - 1 && c == n - 1) return d;
        for (int dr = -1; dr <= 1; dr++)
            for (int dc = -1; dc <= 1; dc++) {
                int nr = r + dr, nc = c + dc;
                if (nr < 0 || nr >= n || nc < 0 || nc >= n) continue;
                if (g[nr][nc] != 0) continue;
                g[nr][nc] = d + 1;
                q.push({nr, nc});
            }
    }
    return -1;
}

int main() {

    cout << shortestPath({{0, 0, 0}, {1, 1, 0}, {1, 1, 0}}) << endl;   // 4
    cout << shortestPath({{0, 1}, {1, 0}}) << endl;                    // 2
    cout << shortestPath({{1, 0}, {0, 0}}) << endl;                    // -1

    return 0;
}
