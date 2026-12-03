/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                             08.  HOUSE ROBBER                             ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : 1D take / skip              Source : LeetCode 198
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Houses in a row with money. You can't rob two ADJACENT houses
 *    (alarm). Maximum money?
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        money = [2, 7, 9, 3, 1]
 *
 *          ┌──┐  ┌──┐  ┌──┐  ┌──┐  ┌──┐
 *          │2 │  │7 │  │9 │  │3 │  │1 │
 *          └──┘  └──┘  └──┘  └──┘  └──┘
 *           ✔           ✔           ✔      2 + 9 + 1 = 12  ✔ best
 *                 ✔           ✔            7 + 3     = 10
 *
 *  How to identify  (WHY DP?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "maximum", "can't pick adjacent", take / skip choice
 *  ✔ Greedy fails: [2, 1, 1, 2] → picking the biggest-first gives 3,
 *    best is 2 + 2 = 4
 *  ✔ For house i: ROB it (then best up to i-2 + money[i]) or SKIP it
 *    (best up to i-1). Both options reuse earlier answers → DP.
 *
 *  STATE + RECURRENCE
 *  ────────────────────────────────────────────────────────────────────────────
 *        dp[i] = max money from houses 0..i
 *
 *                         ┌─ skip i:  dp[i-1]
 *        dp[i] = max  ────┤
 *                         └─ rob  i:  dp[i-2] + money[i]
 *
 *        base  : dp[-1] = 0, dp[0] = money[0]
 *        answer: dp[n-1]
 *
 *  Recursion tree for f(4)  (repeats marked ◄)
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *                           f(4)
 *               skip /              \ rob
 *                 f(3)               f(2) ◄
 *            skip/   \rob        skip/   \rob
 *            f(2)◄   f(1)◄       f(1)◄   f(0)
 *           /   \    /  \        ...
 *         f(1)  f(0) ...
 *
 *  Table filled step by step
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        i   money   skip (dp[i-1])   rob (dp[i-2]+money)   dp[i]
 *        ─   ─────   ──────────────   ───────────────────   ─────
 *        0     2          0                0 + 2 = 2           2
 *        1     7          2                0 + 7 = 7           7
 *        2     9          7                2 + 9 = 11         11
 *        3     3         11                7 + 3 = 10         11
 *        4     1         11               11 + 1 = 12         12 ✔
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
│  Recursion ->  f(i) = max(f(i-1), f(i-2) + a[i])
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

vector<int> a = {2, 7, 9, 3, 1};

int f(int i) {
    if (i < 0) return 0;
    return max(f(i - 1), f(i - 2) + a[i]);
}

int main() {

    cout << f(a.size() - 1) << endl;        // 12

    return 0;
}


/*
┌── Version 2 ──────────────────────────────────────────────────────────────┐
│  Memoization ->  memo[i]
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

vector<int> a = {2, 1, 1, 2};
vector<int> memo;

int f(int i) {
    if (i < 0) return 0;
    if (memo[i] != -1) return memo[i];
    return memo[i] = max(f(i - 1), f(i - 2) + a[i]);
}

int main() {

    memo.assign(a.size(), -1);
    cout << f(a.size() - 1) << endl;        // 4

    return 0;
}


/*
┌── Version 3 ──────────────────────────────────────────────────────────────┐
│  Tabulation ->  dp[0] = a[0], dp[1] = max(a[0], a[1])
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {

    vector<int> a = {2, 7, 9, 3, 1};
    int n = a.size();
    vector<int> dp(n);
    dp[0] = a[0];
    if (n > 1) dp[1] = max(a[0], a[1]);
    for (int i = 2; i < n; i++) dp[i] = max(dp[i - 1], dp[i - 2] + a[i]);
    for (int x : dp) cout << x << " ";      // 2 7 11 11 12
    cout << endl;

    return 0;
}


/*
┌── Version 4 ──────────────────────────────────────────────────────────────┐
│  Space optimized ->  prev1 = dp[i-1], prev2 = dp[i-2]
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int rob(const vector<int>& a) {
    int prev2 = 0, prev1 = 0;
    for (int x : a) {
        int cur = max(prev1, prev2 + x);
        prev2 = prev1;
        prev1 = cur;
    }
    return prev1;
}

int main() {

    cout << rob({2, 7, 9, 3, 1}) << " " << rob({2, 1, 1, 2}) << endl;  // 12 4

    return 0;
}
