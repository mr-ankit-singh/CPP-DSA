/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║               15.  CAPACITY TO SHIP PACKAGES WITHIN D DAYS                ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Answer search (min x)       Source : LeetCode 1011
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ weights[i] = package weight, shipped IN ORDER. Each day the ship
 *    loads packages in order until the next one would exceed capacity.
 *    Return the MINIMUM capacity to ship everything within `days`.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        weights = [1,2,3,4,5,6,7,8,9,10],  days = 5   → 15
 *
 *        capacity 15:
 *        day 1: 1 2 3 4 5   (15)
 *        day 2: 6 7         (13)
 *        day 3: 8           (8)
 *        day 4: 9           (9)
 *        day 5: 10          (10)      → 5 days ✔
 *
 *  How to identify  (WHY BINARY SEARCH?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "minimum capacity such that it fits in D days"
 *  ✔ Reason  : for a GUESSED capacity, counting days is a simple greedy
 *    scan. Bigger capacity → fewer days (monotonic) → binary search the
 *    smallest capacity with days(cap) <= D.
 *  ✔ Range   : lo = max weight (must carry the heaviest package)
 *              hi = sum of weights (everything in one day)
 *
 *        cap   : 10  11  12  13  14  15  16 ...  55
 *        days  :  7   6   6   6   6   5   5 ...   1
 *        <= 5? :  N   N   N   N   N   Y   Y       Y
 *                                     ▲ answer 15
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME                    SPACE
 *   ───────────────────────────────  ──────────────────────  ──────
 *   1. try every capacity            O(n × sum)              O(1)
 *   2. binary search on capacity     O(n log(sum))           O(1)
 */


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Binary search on capacity (BEST) ->  greedy day count as the check
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <numeric>
#include <algorithm>
using namespace std;

int daysNeeded(const vector<int>& w, int cap) {
    int days = 1, load = 0;
    for (int x : w) {
        if (load + x > cap) { days++; load = 0; }   // start a new day
        load += x;
    }
    return days;
}

int shipWithinDays(const vector<int>& w, int D) {
    int lo = *max_element(w.begin(), w.end());
    int hi = accumulate(w.begin(), w.end(), 0);
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (daysNeeded(w, mid) <= D) hi = mid;
        else lo = mid + 1;
    }
    return lo;
}

int main() {

    cout << shipWithinDays({1, 2, 3, 4, 5, 6, 7, 8, 9, 10}, 5) << endl; // 15
    cout << shipWithinDays({3, 2, 2, 4, 1, 4}, 3) << endl;              // 6
    cout << shipWithinDays({1, 2, 3, 1, 1}, 4) << endl;                 // 3

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  See the YES / NO line ->  days needed for each capacity 10..16
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {

    vector<int> w = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    for (int cap = 10; cap <= 16; cap++) {
        int days = 1, load = 0;
        for (int x : w) {
            if (load + x > cap) { days++; load = 0; }
            load += x;
        }
        cout << cap << ":" << days << " ";
    }
    cout << endl;               // 10:7 11:6 12:6 13:6 14:6 15:5 16:5

    return 0;
}
