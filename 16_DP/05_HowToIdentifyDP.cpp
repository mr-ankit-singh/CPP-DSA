/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                       HOW TO IDENTIFY A DP QUESTION                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  The 3 big signals
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ SIGNAL 1 — the question asks for an OPTIMUM or a COUNT:
 *        "minimum / maximum ...", "longest / shortest ...",
 *        "number of ways ...", "is it possible ..."
 *  ✔ SIGNAL 2 — you make a SEQUENCE OF CHOICES (take / skip, go right /
 *    down, match / skip a character, cut here / not)
 *  ✔ SIGNAL 3 — a brute-force recursion would solve the SAME smaller
 *    problem many times (draw 2-3 levels of the tree and look for
 *    repeats)
 *        → all three → DP
 *
 *  ✔ Extra hint: n up to ~1000-5000 with O(n²) allowed, or n × W up to
 *    ~10^7 → classic DP table sizes
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  KEYWORD → PATTERN TABLE                                             ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   KEYWORD IN THE QUESTION            PATTERN / STATE           FILE
 *   ─────────────────────────────────  ────────────────────────  ──────
 *   ways to climb / reach step n       1D: dp[i]                 06
 *   min cost of jumps                  1D: dp[i]                 07
 *   can't pick adjacent                1D take / skip            08, 09
 *   ways to decode a string            1D: 1 or 2 chars          10
 *   min coins / count coin ways        knapsack (unbounded)      11, 12
 *   longest increasing subsequence     1D any j < i              13
 *   split string into dictionary words 1D any j < i              14
 *   paths in a grid / min path sum     grid dp[r][c]             15, 16
 *   largest square of 1s               grid, min of 3            17
 *   pick items under a weight limit    0/1 knapsack dp[i][w]     18
 *   split into two equal sums          subset sum                19
 *   assign + / - to reach target       subset count              20
 *   cut rod / reuse items              unbounded knapsack        21
 *   common subsequence of 2 strings    dp[i][j]                  22, 23
 *   min edits to change a word         dp[i][j]                  24
 *   palindromic substring              dp[i][j] / expand         25
 *   buy / sell with rules (cooldown)   state machine             26
 *   best order to combine / multiply   interval dp[i][j]         27
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  DP vs GREEDY vs BACKTRACKING  (how to choose)                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *                    asks for ALL solutions (a list)?
 *                  ┌────── YES ──────┴────── NO ──────┐
 *                  ▼                                  ▼
 *            BACKTRACKING                 optimum / count / yes-no?
 *                                                     │
 *                                    is there an obvious "always take
 *                                    the best now" rule that is proven?
 *                                  ┌────── YES ───────┴────── NO ─────┐
 *                                  ▼                                  ▼
 *                               GREEDY                  do subproblems repeat?
 *                                                   ┌─ YES ─┴─ NO ─┐
 *                                                   ▼              ▼
 *                                                  DP         recursion /
 *                                                             divide & conquer
 *
 *  ✔ Not sure if greedy works? Try a small counter-example (like coins
 *    [1, 3, 4] for amount 6). If greedy fails → DP.
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  COMMON MISTAKES                                                     ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ⚠ Memo value -1 means "not computed" — but -1 may be a REAL answer.
 *    Use a separate visited array or a value that can't occur.
 *  ⚠ Wrong loop order in tabulation (reading a cell not filled yet)
 *  ⚠ 0/1 knapsack with one row: loop capacity BACKWARDS (forwards =
 *    unbounded by mistake)
 *  ⚠ Counting ways: combinations vs permutations depends on which loop
 *    is OUTSIDE (coins outside = combinations)
 *  ⚠ Overflow in counts → long long or modulo 1e9+7
 *  ⚠ Off-by-one with the extra "" row / column in string DP
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   4)  TEMPLATES  (below)                                                  ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 */


/*
┌── Template ───────────────────────────────────────────────────────────────┐
│  1D DP ->  dp[i] from dp[i-1], dp[i-2]
│  ✔ Example: tribonacci T(n) = T(n-1) + T(n-2) + T(n-3)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {

    int n = 10;
    vector<long long> dp(n + 1, 0);
    dp[1] = dp[2] = 1;
    for (int i = 3; i <= n; i++) dp[i] = dp[i - 1] + dp[i - 2] + dp[i - 3];
    cout << dp[n] << endl;                  // 149

    return 0;
}


/*
┌── Template ───────────────────────────────────────────────────────────────┐
│  GRID DP ->  dp[r][c] from top and left
│  ✔ Example: max gold collected moving only right / down
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {

    vector<vector<int>> g = {{1, 3, 1}, {1, 5, 1}, {4, 2, 1}};
    int R = 3, C = 3;
    vector<vector<int>> dp(R, vector<int>(C, 0));
    for (int r = 0; r < R; r++)
        for (int c = 0; c < C; c++) {
            int best = 0;
            if (r > 0) best = max(best, dp[r - 1][c]);
            if (c > 0) best = max(best, dp[r][c - 1]);
            dp[r][c] = g[r][c] + best;
        }
    cout << dp[R - 1][C - 1] << endl;       // 12  (1+3+5+2+1)

    return 0;
}


/*
┌── Template ───────────────────────────────────────────────────────────────┐
│  KNAPSACK ->  dp[w] over items, inner loop on capacity
│  ✔ Example: can we make sum 9 from [3, 34, 4, 12, 5, 2]?
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {

    vector<int> a = {3, 34, 4, 12, 5, 2};
    int S = 9;
    vector<bool> dp(S + 1, false);
    dp[0] = true;
    for (int x : a)
        for (int s = S; s >= x; s--)            // backwards: use once
            dp[s] = dp[s] || dp[s - x];
    cout << boolalpha << dp[S] << endl;     // true (4 + 5)

    return 0;
}


/*
┌── Template ───────────────────────────────────────────────────────────────┐
│  TWO STRINGS ->  dp[i][j] with an extra empty row / column
│  ✔ Example: number of distinct ways s contains t as a subsequence
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
using namespace std;

int main() {

    string s = "rabbbit", t = "rabbit";
    int n = s.size(), m = t.size();
    vector<vector<long long>> dp(n + 1, vector<long long>(m + 1, 0));
    for (int i = 0; i <= n; i++) dp[i][0] = 1;  // empty t: 1 way
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= m; j++) {
            dp[i][j] = dp[i - 1][j];            // skip s[i-1]
            if (s[i - 1] == t[j - 1]) dp[i][j] += dp[i - 1][j - 1];
        }
    cout << dp[n][m] << endl;               // 3

    return 0;
}
