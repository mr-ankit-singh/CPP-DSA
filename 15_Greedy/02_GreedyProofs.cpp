/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                02.  WHY GREEDY WORKS  —  AND WHEN IT FAILS                ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  The exchange argument  (the standard proof)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Take ANY optimal answer OPT. If it does not use the greedy
 *    choice g, SWAP something in OPT for g. Show the answer does not
 *    get worse. → there is an optimal answer containing g → greedy is
 *    safe to commit to g. Repeat for the rest.
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  EXAMPLE PROOF: max non-overlapping meetings → sort by END           ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        greedy picks g = the meeting that ENDS first
 *        OPT picks some first meeting x instead (x ends at or after g)
 *
 *        time  ─────────────────────────────────────►
 *        g     [====]
 *        x     [========]
 *        rest            [====]   [=====]   (OPT's other meetings,
 *                                            all start after x ends)
 *
 *        replace x by g: g ends EARLIER than x, so it still does not
 *        overlap the rest → same count → still optimal ✔
 *
 *        ⚠ sort by START fails:
 *        long  [==================]
 *        short    [==]  [==]  [==]
 *        start-first picks "long" → 1 meeting; correct answer is 3
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  WHEN GREEDY FAILS  —  counter-examples to remember                  ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   PROBLEM                      GREEDY IDEA              BREAKS ON
 *   ───────────────────────────  ───────────────────────  ─────────────
 *   coin change, coins {1,3,4},  biggest coin first        6 = 4+1+1 (3)
 *   amount 6                                               but 3+3 (2) ✔
 *   0/1 knapsack                 best value/weight first   items can't
 *                                                          be split → DP
 *   longest path in a graph      take the longest edge     later edges
 *                                                          may be tiny
 *   activity selection           shortest meeting first    see below
 *
 *        shortest-first fails:
 *        A   [=====]       [=====]
 *        B         [===]                 shortest is B, but B blocks
 *                                        both A's → 1 instead of 2
 *
 *  ✔ If you can build such a small counter-example in 2 minutes,
 *    greedy is wrong → think DP.
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  PRACTICAL CHECK  —  compare with brute force                        ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        write the greedy, write a tiny brute force (all subsets /
 *        permutations), run both on many random small inputs.
 *        Any difference = greedy is wrong (and you get the example).
 */


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Coin change ->  greedy vs DP on coins {1, 3, 4}
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int greedyCoins(vector<int> coins, int amt) {
    sort(coins.rbegin(), coins.rend());
    int cnt = 0;
    for (int c : coins) while (amt >= c) { amt -= c; cnt++; }
    return cnt;
}

int dpCoins(const vector<int>& coins, int amt) {
    vector<int> dp(amt + 1, 1e9);
    dp[0] = 0;
    for (int a = 1; a <= amt; a++)
        for (int c : coins)
            if (c <= a) dp[a] = min(dp[a], dp[a - c] + 1);
    return dp[amt];
}

int main() {

    vector<int> coins = {1, 3, 4};
    cout << greedyCoins(coins, 6) << " vs " << dpCoins(coins, 6) << endl;
    // 3 vs 2

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Activity selection ->  sort by end (right) vs sort by start (wrong)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int countGreedy(vector<pair<int, int>> v, bool byEnd) {
    if (byEnd) sort(v.begin(), v.end(),
                    [](auto& a, auto& b) { return a.second < b.second; });
    else sort(v.begin(), v.end());
    int cnt = 0, lastEnd = -1;
    for (auto& [s, e] : v)
        if (s >= lastEnd) { cnt++; lastEnd = e; }
    return cnt;
}

int main() {

    vector<pair<int, int>> v = {{0, 10}, {1, 3}, {4, 6}, {7, 9}};
    cout << "by start: " << countGreedy(v, false) << endl;     // by start: 1
    cout << "by end:   " << countGreedy(v, true) << endl;      // by end:   3

    return 0;
}
