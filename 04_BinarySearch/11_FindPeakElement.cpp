/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                          11.  FIND PEAK ELEMENT                           ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Go uphill                   Source : LeetCode 162
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ A peak is bigger than its neighbours (a[-1] = a[n] = -infinity).
 *    Neighbours are never equal. Return the index of ANY peak in
 *    O(log n).
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        [1, 2, 1, 3, 5, 6, 4]   → 1 or 5  (2 and 6 are peaks)
 *
 *          6 │                ●       ◄ peak (index 5)
 *          5 │             ●
 *          4 │                   ●
 *          3 │          ●
 *          2 │    ●                   ◄ peak (index 1)
 *          1 │ ●     ●
 *            └──────────────────────
 *              0  1  2  3  4  5  6
 *
 *  How to identify  (WHY BINARY SEARCH?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "peak", "any local maximum", O(log n) on an UNSORTED
 *    array
 *  ✔ Reason  : look at mid and mid+1:
 *        a[mid] < a[mid+1] → we are going UPHILL to the right. The
 *                            right side MUST contain a peak (it rises,
 *                            then either falls or hits -inf at the end)
 *                            → lo = mid + 1
 *        else              → downhill → a peak is at mid or left
 *                            → hi = mid
 *  ✔ Lesson: binary search only needs a way to throw away HALF; the
 *    array doesn't need to be sorted
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME        SPACE
 *   ───────────────────────────────  ──────────  ──────
 *   1. linear: first a[i] > a[i+1]   O(n)        O(1)
 *   2. binary search uphill          O(log n)    O(1)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Linear ->  the first i that is bigger than the next is a peak
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {

    vector<int> a = {1, 2, 1, 3, 5, 6, 4};
    int n = a.size(), ans = n - 1;
    for (int i = 0; i + 1 < n; i++)
        if (a[i] > a[i + 1]) { ans = i; break; }
    cout << ans << endl;                    // 1

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Binary search (BEST) ->  a[mid] < a[mid+1] ? go right : go left
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int findPeak(const vector<int>& a) {
    int lo = 0, hi = a.size() - 1;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (a[mid] < a[mid + 1]) lo = mid + 1;      // uphill
        else hi = mid;
    }
    return lo;
}

int main() {

    cout << findPeak({1, 2, 1, 3, 5, 6, 4}) << endl;    // 5
    cout << findPeak({1, 2, 3, 1}) << endl;             // 2
    cout << findPeak({5, 4, 3}) << endl;                // 0

    return 0;
}
