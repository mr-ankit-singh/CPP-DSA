/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                   18.  MINIMUM DAYS TO MAKE M BOUQUETS                    ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Answer search (min x)       Source : LeetCode 1482
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ bloomDay[i] = day flower i blooms. A bouquet needs k ADJACENT
 *    bloomed flowers. Return the minimum day to make m bouquets
 *    (-1 if impossible: m × k > n).
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        bloomDay = [1, 10, 3, 10, 2],  m = 3,  k = 1
 *
 *        day 1:  ✿  .  .  .  .     1 bouquet
 *        day 2:  ✿  .  .  .  ✿     2 bouquets
 *        day 3:  ✿  .  ✿  .  ✿     3 bouquets ✔   → Output : 3
 *
 *  How to identify  (WHY BINARY SEARCH?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "minimum day / time such that we can ..."
 *  ✔ Reason  : for a GUESSED day D, count bouquets in one scan: walk
 *    left to right, count a run of bloomed flowers (bloomDay <= D),
 *    every k in a row = 1 bouquet. Later day → more flowers →
 *    more bouquets (monotonic) → first D with bouquets >= m.
 *  ✔ Range   : lo = min(bloomDay), hi = max(bloomDay)
 *
 *        bloomDay = [7, 7, 7, 7, 12, 7, 7],  m = 2,  k = 3
 *
 *        day 7 : ✿ ✿ ✿ ✿ . ✿ ✿     runs 4 and 2 → 1 bouquet  ✘
 *        day 12: ✿ ✿ ✿ ✿ ✿ ✿ ✿     run 7 → 2 bouquets        ✔ → 12
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME                    SPACE
 *   ───────────────────────────────  ──────────────────────  ──────
 *   1. try every distinct day        O(n × distinct days)    O(n)
 *   2. binary search on day          O(n log(maxDay))        O(1)
 */


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Binary search on day (BEST) ->  count bouquets with a run counter
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int bouquets(const vector<int>& b, int day, int k) {
    int made = 0, run = 0;
    for (int x : b) {
        if (x <= day) {
            if (++run == k) { made++; run = 0; }
        } else run = 0;                     // run broken
    }
    return made;
}

int minDays(const vector<int>& b, int m, int k) {
    if ((long long)m * k > (long long)b.size()) return -1;
    int lo = *min_element(b.begin(), b.end());
    int hi = *max_element(b.begin(), b.end());
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (bouquets(b, mid, k) >= m) hi = mid;
        else lo = mid + 1;
    }
    return lo;
}

int main() {

    cout << minDays({1, 10, 3, 10, 2}, 3, 1) << endl;           // 3
    cout << minDays({1, 10, 3, 10, 2}, 3, 2) << endl;           // -1
    cout << minDays({7, 7, 7, 7, 12, 7, 7}, 2, 3) << endl;      // 12

    return 0;
}
