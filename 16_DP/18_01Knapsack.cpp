/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                             18.  0/1 KNAPSACK                             ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Knapsack (take / skip + capacity)  Source : GFG / classic
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ n items, item i has weight wt[i] and value val[i]. A bag holds at
 *    most W weight. Each item can be taken ONCE or not at all (0/1).
 *    Maximize the total value.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        item   :   0    1    2
 *        weight :   1    3    4
 *        value  :  15   20   30         W = 4
 *
 *        take 0 + 1 : weight 4, value 35  ✔ best
 *        take 2     : weight 4, value 30
 *        take 0 + 2 : weight 5 > 4 ✘
 *
 *  How to identify  (WHY DP?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "choose items with a weight / cost limit", maximize
 *  ✔ Greedy by value / weight ratio FAILS for 0/1 (works only when you
 *    can take fractions)
 *  ✔ For item i, with remaining capacity w, there are 2 choices:
 *        SKIP it  → best of items 0..i-1 with capacity w
 *        TAKE it  → val[i] + best of items 0..i-1 with capacity w-wt[i]
 *    The pair (i, w) repeats across many branches → 2D DP.
 *
 *  STATE + RECURRENCE
 *  ────────────────────────────────────────────────────────────────────────────
 *        dp[i][w] = best value using items 0..i-1 with capacity w
 *
 *                       ┌─ skip: dp[i-1][w]
 *        dp[i][w] = max ┤
 *                       └─ take: val[i-1] + dp[i-1][w - wt[i-1]]
 *                                (only if wt[i-1] <= w)
 *
 *        base  : dp[0][w] = 0 (no items), dp[i][0] = 0 (no space)
 *        answer: dp[n][W]
 *
 *  Recursion tree  f(item, capacity)
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *                            f(2, 4)
 *                  skip /             \ take (wt 4)
 *                  f(1, 4)              30 + f(1, 0)
 *          skip /        \ take (wt 3)
 *         f(0, 4)        20 + f(0, 1)
 *       skip/  \take       skip/  \take
 *      0      15+f(-,3)    0     15 + 0
 *              = 15                = 15 → 35 ✔
 *
 *  Table filled row by row  (rows = items allowed, cols = capacity)
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *                       w →   0    1    2    3    4
 *        no items          [  0    0    0    0    0 ]
 *        + item0 (1, 15)   [  0   15   15   15   15 ]
 *        + item1 (3, 20)   [  0   15   15   20   35 ]
 *        + item2 (4, 30)   [  0   15   15   20   35 ] ✔
 *
 *        how dp[2][4] = 35 was made:
 *            skip item1 : dp[1][4]          = 15
 *            take item1 : 20 + dp[1][4-3=1] = 20 + 15 = 35  ◄ max
 *
 *                         dp[1][1]=15 ─────┐   dp[1][4]=15
 *                                      ↘   │      ↓
 *                                       dp[2][4] = max(15, 20+15)
 *
 *  Approaches  (n items, capacity W)
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME        SPACE
 *   ───────────────────────────────  ──────────  ──────────
 *   1. recursion                     O(2^n)      O(n)
 *   2. memoization                   O(n × W)    O(n × W)
 *   3. 2D tabulation                 O(n × W)    O(n × W)
 *   4. 1D, capacity BACKWARDS        O(n × W)    O(W)
 */


/*
┌── Version 1 ──────────────────────────────────────────────────────────────┐
│  Recursion ->  f(i, w) = max(skip, take)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

vector<int> wt = {1, 3, 4}, val = {15, 20, 30};

int f(int i, int w) {                       // items 0..i, capacity w
    if (i < 0 || w == 0) return 0;
    int skip = f(i - 1, w);
    int take = (wt[i] <= w) ? val[i] + f(i - 1, w - wt[i]) : 0;
    return max(skip, take);
}

int main() {

    cout << f(wt.size() - 1, 4) << endl;    // 35

    return 0;
}


/*
┌── Version 2 ──────────────────────────────────────────────────────────────┐
│  Memoization ->  memo[i][w]
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

vector<int> wt = {10, 20, 30}, val = {60, 100, 120};
vector<vector<int>> memo;

int f(int i, int w) {
    if (i < 0 || w == 0) return 0;
    if (memo[i][w] != -1) return memo[i][w];
    int skip = f(i - 1, w);
    int take = (wt[i] <= w) ? val[i] + f(i - 1, w - wt[i]) : 0;
    return memo[i][w] = max(skip, take);
}

int main() {

    int W = 50;
    memo.assign(wt.size(), vector<int>(W + 1, -1));
    cout << f(wt.size() - 1, W) << endl;    // 220  (100 + 120)

    return 0;
}


/*
┌── Version 3 ──────────────────────────────────────────────────────────────┐
│  2D tabulation ->  print the whole table
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {

    vector<int> wt = {1, 3, 4}, val = {15, 20, 30};
    int n = wt.size(), W = 4;
    vector<vector<int>> dp(n + 1, vector<int>(W + 1, 0));
    for (int i = 1; i <= n; i++)
        for (int w = 0; w <= W; w++) {
            dp[i][w] = dp[i - 1][w];                            // skip
            if (wt[i - 1] <= w)
                dp[i][w] = max(dp[i][w], val[i - 1] + dp[i - 1][w - wt[i - 1]]);
        }
    for (auto& row : dp) {
        for (int x : row) cout << x << "\t";
        cout << endl;
    }
    // 0  0  0  0  0
    // 0  15 15 15 15
    // 0  15 15 20 35
    // 0  15 15 20 35

    return 0;
}


/*
┌── Version 4 ──────────────────────────────────────────────────────────────┐
│  1D, capacity BACKWARDS ->  dp[w] = max(dp[w], val + dp[w - wt])
│
│  ✔ WHY backwards? dp[w - wt] must still be the PREVIOUS item's value.
│    Going forwards would let the same item be added twice.
│
│        forwards with item (1, 15):  dp[1]=15, dp[2]=dp[1]+15=30 ✘
│        (item 0 used twice!)
│        backwards:                    dp[2]=dp[1](old 0)+15=15 ✔
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int knapsack(const vector<int>& wt, const vector<int>& val, int W) {
    vector<int> dp(W + 1, 0);
    for (int i = 0; i < (int)wt.size(); i++)
        for (int w = W; w >= wt[i]; w--)
            dp[w] = max(dp[w], val[i] + dp[w - wt[i]]);
    return dp[W];
}

int main() {

    cout << knapsack({1, 3, 4}, {15, 20, 30}, 4) << endl;           // 35
    cout << knapsack({10, 20, 30}, {60, 100, 120}, 50) << endl;     // 220

    return 0;
}
