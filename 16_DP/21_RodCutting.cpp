/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                  21.  ROD CUTTING  (unbounded knapsack)                   ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Unbounded knapsack (reuse)  Source : GFG / CLRS
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ A rod of length n. price[i] = price of a piece of length i+1.
 *    Cut the rod into pieces (any lengths, any number of times) to get
 *    the MAXIMUM total price.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        length :  1   2   3   4   5   6   7   8
 *        price  :  1   5   8   9  10  17  17  20         n = 8
 *
 *        8 = 2 + 6  →  5 + 17 = 22   ✔ best
 *        8 = 4 + 4  →  9 + 9  = 18
 *        no cut     →  20
 *
 *  How to identify  (WHY DP?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "maximize value", pieces / items can be REUSED any
 *    number of times → UNBOUNDED knapsack
 *        capacity = rod length,  item = piece length,  value = price
 *  ✔ Difference from 0/1 knapsack (file 18):
 *        0/1      : after taking item i, move to i-1   (once)
 *        unbounded: after taking item i, STAY on i      (again)
 *    → in the 1D version loop capacity FORWARDS
 *
 *  STATE + RECURRENCE
 *  ────────────────────────────────────────────────────────────────────────────
 *        dp[len] = best price for a rod of length len
 *        dp[len] = max over first piece p (1..len) of
 *                  price[p-1] + dp[len - p]
 *        base  : dp[0] = 0
 *
 *  Table filled step by step
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        len   best first cut                         dp[len]
 *        ───   ────────────────────────────────────   ───────
 *        0                                               0
 *        1     1+dp0                                     1
 *        2     max(1+dp1=2, 5+dp0=5)                     5
 *        3     max(1+dp2=6, 5+dp1=6, 8)                  8
 *        4     max(1+8, 5+5, 8+1, 9)                    10
 *        5     max(1+10, 5+8, 8+5, 9+1, 10)             13
 *        6     max(..., 17)                             17
 *        7     max(1+17, 5+13, ...)                     18
 *        8     max(5+17, ...)                           22 ✔
 *
 *  ✔ Same pattern: unbounded knapsack, coin change (files 11, 12),
 *    "maximum ribbon cut", "integer break"
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME        SPACE
 *   ───────────────────────────────  ──────────  ──────
 *   1. recursion (first cut)         O(2^n)      O(n)
 *   2. memoization                   O(n²)       O(n)
 *   3. tabulation dp[len]            O(n²)       O(n)
 *   4. knapsack style, forward loop  O(n²)       O(n)
 */


/*
┌── Version 1 ──────────────────────────────────────────────────────────────┐
│  Recursion ->  try every length for the first piece
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

vector<int> price = {1, 5, 8, 9, 10, 17, 17, 20};

int f(int len) {
    if (len == 0) return 0;
    int best = 0;
    for (int p = 1; p <= len; p++) best = max(best, price[p - 1] + f(len - p));
    return best;
}

int main() {

    cout << f(8) << endl;                   // 22

    return 0;
}


/*
┌── Version 2 ──────────────────────────────────────────────────────────────┐
│  Memoization ->  memo[len]
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

vector<int> price = {3, 5, 8, 9, 10, 17, 17, 20};
vector<int> memo;

int f(int len) {
    if (len == 0) return 0;
    if (memo[len] != -1) return memo[len];
    int best = 0;
    for (int p = 1; p <= len; p++) best = max(best, price[p - 1] + f(len - p));
    return memo[len] = best;
}

int main() {

    memo.assign(9, -1);
    cout << f(8) << endl;                   // 24  (eight pieces of 1)

    return 0;
}


/*
┌── Version 3 ──────────────────────────────────────────────────────────────┐
│  Tabulation ->  dp[len] = max price[p-1] + dp[len-p]
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {

    vector<int> price = {1, 5, 8, 9, 10, 17, 17, 20};
    int n = 8;
    vector<int> dp(n + 1, 0);
    for (int len = 1; len <= n; len++)
        for (int p = 1; p <= len; p++)
            dp[len] = max(dp[len], price[p - 1] + dp[len - p]);
    for (int x : dp) cout << x << " ";      // 0 1 5 8 10 13 17 18 22
    cout << endl;

    return 0;
}


/*
┌── Version 4 ──────────────────────────────────────────────────────────────┐
│  Unbounded knapsack form ->  items outside, capacity FORWARDS
│  ✔ Forwards = the same piece can be used again (dp[w - len] is new)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {

    vector<int> price = {1, 5, 8, 9, 10, 17, 17, 20};
    int n = 8;
    vector<int> dp(n + 1, 0);
    for (int len = 1; len <= n; len++)              // item = piece length
        for (int w = len; w <= n; w++)              // FORWARDS
            dp[w] = max(dp[w], price[len - 1] + dp[w - len]);
    cout << dp[n] << endl;                  // 22

    return 0;
}
