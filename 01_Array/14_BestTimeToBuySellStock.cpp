/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                   14.  BEST TIME TO BUY AND SELL STOCK                    ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Running minimum             Source : LeetCode 121
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ prices[i] = price on day i. Buy on one day, sell on a LATER day.
 *    Return the max profit (0 if no profit is possible).
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        prices = [7, 1, 5, 3, 6, 4]
 *
 *        price
 *          7 │ ●
 *          6 │                 ●   ◄ sell (day 4)
 *          5 │         ●
 *          4 │                     ●
 *          3 │             ●
 *          1 │     ●               ◄ buy (day 1)
 *            └──────────────────────── day
 *              0   1   2   3   4   5
 *
 *        profit = 6 - 1 = 5
 *
 *  How to identify  (WHICH ARRAY TECHNIQUE?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal    : "buy before sell", "max difference a[j] - a[i], i < j"
 *  ✔ Technique : walk left to right, keep the CHEAPEST price so far.
 *    Selling today gives (today - cheapest). Keep the best of these.
 *    Brute force compares all pairs → O(n²).
 *
 *        day   price   minSoFar   today's profit   best
 *        ───   ─────   ────────   ──────────────   ────
 *         0      7        7             0            0
 *         1      1        1             0            0
 *         2      5        1             4            4
 *         3      3        1             2            4
 *         4      6        1             5            5 ✔
 *         5      4        1             3            5
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME      SPACE
 *   ───────────────────────────────  ────────  ──────
 *   1. all pairs (buy i, sell j)     O(n²)     O(1)
 *   2. running minimum  (best)       O(n)      O(1)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Brute force ->  every buy day i, every later sell day j
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {

    vector<int> p = {7, 1, 5, 3, 6, 4};
    int best = 0;
    for (int i = 0; i < (int)p.size(); i++)
        for (int j = i + 1; j < (int)p.size(); j++)
            best = max(best, p[j] - p[i]);
    cout << best << endl;                   // 5

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Running minimum (BEST) ->  minPrice so far, profit = price - minPrice
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <climits>
#include <algorithm>
using namespace std;

int maxProfit(const vector<int>& p) {
    int minPrice = INT_MAX, best = 0;
    for (int x : p) {
        minPrice = min(minPrice, x);
        best = max(best, x - minPrice);
    }
    return best;
}

int main() {

    cout << maxProfit({7, 1, 5, 3, 6, 4}) << endl;  // 5
    cout << maxProfit({7, 6, 4, 3, 1}) << endl;     // 0 (price only falls)

    return 0;
}
