/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                 10.  FIND MINIMUM IN ROTATED SORTED ARRAY                 ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Compare mid with right end  Source : LeetCode 153
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ A sorted array (unique) was rotated. Return the MINIMUM element
 *    in O(log n).
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        [3, 4, 5, 1, 2]        → 1
 *        [4, 5, 6, 7, 0, 1, 2]  → 0
 *        [11, 13, 15, 17]       → 11    (not rotated)
 *
 *        [ 4  5  6  7 | 0  1  2 ]
 *          high piece   low piece    the min is where the "drop" is
 *                       ▲
 *
 *  How to identify  (WHY BINARY SEARCH?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : rotated sorted + minimum / pivot + O(log n)
 *  ✔ Reason  : compare a[mid] with a[hi]:
 *        a[mid] > a[hi] → mid is in the HIGH piece → min is right of
 *                         mid → lo = mid + 1
 *        a[mid] <= a[hi]→ mid is in the LOW piece → min is mid or left
 *                         → hi = mid
 *    loop ends with lo == hi = index of the minimum
 *
 *        [4, 5, 6, 7, 0, 1, 2]
 *        lo=0 hi=6 mid=3: 7 > 2 → lo = 4
 *        lo=4 hi=6 mid=5: 1 <= 2 → hi = 5
 *        lo=4 hi=5 mid=4: 0 <= 1 → hi = 4    → a[4] = 0 ✔
 *
 *  ✔ With DUPLICATES (LC 154): if a[mid] == a[hi], just hi-- (worst
 *    case O(n))
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME        SPACE
 *   ───────────────────────────────  ──────────  ──────
 *   1. linear min                    O(n)        O(1)
 *   2. binary search vs a[hi]        O(log n)    O(1)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Linear ->  min_element
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {

    vector<int> a = {4, 5, 6, 7, 0, 1, 2};
    cout << *min_element(a.begin(), a.end()) << endl;   // 0

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Binary search (BEST) ->  a[mid] > a[hi] ? go right : keep mid
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int findMin(const vector<int>& a) {
    int lo = 0, hi = a.size() - 1;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (a[mid] > a[hi]) lo = mid + 1;
        else hi = mid;
    }
    return a[lo];
}

int findMinDup(const vector<int>& a) {     // duplicates allowed
    int lo = 0, hi = a.size() - 1;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (a[mid] > a[hi]) lo = mid + 1;
        else if (a[mid] < a[hi]) hi = mid;
        else hi--;                          // can't decide → shrink
    }
    return a[lo];
}

int main() {

    cout << findMin({3, 4, 5, 1, 2}) << " " << findMin({4, 5, 6, 7, 0, 1, 2})
         << " " << findMin({11, 13, 15, 17}) << endl;   // 1 0 11
    cout << findMinDup({2, 2, 2, 0, 1}) << endl;        // 0

    return 0;
}
