/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                            17.  MAXIMAL SQUARE                            ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Grid DP, min of 3 + 1       Source : LeetCode 221
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Binary matrix of '0' / '1'. Find the AREA of the largest square
 *    that contains only 1s.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        1 0 1 0 0
 *        1 0 [1 1] 1          the 2 × 2 square of 1s
 *        1 1 [1 1] 1          → area 4
 *        1 0 0 1 0
 *
 *  How to identify  (WHY DP?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "largest square / rectangle of 1s" in a grid
 *  ✔ Brute force checks every top-left corner and every size → O(n^4)
 *  ✔ Key idea: let (r, c) be the BOTTOM-RIGHT corner of a square. A
 *    square of side k fits there only if squares of side k-1 fit at
 *    the cell above, the cell to the left AND the diagonal cell.
 *
 *        dp[r-1][c-1]  dp[r-1][c]
 *                  ↘     ↓
 *        dp[r][c-1] →  dp[r][c] = 1 + min(top, left, diagonal)
 *
 *        why MIN? the smallest neighbour limits how far the square can
 *        grow — a missing 1 in any direction breaks it
 *
 *  STATE + RECURRENCE
 *  ────────────────────────────────────────────────────────────────────────────
 *        dp[r][c] = side of the biggest all-1 square whose BOTTOM-RIGHT
 *                   corner is (r, c)
 *        dp[r][c] = 0                                     if cell is 0
 *                 = 1 + min(dp[r-1][c], dp[r][c-1], dp[r-1][c-1])
 *        answer   = (max dp)²
 *
 *  Table filled step by step
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        matrix              dp
 *        1 0 1 0 0           1 0 1 0 0
 *        1 0 1 1 1           1 0 1 1 1
 *        1 1 1 1 1           1 1 1 2 2      dp[2][3] = 1 + min(1,1,1) = 2
 *        1 0 0 1 0           1 0 0 1 0
 *
 *        max side = 2 → area 4 ✔
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME          SPACE
 *   ───────────────────────────────  ────────────  ──────────
 *   1. every corner, grow the square O((mn)²)      O(1)
 *   2. memoization (bottom-right)    O(m × n)      O(m × n)
 *   3. tabulation                    O(m × n)      O(m × n)
 *   4. one row + "diagonal" variable O(m × n)      O(n)
 */


/*
┌── Version 1 ──────────────────────────────────────────────────────────────┐
│  Brute force ->  from each top-left 1, grow the square while all 1s
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

int main() {

    vector<string> m = {"10100", "10111", "11111", "10010"};
    int R = m.size(), C = m[0].size(), best = 0;
    for (int r = 0; r < R; r++)
        for (int c = 0; c < C; c++) {
            int k = 0;
            bool ok = true;
            while (ok && r + k < R && c + k < C) {
                for (int i = 0; i <= k && ok; i++)      // new row + col
                    if (m[r + k][c + i] != '1' || m[r + i][c + k] != '1')
                        ok = false;
                if (ok) k++;
            }
            best = max(best, k);
        }
    cout << best * best << endl;            // 4

    return 0;
}


/*
┌── Version 2 ──────────────────────────────────────────────────────────────┐
│  Memoization ->  f(r, c) = side of the square ending at (r, c)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

vector<string> m = {"10100", "10111", "11111", "10010"};
vector<vector<int>> memo;

int f(int r, int c) {
    if (r < 0 || c < 0 || m[r][c] == '0') return 0;
    if (memo[r][c] != -1) return memo[r][c];
    return memo[r][c] = 1 + min({f(r - 1, c), f(r, c - 1), f(r - 1, c - 1)});
}

int main() {

    int R = m.size(), C = m[0].size(), best = 0;
    memo.assign(R, vector<int>(C, -1));
    for (int r = 0; r < R; r++)
        for (int c = 0; c < C; c++) best = max(best, f(r, c));
    cout << best * best << endl;            // 4

    return 0;
}


/*
┌── Version 3 ──────────────────────────────────────────────────────────────┐
│  Tabulation ->  dp with an extra row / column of zeros (no edge checks)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

int maximalSquare(const vector<string>& m) {
    int R = m.size(), C = m[0].size(), best = 0;
    vector<vector<int>> dp(R + 1, vector<int>(C + 1, 0));
    for (int r = 1; r <= R; r++)
        for (int c = 1; c <= C; c++)
            if (m[r - 1][c - 1] == '1') {
                dp[r][c] = 1 + min({dp[r - 1][c], dp[r][c - 1],
                                    dp[r - 1][c - 1]});
                best = max(best, dp[r][c]);
            }
    return best * best;
}

int main() {

    cout << maximalSquare({"10100", "10111", "11111", "10010"}) << endl;  // 4
    cout << maximalSquare({"0110", "1111", "1111", "0111"}) << endl;      // 9
    cout << maximalSquare({"0"}) << endl;                                 // 0

    return 0;
}


/*
┌── Version 4 ──────────────────────────────────────────────────────────────┐
│  One row ->  keep the old dp[c-1] of the previous row as "diag"
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

int main() {

    vector<string> m = {"0110", "1111", "1111", "0111"};
    int C = m[0].size(), best = 0;
    vector<int> dp(C + 1, 0);
    for (auto& row : m) {
        int diag = 0;                       // dp[r-1][c-1]
        for (int c = 1; c <= C; c++) {
            int top = dp[c];                // dp[r-1][c] before overwrite
            if (row[c - 1] == '1') {
                dp[c] = 1 + min({top, dp[c - 1], diag});
                best = max(best, dp[c]);
            } else dp[c] = 0;
            diag = top;
        }
    }
    cout << best * best << endl;            // 9

    return 0;
}
