/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                  06.  FIRST AND LAST POSITION OF ELEMENT                  ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Lower + upper bound         Source : LeetCode 34
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Sorted array with duplicates. Return [first, last] index of
 *    target, or [-1, -1]. O(log n).
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        nums = [5, 7, 7, 8, 8, 10],  target = 8   → [3, 4]
 *
 *        index :  0   1   2   3   4   5
 *        nums  :  5   7   7   8   8  10
 *                             ▲   ▲
 *                          first last
 *
 *  How to identify  (WHY BINARY SEARCH?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : sorted + "first / last occurrence" + O(log n)
 *  ✔ Reason  : two separate binary searches on yes/no lines:
 *        first = first index with a[i] >= target   (lower bound)
 *        last  = (first index with a[i] > target) - 1  (upper bound - 1)
 *  ✔ Another way: classic search, but on a match keep going LEFT (for
 *    first) or RIGHT (for last) instead of stopping
 *
 *        a[i] >= 8 :  N  N  N  Y  Y  Y      first Y = 3
 *        a[i] >  8 :  N  N  N  N  N  Y      first Y = 5 → last = 4
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME        SPACE
 *   ───────────────────────────────  ──────────  ──────
 *   1. linear scan                   O(n)        O(1)
 *   2. find one, expand outwards     O(log n+k)  O(1)   (k = count)
 *   3. two binary searches  (best)   O(log n)    O(1)
 *   4. STL equal_range               O(log n)    O(1)
 */


/*
┌── Approach 3 ─────────────────────────────────────────────────────────────┐
│  Two binary searches (BEST) ->  on match, record and keep searching
│                                 left (first) or right (last)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int findBound(const vector<int>& a, int t, bool first) {
    int lo = 0, hi = a.size() - 1, ans = -1;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        if (a[mid] == t) {
            ans = mid;
            if (first) hi = mid - 1;        // look further left
            else lo = mid + 1;              // look further right
        } else if (a[mid] < t) lo = mid + 1;
        else hi = mid - 1;
    }
    return ans;
}

int main() {

    vector<int> a = {5, 7, 7, 8, 8, 10};
    cout << findBound(a, 8, true) << " " << findBound(a, 8, false) << endl;
    // 3 4
    cout << findBound(a, 6, true) << " " << findBound(a, 6, false) << endl;
    // -1 -1

    return 0;
}


/*
┌── Approach 4 ─────────────────────────────────────────────────────────────┐
│  STL equal_range ->  [lower_bound, upper_bound)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {

    vector<int> a = {5, 7, 7, 8, 8, 10};
    auto [lo, hi] = equal_range(a.begin(), a.end(), 8);
    if (lo == hi) cout << "-1 -1" << endl;
    else cout << lo - a.begin() << " " << (hi - a.begin()) - 1 << endl;
    // 3 4

    return 0;
}
