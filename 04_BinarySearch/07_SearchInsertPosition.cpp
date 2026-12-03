/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                        07.  SEARCH INSERT POSITION                        ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Lower bound                 Source : LeetCode 35
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Sorted array (unique). Return the index of target if found, else
 *    the index where it would be inserted to keep the order.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        [1, 3, 5, 6], 5  → 2          (found)
 *        [1, 3, 5, 6], 2  → 1          (goes between 1 and 3)
 *        [1, 3, 5, 6], 7  → 4          (goes at the end)
 *
 *        insert 2:   [1, ▼, 3, 5, 6]
 *                        index 1
 *
 *  How to identify  (WHY BINARY SEARCH?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : sorted + "where would it go"
 *  ✔ Reason  : the answer is the FIRST index with a[i] >= target
 *    = lower_bound. It can be n (after all elements) → use the
 *    half-open range [0, n).
 *
 *        a[i] >= 2 :  N  Y  Y  Y      → first Y at index 1
 *        a[i] >= 7 :  N  N  N  N      → no Y → n = 4
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME        SPACE
 *   ───────────────────────────────  ──────────  ──────
 *   1. linear: first a[i] >= target  O(n)        O(1)
 *   2. half-open binary search       O(log n)    O(1)
 *   3. STL lower_bound               O(log n)    O(1)
 */


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Half-open binary search (BEST) ->  [0, n), hi = mid when a[mid] >= t
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int searchInsert(const vector<int>& a, int t) {
    int lo = 0, hi = a.size();
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (a[mid] >= t) hi = mid;
        else lo = mid + 1;
    }
    return lo;
}

int main() {

    vector<int> a = {1, 3, 5, 6};
    cout << searchInsert(a, 5) << " " << searchInsert(a, 2) << " "
         << searchInsert(a, 7) << " " << searchInsert(a, 0) << endl;
    // 2 1 4 0

    return 0;
}


/*
┌── Approach 3 ─────────────────────────────────────────────────────────────┐
│  STL ->  lower_bound(b, e, t) - b
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {

    vector<int> a = {1, 3, 5, 6};
    for (int t : {5, 2, 7, 0})
        cout << lower_bound(a.begin(), a.end(), t) - a.begin() << " ";
    cout << endl;                           // 2 1 4 0

    return 0;
}
