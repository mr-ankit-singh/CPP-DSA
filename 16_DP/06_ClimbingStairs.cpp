/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                           06.  CLIMBING STAIRS                            ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : 1D DP (count ways)          Source : LeetCode 70
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ n stairs. Each move climbs 1 or 2 stairs. How many DISTINCT ways
 *    to reach the top?
 *
 *  Example   (n = 4 → 5 ways)
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *                              ┌───┐ 4 (top)
 *                         ┌────┘   │
 *                    ┌────┘ 3      │      1+1+1+1    1+1+2
 *               ┌────┘ 2           │      1+2+1      2+1+1
 *          ┌────┘ 1                │      2+2
 *        ──┘ 0 (ground)            │      → 5 ways
 *
 *  How to identify  (WHY DP?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "number of ways", a sequence of small choices (1 or 2)
 *  ✔ Key thought: the LAST move onto stair n came from stair n-1 (a
 *    1-step) or from stair n-2 (a 2-step). So
 *        ways(n) = ways(n-1) + ways(n-2)
 *    and ways(n-1), ways(n-2) share sub-answers → overlapping → DP.
 *
 *  STATE + RECURRENCE
 *  ────────────────────────────────────────────────────────────────────────────
 *        dp[i]  = number of ways to stand on stair i
 *        dp[i]  = dp[i-1] + dp[i-2]
 *        base   : dp[0] = 1 (stand on the ground: 1 way, do nothing)
 *                 dp[1] = 1
 *        answer : dp[n]
 *
 *  Recursion tree for ways(4)  (repeats marked ◄)
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *                          w(4)
 *                   /               \
 *                w(3)                w(2) ◄
 *              /      \             /    \
 *          w(2) ◄     w(1)       w(1)    w(0)
 *         /    \
 *      w(1)   w(0)
 *
 *  Table filled step by step
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        i     :   0    1    2    3    4
 *        dp[i] :   1    1    .    .    .
 *        dp[2] = dp[1] + dp[0] = 1 + 1 = 2
 *        dp[3] = dp[2] + dp[1] = 2 + 1 = 3
 *        dp[4] = dp[3] + dp[2] = 3 + 2 = 5  ✔
 *        dp[i] :   1    1    2    3    5         (it is fibonacci!)
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME        SPACE
 *   ───────────────────────────────  ──────────  ──────
 *   1. recursion                     O(2^n)      O(n)
 *   2. memoization                   O(n)        O(n)
 *   3. tabulation                    O(n)        O(n)
 *   4. two variables                 O(n)        O(1)
 */


/*
┌── Version 1 ──────────────────────────────────────────────────────────────┐
│  Recursion ->  ways(n) = ways(n-1) + ways(n-2)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
using namespace std;

int ways(int n) {
    if (n <= 1) return 1;
    return ways(n - 1) + ways(n - 2);
}

int main() {

    cout << ways(4) << " " << ways(10) << endl;     // 5 89

    return 0;
}


/*
┌── Version 2 ──────────────────────────────────────────────────────────────┐
│  Memoization ->  memo[n] filled once
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

vector<long long> memo;

long long ways(int n) {
    if (n <= 1) return 1;
    if (memo[n] != -1) return memo[n];
    return memo[n] = ways(n - 1) + ways(n - 2);
}

int main() {

    int n = 45;
    memo.assign(n + 1, -1);
    cout << ways(n) << endl;                // 1836311903

    return 0;
}


/*
┌── Version 3 ──────────────────────────────────────────────────────────────┐
│  Tabulation ->  dp[0] = dp[1] = 1, then dp[i] = dp[i-1] + dp[i-2]
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {

    int n = 4;
    vector<long long> dp(n + 1);
    dp[0] = dp[1] = 1;
    for (int i = 2; i <= n; i++) dp[i] = dp[i - 1] + dp[i - 2];
    for (auto x : dp) cout << x << " ";     // 1 1 2 3 5
    cout << endl;

    return 0;
}


/*
┌── Version 4 ──────────────────────────────────────────────────────────────┐
│  Space optimized ->  two variables
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
using namespace std;

long long climbStairs(int n) {
    long long prev2 = 1, prev1 = 1;         // dp[0], dp[1]
    for (int i = 2; i <= n; i++) {
        long long cur = prev1 + prev2;
        prev2 = prev1;
        prev1 = cur;
    }
    return prev1;
}

int main() {

    cout << climbStairs(4) << " " << climbStairs(45) << endl;  // 5 1836311903

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Follow-up: steps of 1, 2 OR 3 ->  dp[i] = dp[i-1] + dp[i-2] + dp[i-3]
│  ✔ General: dp[i] = sum of dp[i - s] for every allowed step s
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {

    int n = 4;
    vector<int> steps = {1, 2, 3};
    vector<long long> dp(n + 1, 0);
    dp[0] = 1;
    for (int i = 1; i <= n; i++)
        for (int s : steps)
            if (i - s >= 0) dp[i] += dp[i - s];
    cout << dp[n] << endl;                  // 7

    return 0;
}
