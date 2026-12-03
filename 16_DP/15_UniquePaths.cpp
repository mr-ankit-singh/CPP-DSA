/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                   15.  UNIQUE PATHS  (+ with obstacles)                   ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Grid DP                     Source : LeetCode 62, 63
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ A robot at the top-left of an m × n grid can move only RIGHT or
 *    DOWN. How many different paths reach the bottom-right?
 *  ✔ LC 63: some cells are blocked (1) → paths can't use them
 *
 *  Example   (m = 3, n = 3 → 6 paths)
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        S → → ↓      S → ↓ .      S ↓ . .     ... 6 in total
 *        . . . ↓      . . ↓ .      . → → ↓
 *        . . . E      . . → E      . . . E
 *
 *  How to identify  (WHY DP?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "number of paths" in a grid, moves only right / down
 *  ✔ The robot enters cell (r, c) either from ABOVE (r-1, c) or from
 *    the LEFT (r, c-1). So
 *        paths(r, c) = paths(r-1, c) + paths(r, c-1)
 *    The same cells are reached by many routes → DP.
 *
 *  STATE + RECURRENCE
 *  ────────────────────────────────────────────────────────────────────────────
 *        dp[r][c] = number of paths from (0,0) to (r,c)
 *
 *                      dp[r-1][c]
 *                          ↓
 *        dp[r][c-1]  →  dp[r][c]  = top + left
 *
 *        base  : first row and first column are all 1 (only one way:
 *                straight right / straight down)
 *        blocked cell → 0
 *
 *  Table filled row by row  (3 × 4)
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *             c0   c1   c2   c3
 *        r0 [  1    1    1    1 ]
 *        r1 [  1    2    3    4 ]       e.g. 3 = 1 (top) + 2 (left)
 *        r2 [  1    3    6   10 ]  ✔ answer 10
 *
 *  With an obstacle at (1,1):
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *             c0   c1   c2
 *        r0 [  1    1    1 ]
 *        r1 [  1    0    1 ]          0 = blocked
 *        r2 [  1    1    2 ]  ✔ answer 2
 *
 *  ✔ Math shortcut (no obstacles): choose which (m-1) of the (m+n-2)
 *    moves are DOWN → C(m+n-2, m-1)
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME        SPACE
 *   ───────────────────────────────  ──────────  ──────
 *   1. recursion                     O(2^(m+n))  O(m+n)
 *   2. memoization                   O(m × n)    O(m × n)
 *   3. tabulation                    O(m × n)    O(m × n)
 *   4. one row                       O(m × n)    O(n)
 *   5. combinatorics                 O(min(m,n)) O(1)
 */


/*
┌── Version 1 ──────────────────────────────────────────────────────────────┐
│  Recursion ->  f(r, c) = f(r-1, c) + f(r, c-1)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
using namespace std;

int f(int r, int c) {
    if (r == 0 || c == 0) return 1;         // first row / column
    return f(r - 1, c) + f(r, c - 1);
}

int main() {

    cout << f(2, 2) << " " << f(2, 3) << endl;      // 6 10

    return 0;
}


/*
┌── Version 2 ──────────────────────────────────────────────────────────────┐
│  Memoization ->  memo[r][c]
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

vector<vector<long long>> memo;

long long f(int r, int c) {
    if (r == 0 || c == 0) return 1;
    if (memo[r][c] != -1) return memo[r][c];
    return memo[r][c] = f(r - 1, c) + f(r, c - 1);
}

int main() {

    int m = 23, n = 12;
    memo.assign(m, vector<long long>(n, -1));
    cout << f(m - 1, n - 1) << endl;        // 193536720

    return 0;
}


/*
┌── Version 3 ──────────────────────────────────────────────────────────────┐
│  Tabulation (+ obstacles, LC 63) ->  blocked cell = 0
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int uniquePathsWithObstacles(const vector<vector<int>>& g) {
    int R = g.size(), C = g[0].size();
    vector<vector<long long>> dp(R, vector<long long>(C, 0));
    for (int r = 0; r < R; r++)
        for (int c = 0; c < C; c++) {
            if (g[r][c] == 1) { dp[r][c] = 0; continue; }
            if (r == 0 && c == 0) { dp[r][c] = 1; continue; }
            long long top = (r > 0) ? dp[r - 1][c] : 0;
            long long left = (c > 0) ? dp[r][c - 1] : 0;
            dp[r][c] = top + left;
        }
    return dp[R - 1][C - 1];
}

int main() {

    cout << uniquePathsWithObstacles({{0, 0, 0}, {0, 0, 0}, {0, 0, 0}})
         << endl;                           // 6
    cout << uniquePathsWithObstacles({{0, 0, 0}, {0, 1, 0}, {0, 0, 0}})
         << endl;                           // 2

    return 0;
}


/*
┌── Version 4 ──────────────────────────────────────────────────────────────┐
│  One row ->  dp[c] += dp[c-1]  (dp[c] already holds "top")
│
│        row 0: [1 1 1 1]
│        row 1: [1 2 3 4]    each dp[c] = old dp[c] (top) + dp[c-1] (left)
│        row 2: [1 3 6 10]
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {

    int m = 3, n = 4;
    vector<long long> dp(n, 1);
    for (int r = 1; r < m; r++)
        for (int c = 1; c < n; c++) dp[c] += dp[c - 1];
    cout << dp[n - 1] << endl;              // 10

    return 0;
}


/*
┌── Approach 5 ─────────────────────────────────────────────────────────────┐
│  Combinatorics ->  C(m+n-2, m-1) computed step by step
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
using namespace std;

int main() {

    int m = 3, n = 7;
    long long res = 1;
    int N = m + n - 2, k = m - 1;
    for (int i = 1; i <= k; i++) res = res * (N - k + i) / i;
    cout << res << endl;                    // 28

    return 0;
}
