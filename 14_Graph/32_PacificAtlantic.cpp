/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                     32.  PACIFIC ATLANTIC WATER FLOW                      ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Reverse multi-source DFS    Source : LeetCode 417
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Island of heights. Pacific touches the TOP and LEFT edges,
 *    Atlantic touches the BOTTOM and RIGHT edges. Rain flows to a
 *    neighbour with height <= current. Return the cells from which
 *    water can reach BOTH oceans.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *                 Pacific ~ ~ ~ ~ ~
 *               ~  1   2   2   3  [5]  *
 *               ~  3   2   3  [4] [4]  *
 *               ~  2   4  [5]  3   1   *
 *               ~ [6] [7]  1   4   5   *
 *               ~ [5]  1   1   2   4   *
 *                  * * * * * Atlantic
 *
 *        [x] = reaches both oceans
 *        Output : (0,4) (1,3) (1,4) (2,2) (3,0) (3,1) (4,0)
 *
 *  How to identify  (WHY GRAPH? WHICH ALGORITHM?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal    : grid + "can reach the border / ocean" from many cells
 *  ✔ Why graph : cells = nodes, "water can flow" = directed edge
 *  ✔ Algorithm : checking every cell separately is slow. Think in
 *    REVERSE: start from the OCEAN cells and walk UPHILL (to neighbour
 *    with height >= current). Everything reached can flow down to
 *    that ocean. Do it for both oceans; answer = cells in BOTH sets.
 *        (same "start from the border" trick as file 21)
 *
 *        pacific reach:  P P P P P      atlantic reach:  . . . . A
 *                        P P P P P                       . . . A A
 *                        P P P . .                       . . A A A
 *                        P P . . .                       A A A A A
 *                        P . . . .                       A A A A A
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME              SPACE
 *   ───────────────────────────────  ────────────────  ────────
 *   1. DFS from every cell           O((R × C)²)       O(R × C)
 *   2. reverse DFS from both oceans  O(R × C)          O(R × C)
 */


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Reverse DFS from oceans (BEST) ->  climb uphill from the borders,
│                                     answer = in both reach sets
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

vector<vector<int>> h;
int R, C;

void climb(int r, int c, vector<vector<bool>>& ok) {
    ok[r][c] = true;
    int dr[] = {-1, 1, 0, 0}, dc[] = {0, 0, -1, 1};
    for (int d = 0; d < 4; d++) {
        int nr = r + dr[d], nc = c + dc[d];
        if (nr < 0 || nr >= R || nc < 0 || nc >= C || ok[nr][nc]) continue;
        if (h[nr][nc] < h[r][c]) continue;  // must go uphill (or flat)
        climb(nr, nc, ok);
    }
}

int main() {

    h = {{1, 2, 2, 3, 5},
         {3, 2, 3, 4, 4},
         {2, 4, 5, 3, 1},
         {6, 7, 1, 4, 5},
         {5, 1, 1, 2, 4}};
    R = h.size(); C = h[0].size();
    vector<vector<bool>> pac(R, vector<bool>(C)), atl(R, vector<bool>(C));
    for (int r = 0; r < R; r++) { climb(r, 0, pac); climb(r, C - 1, atl); }
    for (int c = 0; c < C; c++) { climb(0, c, pac); climb(R - 1, c, atl); }

    for (int r = 0; r < R; r++)
        for (int c = 0; c < C; c++)
            if (pac[r][c] && atl[r][c]) cout << "(" << r << "," << c << ") ";
    cout << endl;   // (0,4) (1,3) (1,4) (2,2) (3,0) (3,1) (4,0)

    return 0;
}


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  DFS from every cell ->  flow downhill, record which oceans are hit
│  ✔ Correct but repeats a lot of work
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

vector<vector<int>> h;
int R, C;
bool pac, atl;

void flow(int r, int c, vector<vector<bool>>& seen) {
    if (r == 0 || c == 0) pac = true;
    if (r == R - 1 || c == C - 1) atl = true;
    seen[r][c] = true;
    int dr[] = {-1, 1, 0, 0}, dc[] = {0, 0, -1, 1};
    for (int d = 0; d < 4; d++) {
        int nr = r + dr[d], nc = c + dc[d];
        if (nr < 0 || nr >= R || nc < 0 || nc >= C || seen[nr][nc]) continue;
        if (h[nr][nc] > h[r][c]) continue;  // water flows down / flat
        flow(nr, nc, seen);
    }
}

int main() {

    h = {{1, 2, 2, 3, 5},
         {3, 2, 3, 4, 4},
         {2, 4, 5, 3, 1},
         {6, 7, 1, 4, 5},
         {5, 1, 1, 2, 4}};
    R = h.size(); C = h[0].size();
    for (int r = 0; r < R; r++)
        for (int c = 0; c < C; c++) {
            vector<vector<bool>> seen(R, vector<bool>(C, false));
            pac = atl = false;
            flow(r, c, seen);
            if (pac && atl) cout << "(" << r << "," << c << ") ";
        }
    cout << endl;   // (0,4) (1,3) (1,4) (2,2) (3,0) (3,1) (4,0)

    return 0;
}
