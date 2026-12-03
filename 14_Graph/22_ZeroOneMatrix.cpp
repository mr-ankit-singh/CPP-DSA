/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                22.  01 MATRIX  (distance to the nearest 0)                ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Multi-source BFS            Source : LeetCode 542
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Grid of 0s and 1s. For every cell, find the distance (number of
 *    up/down/left/right steps) to the NEAREST 0.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        0 0 0              0 0 0
 *        0 1 0      ──►     0 1 0
 *        1 1 1              1 2 1
 *
 *  How to identify  (WHY GRAPH? WHICH ALGORITHM?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal    : "distance to the NEAREST x" for every cell
 *  ✔ Why graph : cells are nodes, steps are edges (all cost 1)
 *  ✔ Algorithm : BFS gives shortest distance. Running BFS from EVERY 1
 *    is slow. Flip it: start BFS from ALL 0s at once (multi-source).
 *    The first time BFS reaches a cell is its distance to the nearest 0.
 *
 *        BFS layers from all 0s:
 *
 *        layer 0:  every 0                     0 0 0
 *        layer 1:  cells next to a 0           0 1 0
 *        layer 2:  cells next to layer 1       1 2 1
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME              SPACE
 *   ───────────────────────────────  ────────────────  ────────
 *   1. BFS from every 1              O((R × C)²)       O(R × C)
 *   2. multi-source BFS from 0s      O(R × C)          O(R × C)
 *   3. 2-pass DP (top-left, then     O(R × C)          O(1) extra
 *      bottom-right)
 */


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Multi-source BFS (BEST) ->  push all 0s with dist 0, BFS outward
│  ✔ dist = -1 means not reached yet
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <queue>
using namespace std;

vector<vector<int>> updateMatrix(const vector<vector<int>>& m) {
    int R = m.size(), C = m[0].size();
    vector<vector<int>> dist(R, vector<int>(C, -1));
    queue<pair<int, int>> q;
    for (int r = 0; r < R; r++)
        for (int c = 0; c < C; c++)
            if (m[r][c] == 0) { dist[r][c] = 0; q.push({r, c}); }
    int dr[] = {-1, 1, 0, 0}, dc[] = {0, 0, -1, 1};
    while (!q.empty()) {
        auto [r, c] = q.front(); q.pop();
        for (int d = 0; d < 4; d++) {
            int nr = r + dr[d], nc = c + dc[d];
            if (nr < 0 || nr >= R || nc < 0 || nc >= C) continue;
            if (dist[nr][nc] != -1) continue;
            dist[nr][nc] = dist[r][c] + 1;
            q.push({nr, nc});
        }
    }
    return dist;
}

int main() {

    for (auto& row : updateMatrix({{0, 0, 0}, {0, 1, 0}, {1, 1, 1}})) {
        for (int x : row) cout << x << " ";
        cout << endl;
    }
    // 0 0 0
    // 0 1 0
    // 1 2 1

    return 0;
}


/*
┌── Approach 3 ─────────────────────────────────────────────────────────────┐
│  Two-pass DP ->  pass 1 from top-left (up, left), pass 2 from
│                  bottom-right (down, right)
│  ✔ Nearest 0 is in one of the 4 "quarter" directions
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

vector<vector<int>> updateMatrix(vector<vector<int>> m) {
    int R = m.size(), C = m[0].size(), INF = 1e9;
    for (int r = 0; r < R; r++)
        for (int c = 0; c < C; c++) {
            if (m[r][c] == 0) continue;
            int best = INF;
            if (r > 0) best = min(best, m[r - 1][c] + 1);
            if (c > 0) best = min(best, m[r][c - 1] + 1);
            m[r][c] = best;
        }
    for (int r = R - 1; r >= 0; r--)
        for (int c = C - 1; c >= 0; c--) {
            if (r + 1 < R) m[r][c] = min(m[r][c], m[r + 1][c] + 1);
            if (c + 1 < C) m[r][c] = min(m[r][c], m[r][c + 1] + 1);
        }
    return m;
}

int main() {

    for (auto& row : updateMatrix({{0, 0, 0}, {0, 1, 0}, {1, 1, 1}})) {
        for (int x : row) cout << x << " ";
        cout << endl;
    }
    // 0 0 0
    // 0 1 0
    // 1 2 1

    return 0;
}
