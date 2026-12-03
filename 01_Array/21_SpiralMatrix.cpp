/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                            21.  SPIRAL MATRIX                             ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Four boundaries             Source : LeetCode 54
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Return all elements of the matrix in spiral order (clockwise from
 *    the top-left)
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        1 ── 2 ── 3 ── 4
 *                       │
 *        5 ── 6 ── 7    8          Output: 1 2 3 4 8 12 11 10 9 5 6 7
 *        │              │
 *        9 ── 10 ─ 11 ─ 12
 *
 *  How to identify  (WHICH ARRAY TECHNIQUE?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal    : "spiral", "layer by layer", "clockwise"
 *  ✔ Technique : keep 4 walls: top, bottom, left, right. Walk one side,
 *    then move that wall inward. Repeat while top <= bottom and
 *    left <= right.
 *
 *        round 1:
 *          → top row    (left..right)    then top++
 *          ↓ right col  (top..bottom)    then right--
 *          ← bottom row (right..left)    then bottom--   (if top<=bottom)
 *          ↑ left col   (bottom..top)    then left++     (if left<=right)
 *
 *  ⚠ The two "if" checks stop a single remaining row / column from
 *    being printed twice
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME        SPACE
 *   ───────────────────────────────  ──────────  ──────────
 *   1. direction array + visited     O(R × C)    O(R × C)
 *   2. four boundaries  (best)       O(R × C)    O(1) extra
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Direction array + visited ->  turn right when the next cell is
│                                outside or already visited
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {

    vector<vector<int>> m = {{1, 2, 3, 4}, {5, 6, 7, 8}, {9, 10, 11, 12}};
    int R = m.size(), C = m[0].size();
    vector<vector<bool>> seen(R, vector<bool>(C, false));
    int dr[] = {0, 1, 0, -1}, dc[] = {1, 0, -1, 0};    // → ↓ ← ↑
    int r = 0, c = 0, d = 0;
    for (int k = 0; k < R * C; k++) {
        cout << m[r][c] << " ";
        seen[r][c] = true;
        int nr = r + dr[d], nc = c + dc[d];
        if (nr < 0 || nr >= R || nc < 0 || nc >= C || seen[nr][nc]) {
            d = (d + 1) % 4;                // turn right
            nr = r + dr[d]; nc = c + dc[d];
        }
        r = nr; c = nc;
    }
    cout << endl;                           // 1 2 3 4 8 12 11 10 9 5 6 7

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Four boundaries (BEST) ->  top / bottom / left / right walls
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

vector<int> spiral(const vector<vector<int>>& m) {
    vector<int> res;
    int top = 0, bot = m.size() - 1, left = 0, right = m[0].size() - 1;
    while (top <= bot && left <= right) {
        for (int c = left; c <= right; c++) res.push_back(m[top][c]);
        top++;
        for (int r = top; r <= bot; r++) res.push_back(m[r][right]);
        right--;
        if (top <= bot) {
            for (int c = right; c >= left; c--) res.push_back(m[bot][c]);
            bot--;
        }
        if (left <= right) {
            for (int r = bot; r >= top; r--) res.push_back(m[r][left]);
            left++;
        }
    }
    return res;
}

int main() {

    for (int x : spiral({{1, 2, 3, 4}, {5, 6, 7, 8}, {9, 10, 11, 12}}))
        cout << x << " ";
    cout << endl;                           // 1 2 3 4 8 12 11 10 9 5 6 7

    for (int x : spiral({{1, 2, 3}})) cout << x << " ";     // one row
    cout << endl;                           // 1 2 3

    return 0;
}
