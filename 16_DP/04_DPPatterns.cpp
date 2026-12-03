/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                  DP PATTERNS  —  THE SHAPES OF DP TABLES                  ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Learn the 7 shapes; almost every DP question is one of them
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *   PATTERN          STATE              READS FROM                FILES
 *   ───────────────  ─────────────────  ────────────────────────  ───────
 *   1. 1D linear     dp[i]              dp[i-1], dp[i-2] ...      06-10
 *   2. 1D "any j<i"  dp[i]              every dp[j], j < i        13, 14
 *   3. grid          dp[r][c]           top, left (, diagonal)    15-17
 *   4. knapsack      dp[i][w]           row above (take / skip)   11,12,
 *                                                                 18-21
 *   5. two strings   dp[i][j]           left, top, diagonal       22-24
 *   6. intervals     dp[i][j]           all splits i ≤ k < j      25, 27
 *   7. state machine dp[i][state]       previous day's states     26
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  1D LINEAR  —  arrows from the last few cells                        ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        dp:  [ 0 ][ 1 ][ 2 ][ 3 ][ 4 ][ 5 ]
 *                         ▲    ▲    │
 *                         └────┴────┘   dp[5] uses dp[4] and dp[3]
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  1D "ANY PREVIOUS j"  —  arrows from ALL earlier cells (LIS)         ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        dp:  [ 0 ][ 1 ][ 2 ][ 3 ][ 4 ]
 *               ▲    ▲    ▲    ▲    │
 *               └────┴────┴────┴────┘   dp[4] checks every j < 4
 *        O(n²)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  GRID  —  from the TOP and from the LEFT                             ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *             c0   c1   c2   c3
 *        r0 [ 1 ][ 1 ][ 1 ][ 1 ]
 *        r1 [ 1 ][ 2 ][ 3 ][ 4 ]
 *        r2 [ 1 ][ 3 ][ 6 ][10 ]      unique paths:
 *                       ▲             dp[r][c] = dp[r-1][c] + dp[r][c-1]
 *                  ───► 6             6 = 3 (top) + 3 (left)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   4)  KNAPSACK  —  row i uses ONLY row i-1                                ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *                      capacity w →
 *                   0   1   2   3   4   5
 *        item 0   [ 0   .   .   .   .   . ]
 *        item 1   [ 0   .   .   x   .   . ]
 *                               │ skip ↓      ↙ take (w - weight)
 *        item 2   [ 0   .   .   ?   .   . ]   ? = max(skip, take)
 *
 *        0/1 knapsack : take reads row i-1   (each item once)
 *        unbounded    : take reads row i     (item reused)
 *        → can keep ONE row (loop w backwards for 0/1, forwards for
 *          unbounded)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   5)  TWO STRINGS  —  diagonal, top, left                                 ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *                    ""   a    c    e         s2 = "ace"
 *             ""  [  0    0    0    0 ]
 *             a   [  0    1    1    1 ]       match → diagonal + 1
 *             b   [  0    1    1    1 ]       no match → max(top,left)
 *             c   [  0    1    2    2 ]
 *             d   [  0    1    2    2 ]
 *             e   [  0    1    2    3 ]  ◄ LCS("abcde","ace") = 3
 *
 *            ↖ diag   ↑ top
 *            ← left   (cell)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   6)  INTERVALS  —  fill by LENGTH (short intervals first)                ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *             j=0   1    2    3
 *        i=0 [ 0 ][ . ][ . ][ ★ ]     ★ = dp[0][3] needs dp[0][k] and
 *        i=1      [ 0 ][ . ][ . ]         dp[k+1][3] for every split k
 *        i=2           [ 0 ][ . ]     fill diagonals: length 1, 2, 3...
 *        i=3                [ 0 ]
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   7)  STATE MACHINE  —  a few states per day, arrows between them         ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *              buy            sell
 *        REST ─────► HOLD ─────────► SOLD
 *         ▲  │         │ keep          │ cooldown
 *         │  └ rest    └──────┘        │
 *         └────────────────────────────┘
 *
 *        dp[i][state] = best profit on day i ending in that state
 */


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Pattern 3 (grid) ->  print the unique-paths table
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {

    int R = 3, C = 4;
    vector<vector<int>> dp(R, vector<int>(C, 1));
    for (int r = 1; r < R; r++)
        for (int c = 1; c < C; c++) dp[r][c] = dp[r - 1][c] + dp[r][c - 1];
    for (auto& row : dp) {
        for (int x : row) cout << x << "\t";
        cout << endl;
    }
    // 1 1 1 1
    // 1 2 3 4
    // 1 3 6 10

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Pattern 5 (two strings) ->  print the LCS table of "abcde" / "ace"
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

int main() {

    string a = "abcde", b = "ace";
    int n = a.size(), m = b.size();
    vector<vector<int>> dp(n + 1, vector<int>(m + 1, 0));
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= m; j++)
            dp[i][j] = (a[i - 1] == b[j - 1]) ? dp[i - 1][j - 1] + 1
                                              : max(dp[i - 1][j], dp[i][j - 1]);
    for (int i = 0; i <= n; i++) {
        for (int j = 0; j <= m; j++) cout << dp[i][j] << " ";
        cout << endl;
    }
    // 0 0 0 0
    // 0 1 1 1
    // 0 1 1 1
    // 0 1 2 2
    // 0 1 2 2
    // 0 1 2 3

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Pattern 4 (knapsack) ->  one-row 0/1 knapsack, loop w BACKWARDS
│  ✔ Backwards so that dp[w - wt] is still the OLD row (item used once)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {

    vector<int> wt = {1, 3, 4}, val = {15, 20, 30};
    int W = 4;
    vector<int> dp(W + 1, 0);
    for (int i = 0; i < (int)wt.size(); i++)
        for (int w = W; w >= wt[i]; w--)
            dp[w] = max(dp[w], dp[w - wt[i]] + val[i]);
    cout << dp[W] << endl;                  // 35 (items 0 and 1)

    return 0;
}
