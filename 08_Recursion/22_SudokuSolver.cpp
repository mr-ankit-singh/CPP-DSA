/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                            22.  SUDOKU SOLVER                             ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Fill cell by cell + undo    Source : LeetCode 37
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Fill the empty cells ('.') of a 9 × 9 Sudoku so that every row,
 *    every column and every 3 × 3 box contains digits 1-9 exactly once.
 *
 *  How to identify  (WHY BACKTRACKING?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "fill a board so that all rules hold" (one solution)
 *  ✔ Reason  : find the next empty cell, try digits 1..9 that don't
 *    break a rule, recurse. If the recursion fails later, ERASE the
 *    digit and try the next one. Return true as soon as the board is
 *    full (stop searching).
 *
 *        box index of cell (r, c) = (r / 3) * 3 + c / 3
 *
 *            c: 0 1 2   3 4 5   6 7 8
 *        r 0  ┌───────┬───────┬───────┐
 *          1  │ box 0 │ box 1 │ box 2 │
 *          2  │       │       │       │
 *             ├───────┼───────┼───────┤
 *          3  │ box 3 │ box 4 │ box 5 │
 *          ...├───────┼───────┼───────┤
 *          6  │ box 6 │ box 7 │ box 8 │
 *             └───────┴───────┴───────┘
 *
 *  Search picture for one cell
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        cell (0,2) is empty. Row 0 has 5 3 7, column 2 has 8,
 *        box 0 has 5 3 6 9 8:
 *
 *        try 1 → OK so far → recurse ... later dead end → erase
 *        try 2 → OK → recurse ... dead end → erase
 *        try 3 ✘ (in row)   try 4 → OK → recurse ... ✔ solved
 *
 *        stack of decisions:   (0,2)=4 → (0,3)=6 → (0,5)=8 → ...
 *        a dead end pops back to the LAST cell that still has a digit
 *        to try
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME          SPACE
 *   ───────────────────────────────  ────────────  ──────
 *   1. backtracking, scan to check   O(9^E × 27)   O(E)
 *   2. backtracking + bitmasks for   O(9^E) worst  O(E)
 *      rows / cols / boxes (O(1))    (fast in practice)
 *        E = number of empty cells
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Backtracking with scan check ->  next empty cell, try 1-9, undo
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
using namespace std;

vector<string> b = {
    "53..7....", "6..195...", ".98....6.",
    "8...6...3", "4..8.3..1", "7...2...6",
    ".6....28.", "...419..5", "....8..79"};

bool ok(int r, int c, char d) {
    for (int i = 0; i < 9; i++) {
        if (b[r][i] == d || b[i][c] == d) return false;
        if (b[3 * (r / 3) + i / 3][3 * (c / 3) + i % 3] == d) return false;
    }
    return true;
}

bool solve() {
    for (int r = 0; r < 9; r++)
        for (int c = 0; c < 9; c++) {
            if (b[r][c] != '.') continue;
            for (char d = '1'; d <= '9'; d++) {
                if (!ok(r, c, d)) continue;
                b[r][c] = d;                // try
                if (solve()) return true;
                b[r][c] = '.';              // undo
            }
            return false;                   // no digit fits here
        }
    return true;                            // no empty cell left
}

int main() {

    solve();
    for (auto& row : b) cout << row << endl;
    // 534678912
    // 672195348
    // 198342567
    // 859761423
    // 426853791
    // 713924856
    // 961537284
    // 287419635
    // 345286179

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Bitmasks ->  rowMask[r], colMask[c], boxMask[b]; bit d = digit used
│  ✔ Checking and updating are single bit operations
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
using namespace std;

vector<string> b = {
    "53..7....", "6..195...", ".98....6.",
    "8...6...3", "4..8.3..1", "7...2...6",
    ".6....28.", "...419..5", "....8..79"};
int rowM[9], colM[9], boxM[9];
vector<pair<int, int>> cells;

bool solve(int k) {
    if (k == (int)cells.size()) return true;
    auto [r, c] = cells[k];
    int bx = (r / 3) * 3 + c / 3;
    for (int d = 1; d <= 9; d++) {
        int bit = 1 << d;
        if ((rowM[r] | colM[c] | boxM[bx]) & bit) continue;
        rowM[r] |= bit; colM[c] |= bit; boxM[bx] |= bit;
        b[r][c] = '0' + d;
        if (solve(k + 1)) return true;
        rowM[r] ^= bit; colM[c] ^= bit; boxM[bx] ^= bit;    // undo
    }
    b[r][c] = '.';
    return false;
}

int main() {

    for (int r = 0; r < 9; r++)
        for (int c = 0; c < 9; c++) {
            if (b[r][c] == '.') { cells.push_back({r, c}); continue; }
            int bit = 1 << (b[r][c] - '0');
            rowM[r] |= bit; colM[c] |= bit; boxM[(r / 3) * 3 + c / 3] |= bit;
        }
    solve(0);
    cout << b[0] << " ... " << b[8] << endl;    // 534678912 ... 345286179

    return 0;
}
