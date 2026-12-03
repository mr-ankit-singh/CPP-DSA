/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║              MEMOIZATION vs TABULATION vs SPACE OPTIMIZATION              ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  The 4 versions of every DP solution
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        1) RECURSION      ─► correct, but repeats work (exponential)
 *                │ add a cache
 *                ▼
 *        2) MEMOIZATION    ─► TOP-DOWN: start from the big problem,
 *                │            recurse, save answers in memo[]
 *                │ turn it around
 *                ▼
 *        3) TABULATION     ─► BOTTOM-UP: start from the base cases,
 *                │            fill dp[] from small to big with a loop
 *                │ notice you only read the last few cells
 *                ▼
 *        4) SPACE OPTIMIZED─► keep only those few cells (variables or
 *                             one row)
 *
 *  Running example: MIN COST CLIMBING STAIRS
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ cost[i] = cost to step on stair i. From a stair you climb 1 or 2.
 *    Start at stair 0 or 1. Reach the TOP (index n). Min total cost?
 *
 *        cost = [10, 15, 20]          answer 15 (start at 1, jump 2)
 *
 *        stair:    0      1      2     TOP
 *        cost :   10     15     20
 *                        └──── jump 2 ────┘
 *
 *  ✔ f(i) = min cost to reach stair i
 *        f(0) = f(1) = 0                          (start for free)
 *        f(i) = min( f(i-1) + cost[i-1],          (came from i-1)
 *                    f(i-2) + cost[i-2] )         (came from i-2)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  TOP-DOWN (memo)  —  picture                                         ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        f(3) ─┬─ f(2) ─┬─ f(1) = 0 (base)
 *              │        └─ f(0) = 0 (base)      f(2) = min(0+15, 0+10)=10
 *              └─ f(1) = 0  ◄ already known
 *        f(3) = min(f(2)+20, f(1)+15) = min(30, 15) = 15 ✔
 *
 *  ✔ Natural to write (it IS the recurrence)
 *  ✔ Only computes the states that are really needed
 *  ✘ Recursion depth = number of states (stack overflow for 10^6)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  BOTTOM-UP (table)  —  picture                                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        i        :   0    1    2    3
 *        dp[i]    :   0    0    .    .        start: base cases
 *        dp[2]    = min(dp[1]+15, dp[0]+10) = 10
 *        dp[i]    :   0    0   10    .
 *        dp[3]    = min(dp[2]+20, dp[1]+15) = 15
 *        dp[i]    :   0    0   10   15   ◄ answer dp[n]
 *
 *  ✔ No recursion → no stack overflow, usually faster
 *  ✔ Easy to see which cells are read → leads to space optimization
 *  ✘ You must figure out the right ORDER to fill the table
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  SPACE OPTIMIZED  —  picture                                         ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        dp[i] only reads dp[i-1] and dp[i-2] → keep 2 variables
 *
 *        prev2 = dp[i-2]   prev1 = dp[i-1]   cur = dp[i]
 *           0                 0               10      (i = 2)
 *           0                10               15      (i = 3)   ✔
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   4)  WHICH ONE IN AN INTERVIEW?                                          ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   SITUATION                               WRITE
 *   ──────────────────────────────────────  ───────────────────────────
 *   first time seeing the problem           recursion → memo (easiest
 *                                           to get right)
 *   large n, deep recursion                 tabulation
 *   follow-up "can you use less memory?"    space optimization
 *   2D table where each row uses only the   keep 1 or 2 rows
 *   previous row
 *
 *  ✔ The STATE and the RECURRENCE are the same in all 4 versions.
 *    Only the way of filling changes.
 */


/*
┌── Version 1 ──────────────────────────────────────────────────────────────┐
│  Plain recursion ->  f(i) = min(f(i-1)+cost[i-1], f(i-2)+cost[i-2])
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

vector<int> cost = {10, 15, 20};

int f(int i) {
    if (i <= 1) return 0;
    return min(f(i - 1) + cost[i - 1], f(i - 2) + cost[i - 2]);
}

int main() {

    cout << f(cost.size()) << endl;         // 15

    return 0;
}


/*
┌── Version 2 ──────────────────────────────────────────────────────────────┐
│  Memoization (top-down) ->  same function + memo[] lookup
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

vector<int> cost = {1, 100, 1, 1, 1, 100, 1, 1, 100, 1};
vector<int> memo;

int f(int i) {
    if (i <= 1) return 0;
    if (memo[i] != -1) return memo[i];
    return memo[i] = min(f(i - 1) + cost[i - 1], f(i - 2) + cost[i - 2]);
}

int main() {

    memo.assign(cost.size() + 1, -1);
    cout << f(cost.size()) << endl;         // 6

    return 0;
}


/*
┌── Version 3 ──────────────────────────────────────────────────────────────┐
│  Tabulation (bottom-up) ->  dp[0], dp[1] = 0, then fill to dp[n]
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {

    vector<int> cost = {1, 100, 1, 1, 1, 100, 1, 1, 100, 1};
    int n = cost.size();
    vector<int> dp(n + 1, 0);
    for (int i = 2; i <= n; i++)
        dp[i] = min(dp[i - 1] + cost[i - 1], dp[i - 2] + cost[i - 2]);

    for (int x : dp) cout << x << " ";      // 0 0 1 2 2 3 3 4 4 5 6
    cout << endl;
    cout << dp[n] << endl;                  // 6

    return 0;
}


/*
┌── Version 4 ──────────────────────────────────────────────────────────────┐
│  Space optimized ->  only prev1, prev2
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {

    vector<int> cost = {1, 100, 1, 1, 1, 100, 1, 1, 100, 1};
    int n = cost.size(), prev2 = 0, prev1 = 0;
    for (int i = 2; i <= n; i++) {
        int cur = min(prev1 + cost[i - 1], prev2 + cost[i - 2]);
        prev2 = prev1;
        prev1 = cur;
    }
    cout << prev1 << endl;                  // 6

    return 0;
}
