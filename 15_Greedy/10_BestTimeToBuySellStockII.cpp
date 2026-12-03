/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                  10.  BEST TIME TO BUY AND SELL STOCK II                  ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : collect every upward step  Source : LeetCode 122
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Buy and sell as many times as you like (hold at most one share at
 *    a time). Maximum profit?
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        prices = [7, 1, 5, 3, 6, 4]   → 7    (1→5: +4, 3→6: +3)
 *        prices = [1, 2, 3, 4, 5]      → 4
 *
 *  How to identify  (WHY GREEDY?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : unlimited transactions, no fee / cooldown
 *  ✔ Reason  : any profit from buy at i, sell at j equals the SUM of
 *    the daily changes between i and j. With unlimited trades, just
 *    take every POSITIVE daily change and skip every negative one.
 *
 *        price
 *          7 █
 *          6 █           █
 *          5 █     █     █
 *          4 █     █     █  █
 *          3 █     █  █  █  █
 *          1 █  █  █  █  █  █
 *            ─────────────────
 *        day 0  1  2  3  4  5
 *        diff  -6 +4 -2 +3 -2      take +4 and +3 → 7 ✔
 *
 *        [1,2,3,4,5]: one trade 1→5 = +4 = (+1)+(+1)+(+1)+(+1)
 *
 *  ✔ With a fee / cooldown / at most k trades → DP (16_DP/26)
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME      SPACE
 *   ───────────────────────────────  ────────  ──────
 *   1. DP: hold / free states        O(n)      O(1)
 *   2. sum of positive diffs (best)  O(n)      O(1)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  DP states ->  free = best with no share, hold = best holding one
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int maxProfit(const vector<int>& p) {
    int freeCash = 0, hold = -p[0];
    for (int i = 1; i < (int)p.size(); i++) {
        int nf = max(freeCash, hold + p[i]);    // sell today or not
        int nh = max(hold, freeCash - p[i]);    // buy today or not
        freeCash = nf;
        hold = nh;
    }
    return freeCash;
}

int main() {

    cout << maxProfit({7, 1, 5, 3, 6, 4}) << " " << maxProfit({1, 2, 3, 4, 5})
         << endl;                           // 7 4

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Greedy (BEST) ->  add every rise
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int maxProfit(const vector<int>& p) {
    int profit = 0;
    for (int i = 1; i < (int)p.size(); i++)
        profit += max(0, p[i] - p[i - 1]);
    return profit;
}

int main() {

    cout << maxProfit({7, 1, 5, 3, 6, 4}) << " " << maxProfit({1, 2, 3, 4, 5})
         << " " << maxProfit({7, 6, 4, 3, 1}) << endl;     // 7 4 0

    return 0;
}
