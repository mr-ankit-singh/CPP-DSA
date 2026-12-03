/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                    25.  GREEDY vs DP  —  MINIMUM COINS                    ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : test greedy against DP  Source : GFG / LC 322 discussion
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Minimum number of coins to make an amount (unlimited coins).
 *    When is "biggest coin first" correct, and when is it wrong?
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        coins {1, 2, 5, 10, 20, 50, 100, 500, 2000}, amount 93
 *            greedy: 50 + 20 + 20 + 2 + 1 = 5 coins ✔ (optimal)
 *        coins {1, 3, 4}, amount 6
 *            greedy: 4 + 1 + 1 = 3 coins ✘   DP: 3 + 3 = 2 coins
 *
 *  How to identify  (GREEDY OR DP?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "minimum coins / notes"
 *  ✔ Real currency systems are "canonical": greedy is always optimal
 *    (each coin is "big enough" compared to the smaller ones)
 *  ✔ Arbitrary coins → greedy can fail → use DP (16_DP/11):
 *        dp[a] = min over coins c of dp[a - c] + 1
 *
 *        coins {1, 3, 4}
 *
 *        amount   greedy picks     greedy   DP best    DP
 *        ──────   ──────────────   ──────   ────────   ──
 *          5      4+1                 2     4+1         2
 *          6      4+1+1               3     3+3         2  ✘ greedy
 *          7      4+3                 2     4+3         2
 *          8      4+4                 2     4+4         2
 *
 *  ✔ Safe practice: if the question gives arbitrary coins → DP.
 *    If it says "Indian currency / standard notes" → greedy is fine.
 *  ✔ You can CHECK a coin system: compare greedy vs DP for every
 *    amount up to (largest + second largest) — a known bound for the
 *    smallest counter-example.
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME            SPACE
 *   ───────────────────────────────  ──────────────  ──────
 *   1. greedy (canonical coins)      O(k + answer)   O(1)
 *   2. DP (any coins)                O(amount × k)   O(amount)
 */


/*
┌── Approach 1 vs 2 ────────────────────────────────────────────────────────┐
│  Greedy and DP side by side ->  find the first amount where they differ
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int greedyCount(const vector<int>& desc, int a) {
    int cnt = 0;
    for (int c : desc) { cnt += a / c; a %= c; }
    return cnt;
}

int firstCounterExample(vector<int> coins) {
    sort(coins.rbegin(), coins.rend());
    int limit = coins[0] + (coins.size() > 1 ? coins[1] : 0);
    vector<int> dp(limit + 1, 1e9);
    dp[0] = 0;
    for (int a = 1; a <= limit; a++) {
        for (int c : coins) if (c <= a) dp[a] = min(dp[a], dp[a - c] + 1);
        if (greedyCount(coins, a) != dp[a]) return a;
    }
    return -1;                              // greedy is always optimal
}

int main() {

    cout << greedyCount({50, 20, 10, 5, 2, 1}, 93) << endl;            // 5
    cout << firstCounterExample({1, 3, 4}) << endl;                    // 6
    cout << firstCounterExample({1, 2, 5, 10, 20, 50, 100}) << endl;   // -1
    cout << firstCounterExample({1, 5, 6, 9}) << endl;                 // 11

    return 0;
}
