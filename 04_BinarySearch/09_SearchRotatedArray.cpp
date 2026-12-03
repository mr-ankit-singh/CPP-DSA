/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                    09.  SEARCH IN ROTATED SORTED ARRAY                    ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Which half is sorted?       Source : LeetCode 33
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ A sorted array (unique values) was rotated at some pivot.
 *    Find target's index in O(log n), or -1.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        [4, 5, 6, 7, 0, 1, 2],  target = 0   → 4
 *
 *        value
 *          7 │          ●
 *          6 │       ●
 *          5 │    ●                         two sorted pieces
 *          4 │ ●
 *          2 │                      ●
 *          1 │                   ●
 *          0 │                ●
 *            └──────────────────────── index
 *              0  1  2  3  4  5  6
 *
 *  How to identify  (WHY BINARY SEARCH?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "rotated sorted array" + O(log n)
 *  ✔ Reason  : at ANY mid, at least ONE half (lo..mid or mid..hi) is
 *    normally sorted. Check if the target lies inside that sorted
 *    half's range: yes → search there, no → search the other half.
 *
 *        lo=0 hi=6 mid=3 (7):  left [4..7] sorted, 0 not in [4,7]
 *                               → go right  lo = 4
 *        lo=4 hi=6 mid=5 (1):  left [0..1] sorted, 0 in [0,1]
 *                               → go left   hi = 4
 *        lo=4 hi=4 mid=4 (0):  FOUND ✔
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME        SPACE
 *   ───────────────────────────────  ──────────  ──────
 *   1. linear scan                   O(n)        O(1)
 *   2. find pivot, then normal BS    O(log n)    O(1)
 *   3. one pass "sorted half"        O(log n)    O(1)
 */


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Find the pivot (min index), then binary search the right piece
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int search(const vector<int>& a, int t) {
    int n = a.size(), lo = 0, hi = n - 1;
    while (lo < hi) {                       // index of the minimum
        int mid = lo + (hi - lo) / 2;
        if (a[mid] > a[hi]) lo = mid + 1;
        else hi = mid;
    }
    int pivot = lo;
    auto bs = [&](int l, int r) {
        auto it = lower_bound(a.begin() + l, a.begin() + r, t);
        return (it != a.begin() + r && *it == t) ? int(it - a.begin()) : -1;
    };
    int left = bs(0, pivot);
    return left != -1 ? left : bs(pivot, n);
}

int main() {

    cout << search({4, 5, 6, 7, 0, 1, 2}, 0) << endl;   // 4
    cout << search({4, 5, 6, 7, 0, 1, 2}, 3) << endl;   // -1

    return 0;
}


/*
┌── Approach 3 ─────────────────────────────────────────────────────────────┐
│  One pass (BEST) ->  find the sorted half, is target inside it?
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int search(const vector<int>& a, int t) {
    int lo = 0, hi = a.size() - 1;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        if (a[mid] == t) return mid;
        if (a[lo] <= a[mid]) {                      // left half sorted
            if (a[lo] <= t && t < a[mid]) hi = mid - 1;
            else lo = mid + 1;
        } else {                                    // right half sorted
            if (a[mid] < t && t <= a[hi]) lo = mid + 1;
            else hi = mid - 1;
        }
    }
    return -1;
}

int main() {

    cout << search({4, 5, 6, 7, 0, 1, 2}, 0) << endl;   // 4
    cout << search({4, 5, 6, 7, 0, 1, 2}, 3) << endl;   // -1
    cout << search({1}, 0) << endl;                     // -1
    cout << search({3, 1}, 1) << endl;                  // 1

    return 0;
}
