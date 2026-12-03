/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                               21.  N-QUEENS                               ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Place row by row + check    Source : LeetCode 51, 52
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Place n queens on an n × n board so that no two attack each other
 *    (same row, column or diagonal). Return all boards (or count them).
 *
 *  Example  (n = 4 has 2 solutions)
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        solution 1        solution 2
 *        . Q . .           . . Q .
 *        . . . Q           Q . . .
 *        Q . . .           . . . Q
 *        . . Q .           . Q . .
 *
 *  How to identify  (WHY BACKTRACKING?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "place items on a board with constraints", "all ways"
 *  ✔ Reason  : exactly ONE queen per row → decide row 0, then row 1 ...
 *    For each row try every column; if it is safe, place the queen and
 *    go to the next row; when you come back, REMOVE it (backtrack).
 *  ✔ Safe check in O(1) with 3 boolean arrays:
 *        col[c]            column used?
 *        diag1[r + c]      "/" diagonal used?   (r + c is constant)
 *        diag2[r - c + n-1] "\" diagonal used?  (r - c is constant)
 *
 *        r + c on a 4×4 board        r - c + 3 on a 4×4 board
 *        0 1 2 3                     3 2 1 0
 *        1 2 3 4                     4 3 2 1
 *        2 3 4 5                     5 4 3 2
 *        3 4 5 6                     6 5 4 3
 *        (same number = same "/")    (same number = same "\")
 *
 *  Search for n = 4  (row by row, ✘ = attacked, backtrack)
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *   row 0: Q at col 0
 *     row 1: col 0 ✘ col 1 ✘ col 2 → Q
 *       row 2: all ✘                      → backtrack, remove row 1 Q
 *     row 1: col 3 → Q
 *       row 2: col 1 → Q
 *         row 3: all ✘                    → backtrack ... back to row 0
 *   row 0: Q at col 1
 *     row 1: col 3 → Q
 *       row 2: col 0 → Q
 *         row 3: col 2 → Q   ✔ solution 1 (. Q . . / . . . Q / ...)
 *
 *        Q . . .     Q . . .     . Q . .     . Q . .
 *        . . Q .  →  . . . Q  →  . . . Q  →  . . . Q
 *        ✘ ✘ ✘ ✘     . Q . .     Q . . .     Q . . .
 *                    ✘ ✘ ✘ ✘                 . . Q . ✔
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME      SPACE
 *   ───────────────────────────────  ────────  ──────
 *   1. check the board by scanning   O(n! × n) O(n²)
 *   2. col / diag arrays (O(1) safe) O(n!)     O(n)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Scan to check safety ->  look up and along both upper diagonals
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
using namespace std;

int n = 4, solutions = 0;
vector<string> board(n, string(n, '.'));

bool safe(int r, int c) {
    for (int i = 0; i < r; i++) if (board[i][c] == 'Q') return false;
    for (int i = r - 1, j = c - 1; i >= 0 && j >= 0; i--, j--)
        if (board[i][j] == 'Q') return false;
    for (int i = r - 1, j = c + 1; i >= 0 && j < n; i--, j++)
        if (board[i][j] == 'Q') return false;
    return true;
}

void solve(int r) {
    if (r == n) {
        solutions++;
        for (auto& row : board) cout << row << endl;
        cout << endl;
        return;
    }
    for (int c = 0; c < n; c++) {
        if (!safe(r, c)) continue;
        board[r][c] = 'Q';                  // place
        solve(r + 1);
        board[r][c] = '.';                  // remove (backtrack)
    }
}

int main() {

    solve(0);
    cout << "solutions = " << solutions << endl;
    // .Q..
    // ...Q
    // Q...
    // ..Q.
    //
    // ..Q.
    // Q...
    // ...Q
    // .Q..
    //
    // solutions = 2

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  O(1) safety with arrays (BEST) ->  col[], d1[r+c], d2[r-c+n-1]
│  ✔ Count solutions for n = 1..8
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int n, cnt;
vector<bool> col, d1, d2;

void solve(int r) {
    if (r == n) { cnt++; return; }
    for (int c = 0; c < n; c++) {
        if (col[c] || d1[r + c] || d2[r - c + n - 1]) continue;
        col[c] = d1[r + c] = d2[r - c + n - 1] = true;
        solve(r + 1);
        col[c] = d1[r + c] = d2[r - c + n - 1] = false;
    }
}

int main() {

    for (n = 1; n <= 8; n++) {
        cnt = 0;
        col.assign(n, false);
        d1.assign(2 * n, false);
        d2.assign(2 * n, false);
        solve(0);
        cout << cnt << " ";                 // 1 0 0 2 10 4 40 92
    }
    cout << endl;

    return 0;
}
