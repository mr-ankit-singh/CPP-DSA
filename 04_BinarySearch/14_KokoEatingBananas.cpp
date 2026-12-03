/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                         14.  KOKO EATING BANANAS                          ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Answer search (min x)       Source : LeetCode 875
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ piles[i] bananas. Each hour Koko picks ONE pile and eats up to k
 *    bananas from it (if the pile has less, she finishes it and waits).
 *    Return the MINIMUM k to finish all piles within h hours.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        piles = [3, 6, 7, 11],  h = 8   → 4
 *
 *        k = 4:  3 → 1h,  6 → 2h,  7 → 2h,  11 → 3h   = 8h ✔
 *        k = 3:  1 + 2 + 3 + 4 = 10h ✘
 *
 *  How to identify  (WHY BINARY SEARCH?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "minimum speed / rate such that it finishes in h"
 *  ✔ Reason  : for a GUESSED k, hours(k) = sum of ceil(p / k) is easy.
 *    Bigger k → fewer hours (monotonic) → ok(k) = hours(k) <= h is
 *        N N N ... N Y Y Y ... Y
 *    → binary search the FIRST Y over k in [1, max pile].
 *
 *        k      :  1   2   3   4   5   6   7   ...  11
 *        hours  : 27  15  10   8   8   6   5   ...   4
 *        ok?    :  N   N   N   Y   Y   Y   Y         Y
 *                              ▲
 *
 *        binary search steps (lo..hi over k):
 *        lo=1  hi=11  mid=6  hours 6  <= 8 → hi = 6
 *        lo=1  hi=6   mid=3  hours 10 >  8 → lo = 4
 *        lo=4  hi=6   mid=5  hours 8  <= 8 → hi = 5
 *        lo=4  hi=5   mid=4  hours 8  <= 8 → hi = 4    → answer 4 ✔
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME                SPACE
 *   ───────────────────────────────  ──────────────────  ──────
 *   1. try k = 1, 2, 3, ...          O(maxPile × n)      O(1)
 *   2. binary search on k  (best)    O(n log maxPile)    O(1)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Linear ->  first k that works
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {

    vector<int> piles = {3, 6, 7, 11};
    int h = 8;
    for (int k = 1; ; k++) {
        long long hours = 0;
        for (int p : piles) hours += (p + k - 1) / k;
        if (hours <= h) { cout << k << endl; break; }   // 4
    }

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Binary search on speed (BEST) ->  first k with hours(k) <= h
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int minEatingSpeed(const vector<int>& piles, int h) {
    auto hours = [&](int k) {
        long long t = 0;
        for (int p : piles) t += (p + k - 1) / k;   // ceil(p / k)
        return t;
    };
    int lo = 1, hi = *max_element(piles.begin(), piles.end());
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (hours(mid) <= h) hi = mid;
        else lo = mid + 1;
    }
    return lo;
}

int main() {

    cout << minEatingSpeed({3, 6, 7, 11}, 8) << endl;           // 4
    cout << minEatingSpeed({30, 11, 23, 4, 20}, 5) << endl;     // 30
    cout << minEatingSpeed({30, 11, 23, 4, 20}, 6) << endl;     // 23

    return 0;
}
