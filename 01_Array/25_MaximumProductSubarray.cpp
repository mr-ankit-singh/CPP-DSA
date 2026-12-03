/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                       25.  MAXIMUM PRODUCT SUBARRAY                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Kadane with max AND min     Source : LeetCode 152
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Find the contiguous subarray with the LARGEST product
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        [2, 3, -2, 4]        → 6     ([2, 3])
 *        [-2, 3, -4]          → 24    (whole array: two negatives)
 *
 *  How to identify  (WHICH ARRAY TECHNIQUE?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal    : "maximum product", "contiguous"
 *  ✔ Why plain Kadane fails: a NEGATIVE number turns the smallest
 *    product into the biggest (-12 × -2 = 24)
 *  ✔ Technique : keep BOTH the max and the min product ending here.
 *        new max = max(x, x × oldMax, x × oldMin)
 *        new min = min(x, x × oldMax, x × oldMin)
 *  ✔ A zero resets both (x alone wins)
 *
 *        [-2, 3, -4]
 *
 *        x     maxHere            minHere            best
 *        ──    ───────────────    ───────────────    ────
 *        -2    -2                 -2                 -2
 *         3    max(3,-6,-6)=3     min(3,-6,-6)=-6     3
 *        -4    max(-4,-12,24)=24  min(-4,-12,24)=-12  24 ✔
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME      SPACE
 *   ───────────────────────────────  ────────  ──────
 *   1. all subarrays                 O(n²)     O(1)
 *   2. Kadane with max + min  (best) O(n)      O(1)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Brute force ->  every start, running product
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <climits>
#include <algorithm>
using namespace std;

int main() {

    vector<int> a = {2, 3, -2, 4};
    long long best = LLONG_MIN;
    for (int i = 0; i < (int)a.size(); i++) {
        long long p = 1;
        for (int j = i; j < (int)a.size(); j++) {
            p *= a[j];
            best = max(best, p);
        }
    }
    cout << best << endl;                   // 6

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Kadane with max and min (BEST) ->  track both, swap on negatives
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int maxProduct(const vector<int>& a) {
    int mx = a[0], mn = a[0], best = a[0];
    for (int i = 1; i < (int)a.size(); i++) {
        int x = a[i];
        if (x < 0) swap(mx, mn);            // negative flips them
        mx = max(x, mx * x);
        mn = min(x, mn * x);
        best = max(best, mx);
    }
    return best;
}

int main() {

    cout << maxProduct({2, 3, -2, 4}) << endl;      // 6
    cout << maxProduct({-2, 3, -4}) << endl;        // 24
    cout << maxProduct({-2, 0, -1}) << endl;        // 0

    return 0;
}
