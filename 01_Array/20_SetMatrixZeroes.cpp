/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                          20.  SET MATRIX ZEROES                           ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : In-place markers            Source : LeetCode 73
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ If a cell is 0, set its WHOLE row and column to 0. In place.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        1 1 1              1 0 1
 *        1 0 1      ──►     0 0 0
 *        1 1 1              1 0 1
 *
 *  How to identify  (WHICH ARRAY TECHNIQUE?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal    : matrix + "in place" + "O(1) space"
 *  ⚠ Trap      : setting zeros while scanning creates NEW zeros that
 *    then wipe more rows → must FIRST remember, THEN change
 *  ✔ Technique : remember which rows / cols to clear.
 *        O(R + C) space → two boolean arrays
 *        O(1) space     → use the FIRST ROW and FIRST COLUMN of the
 *                         matrix itself as the marker arrays
 *
 *        markers inside the matrix:
 *
 *              col markers →  m[0][1] m[0][2] ...
 *                         ┌───┬───┬───┐
 *        row markers ↓    │ * │ c │ c │      * = m[0][0] is shared,
 *                         ├───┼───┼───┤          so keep a separate
 *                         │ r │   │   │          flag for column 0
 *                         ├───┼───┼───┤
 *                         │ r │   │   │
 *                         └───┴───┴───┘
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME        SPACE
 *   ───────────────────────────────  ──────────  ──────────
 *   1. copy of the matrix            O(R × C)    O(R × C)
 *   2. row[] and col[] flags         O(R × C)    O(R + C)
 *   3. first row/col as markers      O(R × C)    O(1)
 */


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Row and column flags ->  pass 1 mark, pass 2 clear
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {

    vector<vector<int>> m = {{1, 1, 1}, {1, 0, 1}, {1, 1, 1}};
    int R = m.size(), C = m[0].size();
    vector<bool> row(R, false), col(C, false);
    for (int r = 0; r < R; r++)
        for (int c = 0; c < C; c++)
            if (m[r][c] == 0) row[r] = col[c] = true;
    for (int r = 0; r < R; r++)
        for (int c = 0; c < C; c++)
            if (row[r] || col[c]) m[r][c] = 0;

    for (auto& rw : m) { for (int x : rw) cout << x << " "; cout << "| "; }
    cout << endl;                           // 1 0 1 | 0 0 0 | 1 0 1 |

    return 0;
}


/*
┌── Approach 3 ─────────────────────────────────────────────────────────────┐
│  O(1) space (BEST) ->  first row / col store the marks, col0 flag
│  ✔ Clear from the bottom-right so markers are used before changing
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

void setZeroes(vector<vector<int>>& m) {
    int R = m.size(), C = m[0].size();
    bool col0 = false;
    for (int r = 0; r < R; r++) {
        if (m[r][0] == 0) col0 = true;
        for (int c = 1; c < C; c++)
            if (m[r][c] == 0) m[r][0] = m[0][c] = 0;
    }
    for (int r = R - 1; r >= 0; r--) {
        for (int c = C - 1; c >= 1; c--)
            if (m[r][0] == 0 || m[0][c] == 0) m[r][c] = 0;
        if (col0) m[r][0] = 0;
    }
}

int main() {

    vector<vector<int>> m = {{0, 1, 2, 0}, {3, 4, 5, 2}, {1, 3, 1, 5}};
    setZeroes(m);
    for (auto& rw : m) { for (int x : rw) cout << x << " "; cout << "| "; }
    cout << endl;               // 0 0 0 0 | 0 4 5 0 | 0 3 1 0 |

    return 0;
}
