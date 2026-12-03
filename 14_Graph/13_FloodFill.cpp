/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                              13.  FLOOD FILL                              ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Grid DFS / BFS              Source : LeetCode 733
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Image = grid of colours. Starting at (sr, sc), change the colour
 *    of that pixel and ALL pixels connected to it (4 directions) with
 *    the SAME original colour, to newColor.
 *  ✔ Like the "paint bucket" tool in MS Paint
 *
 *  Example   (start (1,1), newColor = 2)
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        1 1 1              2 2 2
 *        1 [1] 0    ──►     2 2 0
 *        1 0 1              2 0 1      ◄ (2,2) is 1 but NOT connected
 *
 *  How to identify  (WHY GRAPH? WHICH ALGORITHM?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal    : "connected pixels / cells of the same colour"
 *  ✔ Why graph : pixels are nodes; same-colour neighbours are edges
 *  ✔ Algorithm : DFS / BFS from the start, paint as you go. Painting
 *    the pixel also marks it as visited.
 *  ⚠ Trap: if newColor == oldColor, return at once (or DFS loops
 *    forever, because painted cells still look "unvisited")
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME        SPACE
 *   ───────────────────────────────  ──────────  ──────────
 *   1. DFS (recursive)               O(R × C)    O(R × C)
 *   2. BFS (queue)                   O(R × C)    O(R × C)
 *
 *  Dry run of approach 1  (order of painting)
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        start (1,1) → up (0,1) → up out → left (0,0) → down (1,0)
 *        → down (2,0) → ... every connected 1 becomes 2
 *
 *        → back up to (0,1) → right (0,2)
 *
 *        paint order:   3 2 6
 *                       4 1 .        (directions tried: up, down,
 *                       5 . .         left, right)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  DFS ->  if pixel == old colour: paint it, recurse 4 ways
│  ✔ Time O(R × C)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

void dfs(vector<vector<int>>& img, int r, int c, int oldC, int newC) {
    if (r < 0 || r >= (int)img.size() || c < 0 || c >= (int)img[0].size())
        return;
    if (img[r][c] != oldC) return;
    img[r][c] = newC;
    dfs(img, r - 1, c, oldC, newC);
    dfs(img, r + 1, c, oldC, newC);
    dfs(img, r, c - 1, oldC, newC);
    dfs(img, r, c + 1, oldC, newC);
}

vector<vector<int>> floodFill(vector<vector<int>> img, int sr, int sc,
                              int color) {
    if (img[sr][sc] != color) dfs(img, sr, sc, img[sr][sc], color);
    return img;
}

int main() {

    auto out = floodFill({{1, 1, 1}, {1, 1, 0}, {1, 0, 1}}, 1, 1, 2);
    for (auto& row : out) {
        for (int x : row) cout << x << " ";
        cout << endl;
    }
    // 2 2 2
    // 2 2 0
    // 2 0 1

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  BFS ->  queue of pixels, paint when pushing
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <queue>
using namespace std;

vector<vector<int>> floodFill(vector<vector<int>> img, int sr, int sc,
                              int color) {
    int oldC = img[sr][sc];
    if (oldC == color) return img;
    int R = img.size(), C = img[0].size();
    int dr[] = {-1, 1, 0, 0}, dc[] = {0, 0, -1, 1};
    queue<pair<int, int>> q;
    q.push({sr, sc});
    img[sr][sc] = color;
    while (!q.empty()) {
        auto [r, c] = q.front(); q.pop();
        for (int d = 0; d < 4; d++) {
            int nr = r + dr[d], nc = c + dc[d];
            if (nr < 0 || nr >= R || nc < 0 || nc >= C) continue;
            if (img[nr][nc] != oldC) continue;
            img[nr][nc] = color;
            q.push({nr, nc});
        }
    }
    return img;
}

int main() {

    auto out = floodFill({{1, 1, 1}, {1, 1, 0}, {1, 0, 1}}, 1, 1, 2);
    for (auto& row : out) {
        for (int x : row) cout << x << " ";
        cout << endl;
    }
    // 2 2 2
    // 2 2 0
    // 2 0 1

    return 0;
}
