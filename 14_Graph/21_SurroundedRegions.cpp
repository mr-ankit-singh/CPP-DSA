/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                          21.  SURROUNDED REGIONS                          ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : DFS from the border         Source : LeetCode 130
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Board of 'X' and 'O'. Capture every region of 'O' that is
 *    COMPLETELY surrounded by 'X' (flip it to 'X'). An 'O' region that
 *    touches the border can NOT be captured.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        X X X X              X X X X
 *        X O O X      ──►     X X X X      ◄ middle region captured
 *        X X O X              X X X X
 *        X O X X              X O X X      ◄ touches border → stays
 *
 *  How to identify  (WHY GRAPH? WHICH ALGORITHM?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal    : grid regions + "border" / "edge" decides the fate
 *  ✔ Why graph : 'O' cells are nodes, touching 'O' cells are edges
 *  ✔ Algorithm : think in REVERSE. Instead of checking every region
 *    ("does it reach the border?"), start DFS FROM every border 'O'
 *    and mark all cells it reaches as SAFE. Every 'O' not marked safe
 *    is surrounded → flip it.
 *
 *        step 1: DFS from border 'O's, mark safe ('S')
 *
 *        X X X X
 *        X O O X        border O at (3,1) → mark S
 *        X X O X
 *        X S X X
 *
 *        step 2: O → X (captured),  S → O (restore)
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME              SPACE
 *   ───────────────────────────────  ────────────────  ────────
 *   1. BFS each region, check border O(R × C)          O(R × C)
 *   2. DFS from border, mark safe    O(R × C)          O(R × C)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Check each region ->  BFS a region, remember if it hits the border,
│                        flip it if it never did
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
#include <queue>
using namespace std;

void solve(vector<string>& b) {
    int R = b.size(), C = b[0].size();
    vector<vector<bool>> seen(R, vector<bool>(C, false));
    int dr[] = {-1, 1, 0, 0}, dc[] = {0, 0, -1, 1};
    for (int r = 0; r < R; r++)
        for (int c = 0; c < C; c++) {
            if (b[r][c] != 'O' || seen[r][c]) continue;
            vector<pair<int, int>> region;
            bool border = false;
            queue<pair<int, int>> q;
            q.push({r, c});
            seen[r][c] = true;
            while (!q.empty()) {
                auto [x, y] = q.front(); q.pop();
                region.push_back({x, y});
                if (x == 0 || y == 0 || x == R - 1 || y == C - 1) border = true;
                for (int d = 0; d < 4; d++) {
                    int nx = x + dr[d], ny = y + dc[d];
                    if (nx < 0 || nx >= R || ny < 0 || ny >= C) continue;
                    if (b[nx][ny] != 'O' || seen[nx][ny]) continue;
                    seen[nx][ny] = true;
                    q.push({nx, ny});
                }
            }
            if (!border) for (auto [x, y] : region) b[x][y] = 'X';
        }
}

int main() {

    vector<string> b = {"XXXX", "XOOX", "XXOX", "XOXX"};
    solve(b);
    for (auto& row : b) cout << row << endl;
    // XXXX
    // XXXX
    // XXXX
    // XOXX

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  DFS from the border (BEST) ->  mark safe 'S', then O→X and S→O
│  ✔ Each cell visited at most once, simple code
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
using namespace std;

vector<string> b;
int R, C;

void markSafe(int r, int c) {
    if (r < 0 || r >= R || c < 0 || c >= C || b[r][c] != 'O') return;
    b[r][c] = 'S';
    markSafe(r + 1, c); markSafe(r - 1, c);
    markSafe(r, c + 1); markSafe(r, c - 1);
}

int main() {

    b = {"XXXX", "XOOX", "XXOX", "XOXX"};
    R = b.size(); C = b[0].size();
    for (int r = 0; r < R; r++) { markSafe(r, 0); markSafe(r, C - 1); }
    for (int c = 0; c < C; c++) { markSafe(0, c); markSafe(R - 1, c); }

    for (auto& row : b)
        for (char& ch : row) ch = (ch == 'S') ? 'O' : 'X';

    for (auto& row : b) cout << row << endl;
    // XXXX
    // XXXX
    // XXXX
    // XOXX

    return 0;
}
