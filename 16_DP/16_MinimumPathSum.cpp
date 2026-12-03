/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                           16.  MINIMUM PATH SUM                           ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Grid DP (min)               Source : LeetCode 64
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Grid of non-negative numbers. Move only RIGHT or DOWN from the
 *    top-left to the bottom-right. Minimize the sum of numbers on the
 *    path.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        1  3  1             [1]→[3]→[1]
 *        1  5  1     ──►      1   5  [1]        1+3+1+1+1 = 7
 *        4  2  1              4   2  [1]
 *
 *  How to identify  (WHY DP?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "minimum sum path", right / down moves
 *  ✔ The best path INTO a cell comes from the cheaper of its top and
 *    left neighbours → same shape as file 15, with min instead of +.
 *  ✔ Greedy (always step to the smaller neighbour) can fail, because a
 *    cheap step can lead into an expensive region
 *
 *  STATE + RECURRENCE
 *  ────────────────────────────────────────────────────────────────────────────
 *        dp[r][c] = minimum path sum from (0,0) to (r,c)
 *        dp[r][c] = grid[r][c] + min(dp[r-1][c], dp[r][c-1])
 *        base  : dp[0][0] = grid[0][0]
 *                first row: only from the left
 *                first col: only from above
 *
 *  Table filled step by step
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        grid           dp
 *        1  3  1        1   4   5          dp[0][1] = 1 + 3       = 4
 *        1  5  1        2   7   6          dp[1][1] = 5 + min(4,2)= 7
 *        4  2  1        6   8   7  ✔       dp[1][2] = 1 + min(5,7)= 6
 *                                          dp[2][1] = 2 + min(7,6)= 8
 *                                          dp[2][2] = 1 + min(6,8)= 7
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME        SPACE
 *   ───────────────────────────────  ──────────  ──────
 *   1. recursion                     O(2^(m+n))  O(m+n)
 *   2. memoization                   O(m × n)    O(m × n)
 *   3. tabulation                    O(m × n)    O(m × n)
 *   4. one row                       O(m × n)    O(n)
 */


/*
┌── Version 1 ──────────────────────────────────────────────────────────────┐
│  Recursion ->  f(r,c) = grid + min(f(r-1,c), f(r,c-1))
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <climits>
#include <algorithm>
using namespace std;

vector<vector<int>> g = {{1, 3, 1}, {1, 5, 1}, {4, 2, 1}};

int f(int r, int c) {
    if (r < 0 || c < 0) return INT_MAX;     // outside: impossible
    if (r == 0 && c == 0) return g[0][0];
    return g[r][c] + min(f(r - 1, c), f(r, c - 1));
}

int main() {

    cout << f(2, 2) << endl;                // 7

    return 0;
}


/*
┌── Version 2 ──────────────────────────────────────────────────────────────┐
│  Memoization ->  memo[r][c]
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <climits>
#include <algorithm>
using namespace std;

vector<vector<int>> g = {{1, 2, 3}, {4, 5, 6}};
vector<vector<int>> memo;

int f(int r, int c) {
    if (r < 0 || c < 0) return INT_MAX;
    if (r == 0 && c == 0) return g[0][0];
    if (memo[r][c] != -1) return memo[r][c];
    return memo[r][c] = g[r][c] + min(f(r - 1, c), f(r, c - 1));
}

int main() {

    memo.assign(2, vector<int>(3, -1));
    cout << f(1, 2) << endl;                // 12  (1+2+3+6)

    return 0;
}


/*
┌── Version 3 ──────────────────────────────────────────────────────────────┐
│  Tabulation ->  fill row by row, print the dp table
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {

    vector<vector<int>> g = {{1, 3, 1}, {1, 5, 1}, {4, 2, 1}};
    int R = g.size(), C = g[0].size();
    vector<vector<int>> dp(R, vector<int>(C));
    for (int r = 0; r < R; r++)
        for (int c = 0; c < C; c++) {
            if (r == 0 && c == 0) dp[r][c] = g[r][c];
            else if (r == 0) dp[r][c] = g[r][c] + dp[r][c - 1];
            else if (c == 0) dp[r][c] = g[r][c] + dp[r - 1][c];
            else dp[r][c] = g[r][c] + min(dp[r - 1][c], dp[r][c - 1]);
        }
    for (auto& row : dp) {
        for (int x : row) cout << x << " ";
        cout << endl;
    }
    // 1 4 5
    // 2 7 6
    // 6 8 7

    return 0;
}


/*
┌── Version 4 ──────────────────────────────────────────────────────────────┐
│  One row ->  dp[c] = g + min(dp[c] (top), dp[c-1] (left))
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <climits>
#include <algorithm>
using namespace std;

int minPathSum(const vector<vector<int>>& g) {
    int C = g[0].size();
    vector<int> dp(C, INT_MAX);
    dp[0] = 0;
    for (auto& row : g)
        for (int c = 0; c < C; c++) {
            int left = (c > 0) ? dp[c - 1] : INT_MAX;
            dp[c] = row[c] + min(dp[c], left);
        }
    return dp[C - 1];
}

int main() {

    cout << minPathSum({{1, 3, 1}, {1, 5, 1}, {4, 2, 1}}) << endl;  // 7
    cout << minPathSum({{1, 2, 3}, {4, 5, 6}}) << endl;             // 12

    return 0;
}
