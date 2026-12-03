/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                   12.  SINGLE ELEMENT IN A SORTED ARRAY                   ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Index parity                Source : LeetCode 540
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Sorted array where every element appears TWICE except one. Find
 *    the single one in O(log n) time, O(1) space.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        [1, 1, 2, 3, 3, 4, 4, 8, 8]   → 2
 *
 *        index :  0  1  2  3  4  5  6  7  8
 *        value :  1  1  2  3  3  4  4  8  8
 *                 └──┘  ▲  └──┘  └──┘  └──┘
 *              pair at  │  pairs now start at ODD indexes
 *              (even,odd) single
 *
 *  How to identify  (WHY BINARY SEARCH?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : sorted + pairs + O(log n)
 *  ✔ Reason  : BEFORE the single element, each pair starts at an EVEN
 *    index (a[0]=a[1], a[2]=a[3] ...). AFTER it, pairs start at ODD
 *    indexes. So for an even mid:
 *        a[mid] == a[mid+1] → pairs still normal → single is RIGHT
 *        else               → single is mid or LEFT
 *  ✔ XOR of all elements also works but is O(n)
 *
 *        lo=0 hi=8 mid=4 (even): a[4]=3, a[5]=4 differ → hi = 4
 *        lo=0 hi=4 mid=2 (even): a[2]=2, a[3]=3 differ → hi = 2
 *        lo=0 hi=2 mid=1 → make even: mid=0: a[0]=a[1] → lo = 2
 *        lo=2 hi=2 → answer a[2] = 2 ✔
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME        SPACE
 *   ───────────────────────────────  ──────────  ──────
 *   1. XOR everything                O(n)        O(1)
 *   2. binary search on parity       O(log n)    O(1)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  XOR ->  x ^ x = 0, so pairs cancel and the single remains
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {

    vector<int> a = {1, 1, 2, 3, 3, 4, 4, 8, 8};
    int x = 0;
    for (int v : a) x ^= v;
    cout << x << endl;                      // 2

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Binary search (BEST) ->  make mid even; a[mid]==a[mid+1] → go right
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int singleNonDuplicate(const vector<int>& a) {
    int lo = 0, hi = a.size() - 1;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (mid % 2 == 1) mid--;            // pair starts at even
        if (a[mid] == a[mid + 1]) lo = mid + 2;
        else hi = mid;
    }
    return a[lo];
}

int main() {

    cout << singleNonDuplicate({1, 1, 2, 3, 3, 4, 4, 8, 8}) << endl;   // 2
    cout << singleNonDuplicate({3, 3, 7, 7, 10, 11, 11}) << endl;      // 10
    cout << singleNonDuplicate({5}) << endl;                           // 5

    return 0;
}
