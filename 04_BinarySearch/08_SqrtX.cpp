/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                    08.  SQRT(X)  (integer square root)                    ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Answer search (max x)       Source : LeetCode 69
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Return floor(sqrt(x)) without using sqrt() / pow()
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        x = 8   → 2      (2² = 4 <= 8 < 9 = 3²)
 *        x = 16  → 4
 *
 *  How to identify  (WHY BINARY SEARCH?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "largest integer such that ...", no array given
 *  ✔ Reason  : condition m * m <= x is
 *        YES YES YES ... YES NO NO NO   as m grows (monotonic)
 *    → find the LAST YES = binary search on the answer (max version)
 *  ⚠ m * m overflows int for big x → use long long
 *
 *        x = 8
 *        m       :  0  1  2  3  4  5  6  7  8
 *        m² <= 8 :  Y  Y  Y  N  N  N  N  N  N
 *                         ▲ last YES = 2
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME          SPACE
 *   ───────────────────────────────  ────────────  ──────
 *   1. try m = 0, 1, 2, ...          O(sqrt x)     O(1)
 *   2. binary search on m  (best)    O(log x)      O(1)
 *   3. Newton's method               O(log x)      O(1)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Linear ->  increase m while (m+1)² <= x
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
using namespace std;

int main() {

    long long x = 8, m = 0;
    while ((m + 1) * (m + 1) <= x) m++;
    cout << m << endl;                      // 2

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Binary search (BEST) ->  last m with m * m <= x, mid rounded up
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
using namespace std;

int mySqrt(int x) {
    long long lo = 0, hi = x;
    while (lo < hi) {
        long long mid = lo + (hi - lo + 1) / 2;
        if (mid * mid <= x) lo = mid;
        else hi = mid - 1;
    }
    return lo;
}

int main() {

    cout << mySqrt(8) << " " << mySqrt(16) << " " << mySqrt(0) << " "
         << mySqrt(2147483647) << endl;     // 2 4 0 46340

    return 0;
}


/*
┌── Approach 3 ─────────────────────────────────────────────────────────────┐
│  Newton's method ->  r = (r + x / r) / 2 until r * r <= x
│  ✔ Converges very fast (good to know, binary search is enough)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
using namespace std;

int main() {

    long long x = 2147483647, r = x;
    while (r * r > x) r = (r + x / r) / 2;
    cout << r << endl;                      // 46340

    return 0;
}
