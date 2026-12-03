/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                      13.  MAXIMUM SUBARRAY  (Kadane)                      ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Kadane                      Source : LeetCode 53
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Find the contiguous subarray with the LARGEST sum, return the sum
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        [-2, 1, -3, 4, -1, 2, 1, -5, 4]
 *                     └──────────┘
 *                     4 - 1 + 2 + 1 = 6   → Output : 6
 *
 *  How to identify  (WHICH ARRAY TECHNIQUE?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal    : "maximum sum", "contiguous subarray"
 *  ✔ Brute     : all subarrays O(n²) (or O(n³))
 *  ✔ Technique : KADANE. At index i, the best subarray ending at i is
 *    either a[i] alone, or (best ending at i-1) + a[i]. If the sum so
 *    far is NEGATIVE, it can only drag us down → start fresh.
 *  ✔ Why not sliding window? Values can be negative → a window does
 *    not grow / shrink in a predictable way
 *
 *        i      :   0    1    2    3    4    5    6    7    8
 *        a[i]   :  -2    1   -3    4   -1    2    1   -5    4
 *        cur    :  -2    1   -2    4    3    5    6    1    5
 *                        ▲         ▲ restart (-2+4 < 4)
 *        best   :  -2    1    1    4    4    5    6    6    6
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME          SPACE
 *   ───────────────────────────────  ────────────  ──────
 *   1. all subarrays (running sum)   O(n²)         O(1)
 *   2. divide and conquer            O(n log n)    O(log n)
 *   3. Kadane  (best)                O(n)          O(1)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Brute force ->  fix start i, extend end j with a running sum
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <climits>
#include <algorithm>
using namespace std;

int main() {

    vector<int> a = {-2, 1, -3, 4, -1, 2, 1, -5, 4};
    int best = INT_MIN;
    for (int i = 0; i < (int)a.size(); i++) {
        int sum = 0;
        for (int j = i; j < (int)a.size(); j++) {
            sum += a[j];
            best = max(best, sum);
        }
    }
    cout << best << endl;                   // 6

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Divide and conquer ->  best is in left half, right half, or crosses
│                         the middle
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <climits>
#include <algorithm>
using namespace std;

int solve(const vector<int>& a, int l, int r) {
    if (l == r) return a[l];
    int m = (l + r) / 2;
    int leftBest = INT_MIN, rightBest = INT_MIN, s = 0;
    for (int i = m; i >= l; i--) {
        s += a[i];
        leftBest = max(leftBest, s);
    }
    s = 0;
    for (int i = m + 1; i <= r; i++) {
        s += a[i];
        rightBest = max(rightBest, s);
    }
    return max({solve(a, l, m), solve(a, m + 1, r), leftBest + rightBest});
}

int main() {

    vector<int> a = {-2, 1, -3, 4, -1, 2, 1, -5, 4};
    cout << solve(a, 0, a.size() - 1) << endl;      // 6

    return 0;
}


/*
┌── Approach 3 ─────────────────────────────────────────────────────────────┐
│  Kadane (BEST) ->  also track where the best subarray starts / ends
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {

    vector<int> a = {-2, 1, -3, 4, -1, 2, 1, -5, 4};
    int cur = a[0], best = a[0], start = 0, bs = 0, be = 0;
    for (int i = 1; i < (int)a.size(); i++) {
        if (cur + a[i] < a[i]) { cur = a[i]; start = i; }   // restart
        else cur += a[i];
        if (cur > best) { best = cur; bs = start; be = i; }
    }
    cout << best << " from " << bs << " to " << be << endl;  // 6 from 3 to 6

    vector<int> neg = {-3, -1, -2};          // all negative
    int c = neg[0], b = neg[0];
    for (int i = 1; i < 3; i++) { c = max(neg[i], c + neg[i]); b = max(b, c); }
    cout << b << endl;                      // -1

    return 0;
}
