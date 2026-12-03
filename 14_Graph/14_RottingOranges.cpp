/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                           14.  ROTTING ORANGES                            ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Multi-source BFS            Source : LeetCode 994
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ 0 = empty, 1 = fresh orange, 2 = rotten orange
 *  ✔ Every minute, each rotten orange rots its 4 neighbours (fresh ones)
 *  ✔ Return the minutes until no fresh orange is left, or -1 if
 *    some can never rot
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        minute 0      minute 1      minute 2      minute 3      minute 4
 *
 *        2 1 1         2 2 1         2 2 2         2 2 2         2 2 2
 *        1 1 0         2 1 0         2 2 0         2 2 0         2 2 0
 *        0 1 1         0 1 1         0 1 1         0 2 1         0 2 2
 *
 *        Output : 4
 *
 *  How to identify  (WHY GRAPH? WHICH ALGORITHM?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal    : "spreads to neighbours every minute", "minimum time"
 *  ✔ Why graph : cells are nodes, neighbours are edges
 *  ✔ Algorithm : BFS gives the time each cell is reached (layers =
 *    minutes). ALL rotten oranges start together → push ALL of them
 *    into the queue first = MULTI-SOURCE BFS.
 *  ✔ Why not one BFS per rotten orange? That repeats work (slow) and
 *    you'd need the minimum over all sources anyway.
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME              SPACE
 *   ───────────────────────────────  ────────────────  ────────
 *   1. simulate minute by minute     O((R×C)²)         O(R × C)
 *   2. multi-source BFS  (best)      O(R × C)          O(R × C)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Simulation ->  each minute scan the grid, rot neighbours of rotten
│  ✔ Easy to think, but rescans the whole grid every minute
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int orangesRotting(vector<vector<int>> g) {
    int R = g.size(), C = g[0].size(), minutes = 0;
    int dr[] = {-1, 1, 0, 0}, dc[] = {0, 0, -1, 1};
    while (true) {
        vector<vector<int>> next = g;
        bool changed = false;
        for (int r = 0; r < R; r++)
            for (int c = 0; c < C; c++) {
                if (g[r][c] != 2) continue;
                for (int d = 0; d < 4; d++) {
                    int nr = r + dr[d], nc = c + dc[d];
                    if (nr >= 0 && nr < R && nc >= 0 && nc < C &&
                        g[nr][nc] == 1) {
                        next[nr][nc] = 2;
                        changed = true;
                    }
                }
            }
        if (!changed) break;
        g = next;
        minutes++;
    }
    for (auto& row : g)
        for (int x : row) if (x == 1) return -1;
    return minutes;
}

int main() {

    cout << orangesRotting({{2, 1, 1}, {1, 1, 0}, {0, 1, 1}}) << endl;  // 4
    cout << orangesRotting({{2, 1, 1}, {0, 1, 1}, {1, 0, 1}}) << endl;  // -1

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Multi-source BFS (BEST) ->  push all 2s, BFS layer = 1 minute
│  ✔ Count fresh oranges; answer -1 if any remain
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <queue>
using namespace std;

int orangesRotting(vector<vector<int>> g) {
    int R = g.size(), C = g[0].size(), fresh = 0;
    queue<pair<int, int>> q;
    for (int r = 0; r < R; r++)
        for (int c = 0; c < C; c++) {
            if (g[r][c] == 2) q.push({r, c});   // ALL sources
            if (g[r][c] == 1) fresh++;
        }
    int dr[] = {-1, 1, 0, 0}, dc[] = {0, 0, -1, 1};
    int minutes = 0;
    while (!q.empty() && fresh > 0) {
        int sz = q.size();                  // one minute
        while (sz--) {
            auto [r, c] = q.front(); q.pop();
            for (int d = 0; d < 4; d++) {
                int nr = r + dr[d], nc = c + dc[d];
                if (nr < 0 || nr >= R || nc < 0 || nc >= C) continue;
                if (g[nr][nc] != 1) continue;
                g[nr][nc] = 2;
                fresh--;
                q.push({nr, nc});
            }
        }
        minutes++;
    }
    return fresh == 0 ? minutes : -1;
}

int main() {

    cout << orangesRotting({{2, 1, 1}, {1, 1, 0}, {0, 1, 1}}) << endl;  // 4
    cout << orangesRotting({{2, 1, 1}, {0, 1, 1}, {1, 0, 1}}) << endl;  // -1
    cout << orangesRotting({{0, 2}}) << endl;                          // 0

    return 0;
}
