/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                     11.  COIN CHANGE  (minimum coins)                     ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Unbounded knapsack (min)    Source : LeetCode 322
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Coin types (unlimited of each) and an amount. Return the FEWEST
 *    coins that make the amount, or -1 if impossible.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        coins = [1, 2, 5],  amount = 11   → 3   (5 + 5 + 1)
 *        coins = [2],        amount = 3    → -1
 *
 *  How to identify  (WHY DP?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "minimum number of coins / items", unlimited supply
 *  ✔ Greedy (largest coin first) FAILS: coins [1, 3, 4], amount 6 →
 *    greedy 4+1+1 = 3 coins, best 3+3 = 2 coins
 *  ✔ Think: the LAST coin used is some c. Then the rest is the best
 *    way to make (amount - c). Try every c, keep the minimum.
 *
 *  STATE + RECURRENCE
 *  ────────────────────────────────────────────────────────────────────────────
 *        dp[a] = min coins to make amount a
 *        dp[a] = 1 + min over coins c <= a of dp[a - c]
 *        base  : dp[0] = 0,  impossible = INF
 *        answer: dp[amount] (or -1 if still INF)
 *
 *  Recursion tree for amount 6, coins [1, 3, 4]  (repeats marked ◄)
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *                              f(6)
 *               -1 /            | -3          \ -4
 *               f(5)           f(3) ◄          f(2) ◄
 *            /   |   \        /    \           /
 *         f(4) f(2)◄ f(1)◄  f(2)◄  f(0)      f(1) ◄
 *         ...                       = 0
 *
 *  Table filled step by step  (coins [1, 3, 4])
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        a   try c=1        try c=3        try c=4        dp[a]
 *        ─   ────────────   ────────────   ────────────   ─────
 *        0   -              -              -                0
 *        1   dp0+1 = 1      -              -                1
 *        2   dp1+1 = 2      -              -                2
 *        3   dp2+1 = 3      dp0+1 = 1      -                1
 *        4   dp3+1 = 2      dp1+1 = 2      dp0+1 = 1        1
 *        5   dp4+1 = 2      dp2+1 = 3      dp1+1 = 2        2
 *        6   dp5+1 = 3      dp3+1 = 2      dp2+1 = 3        2 ✔
 *
 *  Approaches  (A = amount, k = number of coin types)
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME          SPACE
 *   ───────────────────────────────  ────────────  ──────
 *   1. recursion                     O(k^A)        O(A)
 *   2. memoization                   O(A × k)      O(A)
 *   3. tabulation  (best)            O(A × k)      O(A)
 *   4. BFS (each coin = 1 step)      O(A × k)      O(A)
 */


/*
┌── Version 1 ──────────────────────────────────────────────────────────────┐
│  Recursion ->  f(a) = 1 + min f(a - c)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <climits>
#include <algorithm>
using namespace std;

vector<int> coins = {1, 3, 4};

int f(int a) {
    if (a == 0) return 0;
    int best = INT_MAX;
    for (int c : coins)
        if (c <= a) {
            int sub = f(a - c);
            if (sub != INT_MAX) best = min(best, sub + 1);
        }
    return best;                            // INT_MAX = impossible
}

int main() {

    cout << f(6) << endl;                   // 2

    return 0;
}


/*
┌── Version 2 ──────────────────────────────────────────────────────────────┐
│  Memoization ->  memo[a], -2 means "not computed yet"
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <climits>
#include <algorithm>
using namespace std;

vector<int> coins = {1, 2, 5};
vector<int> memo;

int f(int a) {
    if (a == 0) return 0;
    if (memo[a] != -2) return memo[a];
    int best = INT_MAX;
    for (int c : coins)
        if (c <= a) {
            int sub = f(a - c);
            if (sub != -1) best = min(best, sub + 1);
        }
    return memo[a] = (best == INT_MAX ? -1 : best);
}

int main() {

    int amount = 11;
    memo.assign(amount + 1, -2);
    cout << f(amount) << endl;              // 3

    return 0;
}


/*
┌── Version 3 ──────────────────────────────────────────────────────────────┐
│  Tabulation (BEST) ->  dp[0] = 0, others INF, fill a = 1..amount
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int coinChange(const vector<int>& coins, int amount) {
    const int INF = amount + 1;             // more than any real answer
    vector<int> dp(amount + 1, INF);
    dp[0] = 0;
    for (int a = 1; a <= amount; a++)
        for (int c : coins)
            if (c <= a) dp[a] = min(dp[a], dp[a - c] + 1);
    return dp[amount] >= INF ? -1 : dp[amount];
}

int main() {

    cout << coinChange({1, 2, 5}, 11) << endl;      // 3
    cout << coinChange({2}, 3) << endl;             // -1
    cout << coinChange({1, 3, 4}, 6) << endl;       // 2
    cout << coinChange({1}, 0) << endl;             // 0

    return 0;
}


/*
┌── Approach 4 ─────────────────────────────────────────────────────────────┐
│  BFS ->  amounts are nodes, using a coin is an edge of cost 1
│  ✔ First time we reach 0 (from amount down) = fewest coins
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <queue>
using namespace std;

int main() {

    vector<int> coins = {1, 2, 5};
    int amount = 11;
    vector<int> dist(amount + 1, -1);
    queue<int> q;
    dist[amount] = 0;
    q.push(amount);
    while (!q.empty()) {
        int a = q.front(); q.pop();
        if (a == 0) break;
        for (int c : coins)
            if (a - c >= 0 && dist[a - c] == -1) {
                dist[a - c] = dist[a] + 1;
                q.push(a - c);
            }
    }
    cout << dist[0] << endl;                // 3

    return 0;
}
