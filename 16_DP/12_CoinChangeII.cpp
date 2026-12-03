/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                   12.  COIN CHANGE II  (count the ways)                   ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Unbounded knapsack (count)  Source : LeetCode 518
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Count the number of COMBINATIONS of coins (unlimited supply) that
 *    make the amount. Order does NOT matter: 1+2 and 2+1 are the same.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        coins = [1, 2, 5],  amount = 5   → 4
 *
 *        5
 *        2 + 2 + 1
 *        2 + 1 + 1 + 1
 *        1 + 1 + 1 + 1 + 1
 *
 *  How to identify  (WHY DP?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "number of ways / combinations" to reach a total
 *  ✔ The trap: if you loop amounts OUTSIDE and coins INSIDE, you count
 *    1+2 and 2+1 separately (PERMUTATIONS). To count combinations,
 *    process one COIN TYPE at a time: coins OUTSIDE, amounts INSIDE.
 *
 *  STATE + RECURRENCE  (2D view first)
 *  ────────────────────────────────────────────────────────────────────────────
 *        dp[i][a] = ways to make amount a using only the first i coins
 *
 *                          ┌─ don't use coin i:   dp[i-1][a]
 *        dp[i][a] = sum ───┤
 *                          └─ use coin i again:   dp[i][a - coin]
 *
 *        base  : dp[i][0] = 1  (one way to make 0: take nothing)
 *
 *  2D table  (coins [1, 2, 5], amount 5)
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *                     amount →   0   1   2   3   4   5
 *        no coins              [ 1   0   0   0   0   0 ]
 *        coins {1}             [ 1   1   1   1   1   1 ]
 *        coins {1,2}           [ 1   1   2   2   3   3 ]
 *        coins {1,2,5}         [ 1   1   2   2   3   4 ] ✔
 *                                                    ▲
 *                     dp[{1,2,5}][5] = dp[{1,2}][5] + dp[{1,2,5}][0]
 *                                    =      3       +      1      = 4
 *
 *  1D version: same table, but each row overwrites the previous one
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        dp = [1 0 0 0 0 0]
 *        coin 1: dp[a] += dp[a-1]  → [1 1 1 1 1 1]
 *        coin 2: dp[a] += dp[a-2]  → [1 1 2 2 3 3]
 *        coin 5: dp[a] += dp[a-5]  → [1 1 2 2 3 4]  ✔
 *
 *  Approaches  (A = amount, k = coin types)
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME          SPACE
 *   ───────────────────────────────  ────────────  ──────
 *   1. recursion (index, amount)     exponential   O(A)
 *   2. memoization                   O(k × A)      O(k × A)
 *   3. 2D tabulation                 O(k × A)      O(k × A)
 *   4. 1D, coins outside  (best)     O(k × A)      O(A)
 */


/*
┌── Version 1 ──────────────────────────────────────────────────────────────┐
│  Recursion ->  f(i, a): use coin i again, or move to the next coin
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

vector<int> coins = {1, 2, 5};

int f(int i, int a) {
    if (a == 0) return 1;
    if (i == (int)coins.size() || a < 0) return 0;
    return f(i, a - coins[i])               // use coin i (stay on i)
         + f(i + 1, a);                     // never use coin i again
}

int main() {

    cout << f(0, 5) << endl;                // 4

    return 0;
}


/*
┌── Version 2 ──────────────────────────────────────────────────────────────┐
│  Memoization ->  memo[i][a]
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

vector<int> coins = {1, 2, 5};
vector<vector<long long>> memo;

long long f(int i, int a) {
    if (a == 0) return 1;
    if (i == (int)coins.size() || a < 0) return 0;
    if (memo[i][a] != -1) return memo[i][a];
    return memo[i][a] = f(i, a - coins[i]) + f(i + 1, a);
}

int main() {

    int amount = 100;
    memo.assign(coins.size(), vector<long long>(amount + 1, -1));
    cout << f(0, amount) << endl;           // 541

    return 0;
}


/*
┌── Version 3 ──────────────────────────────────────────────────────────────┐
│  2D tabulation ->  rows = coins used so far, columns = amount
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {

    vector<int> coins = {1, 2, 5};
    int A = 5, k = coins.size();
    vector<vector<int>> dp(k + 1, vector<int>(A + 1, 0));
    for (int i = 0; i <= k; i++) dp[i][0] = 1;
    for (int i = 1; i <= k; i++)
        for (int a = 1; a <= A; a++) {
            dp[i][a] = dp[i - 1][a];
            if (a >= coins[i - 1]) dp[i][a] += dp[i][a - coins[i - 1]];
        }
    for (auto& row : dp) {
        for (int x : row) cout << x << " ";
        cout << endl;
    }
    // 1 0 0 0 0 0
    // 1 1 1 1 1 1
    // 1 1 2 2 3 3
    // 1 1 2 2 3 4

    return 0;
}


/*
┌── Version 4 ──────────────────────────────────────────────────────────────┐
│  1D, coins OUTSIDE (BEST) ->  combinations
│  ✔ Compare: amounts outside → counts permutations (block below)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {

    vector<int> coins = {1, 2, 5};
    int A = 5;

    vector<long long> comb(A + 1, 0);       // combinations
    comb[0] = 1;
    for (int c : coins)
        for (int a = c; a <= A; a++) comb[a] += comb[a - c];

    vector<long long> perm(A + 1, 0);       // permutations (order matters)
    perm[0] = 1;
    for (int a = 1; a <= A; a++)
        for (int c : coins)
            if (c <= a) perm[a] += perm[a - c];

    cout << "combinations: " << comb[A] << endl;    // combinations: 4
    cout << "permutations: " << perm[A] << endl;    // permutations: 9

    return 0;
}
