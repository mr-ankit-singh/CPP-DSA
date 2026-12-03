/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                     19.  KTH MISSING POSITIVE NUMBER                      ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Missing count at an index   Source : LeetCode 1539
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Strictly increasing array of positive integers. Return the kth
 *    positive integer that is MISSING from it.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        arr = [2, 3, 4, 7, 11],  k = 5
 *
 *        1 2 3 4 5 6 7 8 9 10 11 12 ...
 *        ✘ ● ● ● ✘ ✘ ● ✘ ✘ ✘  ●  ✘
 *        missing: 1, 5, 6, 8, 9, ...      5th missing = 9
 *
 *  How to identify  (WHY BINARY SEARCH?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : sorted + "kth missing" + O(log n) possible
 *  ✔ Key fact: numbers missing BEFORE arr[i] = arr[i] - (i + 1)
 *    (if nothing were missing, arr[i] would be i + 1)
 *
 *        i        :  0  1  2  3   4
 *        arr[i]   :  2  3  4  7  11
 *        missing  :  1  1  1  3   6      ← increasing → binary search!
 *
 *  ✔ Find the first index lo with missing(lo) >= k. Then the answer is
 *    k + lo   (k missing numbers + lo real numbers before it)
 *        first missing >= 5 is index 4 → answer = 5 + 4 = 9 ✔
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME          SPACE
 *   ───────────────────────────────  ────────────  ──────
 *   1. walk numbers 1, 2, 3, ...     O(n + k)      O(1)
 *   2. binary search on missing      O(log n)      O(1)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Walk ->  every array number <= k pushes the answer one step
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {

    vector<int> arr = {2, 3, 4, 7, 11};
    int k = 5;
    for (int x : arr)
        if (x <= k) k++;                    // x is not missing → skip it
        else break;
    cout << k << endl;                      // 9

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Binary search (BEST) ->  first i with arr[i] - (i+1) >= k
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int findKthPositive(const vector<int>& a, int k) {
    int lo = 0, hi = a.size();
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (a[mid] - (mid + 1) >= k) hi = mid;
        else lo = mid + 1;
    }
    return k + lo;
}

int main() {

    cout << findKthPositive({2, 3, 4, 7, 11}, 5) << endl;   // 9
    cout << findKthPositive({1, 2, 3, 4}, 2) << endl;       // 6

    return 0;
}
