/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                      BINARY SEARCH  —  INTRODUCTION                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  What is binary search?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Search in a SORTED range by checking the MIDDLE and throwing away
 *    the half that can't contain the answer. Repeat.
 *  ✔ Each step halves the range → O(log n)
 *        n = 1,000,000  →  only ~20 steps
 *  ✔ Real life: guessing a number 1..100 with "higher / lower" hints,
 *    finding a word in a dictionary
 *
 *  Picture  (find 23 in a sorted array)
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        index:  0   1   2   3   4   5   6   7   8   9
 *        a    :  2   5   8  12  16  23  38  56  72  91
 *
 *        step 1  lo=0 hi=9  mid=4  a[4]=16 < 23 → go RIGHT (lo = 5)
 *                [2   5   8  12  16] 23  38  56  72  91
 *                 └──── thrown away ┘
 *        step 2  lo=5 hi=9  mid=7  a[7]=56 > 23 → go LEFT  (hi = 6)
 *                                  23  38 [56  72  91]
 *        step 3  lo=5 hi=6  mid=5  a[5]=23 == 23 → FOUND at 5 ✔
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  THE CODE  (closed interval [lo, hi])                                ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        int lo = 0, hi = n - 1;
 *        while (lo <= hi) {
 *            int mid = lo + (hi - lo) / 2;     ◄ no overflow
 *            if (a[mid] == target) return mid;
 *            if (a[mid] < target) lo = mid + 1;
 *            else                 hi = mid - 1;
 *        }
 *        return -1;                            // not found
 *
 *  ⚠ mid = (lo + hi) / 2 can OVERFLOW when lo + hi > INT_MAX
 *    → use lo + (hi - lo) / 2
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  TWO LOOP STYLES  (pick one and stick to it)                         ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   STYLE              LOOP           UPDATE                 ENDS WITH
 *   ─────────────────  ─────────────  ─────────────────────  ──────────
 *   closed [lo, hi]    lo <= hi       lo = mid+1 / hi = mid-1 lo > hi
 *   half-open [lo,hi)  lo < hi        lo = mid+1 / hi = mid   lo == hi
 *
 *  ✔ Closed style: best for "find exact target"
 *  ✔ Half-open style: best for "first index where condition is true"
 *    (lower bound, binary search on answer) → answer = lo at the end
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  THE REAL IDEA  —  a monotonic YES / NO line                         ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Binary search works whenever a condition goes
 *        NO NO NO NO YES YES YES     (or the other way)
 *    and you want the FIRST YES (or the last NO). The array doesn't
 *    even need to exist (binary search on the answer, file 03).
 *
 *        a        :  1   3   3   5   8   9
 *        a[i] >= 4:  N   N   N   Y   Y   Y
 *                                ▲ first YES = lower_bound(4) = 3
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   4)  WHERE TO USE / WHERE NOT                                            ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   USE WHEN                               DON'T, USE INSTEAD
 *   ─────────────────────────────────────  ───────────────────────────
 *   sorted array / sorted rows             unsorted data, one search
 *                                          → linear scan O(n)
 *   "first / last position", bounds        many lookups on unsorted
 *                                          → hash set
 *   rotated / bitonic / peak arrays        data changes often → set
 *   min / max answer with a yes/no check   (balanced BST)
 *   (speed, capacity, days, distance)
 *
 *  ⚠ Sorting just to search ONCE costs O(n log n) > O(n) linear scan
 */


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Classic binary search ->  closed interval, returns index or -1
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int binarySearch(const vector<int>& a, int target) {
    int lo = 0, hi = a.size() - 1;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        if (a[mid] == target) return mid;
        if (a[mid] < target) lo = mid + 1;
        else hi = mid - 1;
    }
    return -1;
}

int main() {

    vector<int> a = {2, 5, 8, 12, 16, 23, 38, 56, 72, 91};
    cout << binarySearch(a, 23) << endl;    // 5
    cout << binarySearch(a, 7) << endl;     // -1

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Print every step ->  watch the range shrink
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {

    vector<int> a = {2, 5, 8, 12, 16, 23, 38, 56, 72, 91};
    int target = 23, lo = 0, hi = a.size() - 1, step = 1;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        cout << "step " << step++ << ": lo=" << lo << " hi=" << hi
             << " mid=" << mid << " a[mid]=" << a[mid] << endl;
        if (a[mid] == target) break;
        if (a[mid] < target) lo = mid + 1; else hi = mid - 1;
    }
    // step 1: lo=0 hi=9 mid=4 a[mid]=16
    // step 2: lo=5 hi=9 mid=7 a[mid]=56
    // step 3: lo=5 hi=6 mid=5 a[mid]=23

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Recursive version ->  same idea, O(log n) stack
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int bs(const vector<int>& a, int lo, int hi, int t) {
    if (lo > hi) return -1;
    int mid = lo + (hi - lo) / 2;
    if (a[mid] == t) return mid;
    return a[mid] < t ? bs(a, mid + 1, hi, t) : bs(a, lo, mid - 1, t);
}

int main() {

    vector<int> a = {1, 3, 5, 7, 9, 11};
    cout << bs(a, 0, a.size() - 1, 9) << endl;      // 4

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  First YES on a monotonic line ->  half-open style, answer = lo
│  ✔ Here: first index with a[i] >= x (that is lower_bound)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int firstAtLeast(const vector<int>& a, int x) {
    int lo = 0, hi = a.size();              // [lo, hi)
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (a[mid] >= x) hi = mid;          // YES → answer is mid or left
        else lo = mid + 1;                  // NO  → answer is right
    }
    return lo;                              // n if no YES
}

int main() {

    vector<int> a = {1, 3, 3, 5, 8, 9};
    cout << firstAtLeast(a, 4) << endl;     // 3
    cout << firstAtLeast(a, 3) << endl;     // 1
    cout << firstAtLeast(a, 10) << endl;    // 6

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Why log n matters ->  steps for linear vs binary search
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <cmath>
using namespace std;

int main() {

    for (long long n : {100LL, 1000000LL, 1000000000LL}) {
        int bin = (int)ceil(log2((double)n + 1));
        cout << "n = " << n << "  linear: " << n << "  binary: " << bin
             << endl;
    }
    // n = 100  linear: 100  binary: 7
    // n = 1000000  linear: 1000000  binary: 20
    // n = 1000000000  linear: 1000000000  binary: 30

    return 0;
}
