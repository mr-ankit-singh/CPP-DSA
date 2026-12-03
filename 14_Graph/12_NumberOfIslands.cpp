/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                          12.  NUMBER OF ISLANDS                           ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Grid DFS / BFS / DSU        Source : LeetCode 200
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Grid of '1' (land) and '0' (water). An island = land cells joined
 *    up / down / left / right. Count the islands.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        1 1 0 0 0              A A . . .
 *        1 1 0 0 0      ──►     A A . . .        3 islands: A, B, C
 *        0 0 1 0 0              . . B . .
 *        0 0 0 1 1              . . . C C
 *
 *  How to identify  (WHY GRAPH? WHICH ALGORITHM?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal    : grid + "connected land" + "count groups"
 *  ✔ Why graph : each land cell is a NODE, touching land cells share
 *    an EDGE. An island = a CONNECTED COMPONENT.
 *  ✔ Algorithm : scan the grid; every time we find unvisited land,
 *    count++ and flood the whole island (DFS / BFS) so we never
 *    count it again. (DSU also works.)
 *
 *  Approaches  (R x C grid)
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME        SPACE
 *   ───────────────────────────────  ──────────  ─────────────────
 *   1. DFS flood (sink the island)   O(R × C)    O(R × C) stack
 *   2. BFS flood                     O(R × C)    O(min(R, C)) queue
 *   3. DSU on land cells             O(R×C α)    O(R × C)
 *
 *  Dry run of approach 1
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *   scan (0,0) = '1' → count = 1 → sink A:
 *
 *        1 1 0 0 0         0 0 0 0 0
 *        1 1 0 0 0   ──►   0 0 0 0 0      (all of A turned to '0')
 *        0 0 1 0 0         0 0 1 0 0
 *        0 0 0 1 1         0 0 0 1 1
 *
 *   scan (2,2) = '1' → count = 2 → sink B
 *   scan (3,3) = '1' → count = 3 → sink C        answer = 3 ✔
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  DFS flood ->  for each '1': count++, sink it and all its neighbours
│  ✔ Changing '1' to '0' marks visited without an extra array
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
using namespace std;

void sink(vector<string>& g, int r, int c) {
    if (r < 0 || r >= (int)g.size() || c < 0 || c >= (int)g[0].size()) return;
    if (g[r][c] != '1') return;
    g[r][c] = '0';
    sink(g, r + 1, c); sink(g, r - 1, c);
    sink(g, r, c + 1); sink(g, r, c - 1);
}

int numIslands(vector<string> g) {
    int count = 0;
    for (int r = 0; r < (int)g.size(); r++)
        for (int c = 0; c < (int)g[0].size(); c++)
            if (g[r][c] == '1') { count++; sink(g, r, c); }
    return count;
}

int main() {

    cout << numIslands({"11000", "11000", "00100", "00011"}) << endl;  // 3
    cout << numIslands({"11110", "11010", "11000", "00000"}) << endl;  // 1

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  BFS flood ->  queue of cells, mark when pushing
│  ✔ No deep recursion → safe for very big grids
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
#include <queue>
using namespace std;

int numIslands(vector<string> g) {
    int R = g.size(), C = g[0].size(), count = 0;
    int dr[] = {-1, 1, 0, 0}, dc[] = {0, 0, -1, 1};
    for (int r = 0; r < R; r++)
        for (int c = 0; c < C; c++) {
            if (g[r][c] != '1') continue;
            count++;
            queue<pair<int, int>> q;
            q.push({r, c});
            g[r][c] = '0';
            while (!q.empty()) {
                auto [x, y] = q.front(); q.pop();
                for (int d = 0; d < 4; d++) {
                    int nx = x + dr[d], ny = y + dc[d];
                    if (nx < 0 || nx >= R || ny < 0 || ny >= C) continue;
                    if (g[nx][ny] != '1') continue;
                    g[nx][ny] = '0';
                    q.push({nx, ny});
                }
            }
        }
    return count;
}

int main() {

    cout << numIslands({"11000", "11000", "00100", "00011"}) << endl;  // 3

    return 0;
}


/*
┌── Approach 3 ─────────────────────────────────────────────────────────────┐
│  DSU ->  every land cell is a set; unite with right and down land
│  ✔ islands = land cells - successful unions
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
#include <numeric>
using namespace std;

vector<int> p;
int find(int x) { return p[x] == x ? x : p[x] = find(p[x]); }

int numIslands(const vector<string>& g) {
    int R = g.size(), C = g[0].size(), count = 0;
    p.resize(R * C);
    iota(p.begin(), p.end(), 0);
    for (int r = 0; r < R; r++)
        for (int c = 0; c < C; c++) {
            if (g[r][c] != '1') continue;
            count++;                        // new land cell
            int id = r * C + c;
            if (r + 1 < R && g[r + 1][c] == '1') {
                int a = find(id), b = find(id + C);
                if (a != b) { p[a] = b; count--; }
            }
            if (c + 1 < C && g[r][c + 1] == '1') {
                int a = find(id), b = find(id + 1);
                if (a != b) { p[a] = b; count--; }
            }
        }
    return count;
}

int main() {

    cout << numIslands({"11000", "11000", "00100", "00011"}) << endl;  // 3

    return 0;
}
