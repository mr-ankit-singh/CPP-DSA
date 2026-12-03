/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                      23.  RAT IN A MAZE  (all paths)                      ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Grid backtracking           Source : GFG "Rat in a maze"
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ n × n grid: 1 = open, 0 = blocked. A rat starts at (0,0) and must
 *    reach (n-1, n-1). Moves: D (down), L (left), R (right), U (up).
 *    A cell can't be visited twice in one path. Return ALL paths as
 *    strings, in sorted order.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        1 0 0 0          path "DDRDRR":        path "DRDDRR":
 *        1 1 0 1          S . . .               S . . .
 *        1 1 0 0          ↓ . . .               ↓ → . .
 *        0 1 1 1          ↓ → . .               . ↓ . .
 *                         . ↓ → E               . ↓ → E
 *
 *        Output: DDRDRR  DRDDRR
 *
 *  How to identify  (WHY BACKTRACKING?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "ALL paths" in a grid, cells used once per path
 *  ✔ Reason  : from each cell try the 4 moves (in D, L, R, U order →
 *    answers come out sorted). Mark the cell while it is on the path,
 *    unmark when returning so OTHER paths can use it.
 *  ✔ Compare: "shortest path" → BFS (Graph folder), "ALL paths" →
 *    backtracking
 *
 *  Search tree  (letters = moves, ✘ = blocked / visited / outside)
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        (0,0)
 *         └ D (1,0)
 *            ├ D (2,0)
 *            │  ├ D ✘ blocked     L ✘ outside
 *            │  └ R (2,1)
 *            │     ├ D (3,1)
 *            │     │  └ R (3,2) ─ R (3,3) ✔  "DDRDRR"
 *            │     └ U (1,1) ─ ... dead end
 *            └ R (1,1)
 *               └ D (2,1) ─ D (3,1) ─ R (3,2) ─ R (3,3) ✔  "DRDDRR"
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME          SPACE
 *   ───────────────────────────────  ────────────  ──────────
 *   1. backtracking + visited[][]    O(4^(n²))     O(n²)
 *      (pruning makes it far smaller in practice)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Backtracking ->  try D, L, R, U; mark cell, recurse, unmark
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
using namespace std;

int n;
vector<vector<int>> m;
vector<string> res;
string path;
const int dr[] = {1, 0, 0, -1};
const int dc[] = {0, -1, 1, 0};
const char mv[] = {'D', 'L', 'R', 'U'};      // sorted order

void dfs(int r, int c) {
    if (r == n - 1 && c == n - 1) { res.push_back(path); return; }
    m[r][c] = 0;                            // mark (visited)
    for (int k = 0; k < 4; k++) {
        int nr = r + dr[k], nc = c + dc[k];
        if (nr < 0 || nr >= n || nc < 0 || nc >= n || m[nr][nc] == 0)
            continue;
        path.push_back(mv[k]);
        dfs(nr, nc);
        path.pop_back();
    }
    m[r][c] = 1;                            // unmark
}

int main() {

    m = {{1, 0, 0, 0}, {1, 1, 0, 1}, {1, 1, 0, 0}, {0, 1, 1, 1}};
    n = m.size();
    if (m[0][0] == 1) dfs(0, 0);
    for (auto& p : res) cout << p << " ";
    cout << endl;                           // DDRDRR DRDDRR

    return 0;
}
