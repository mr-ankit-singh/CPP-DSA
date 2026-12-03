/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                           07.  FIND PIVOT INDEX                           ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : left sum vs (total - left - a[i])  Source : LeetCode 724
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Leftmost index i where sum of elements to its LEFT equals sum to
 *    its RIGHT (a[i] itself excluded). -1 if none.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        [1, 7, 3, 6, 5, 6]   → 3     left 1+7+3 = 11, right 5+6 = 11
 *        [1, 2, 3]            → -1
 *        [2, 1, -1]           → 0     left 0, right 1 + (-1) = 0
 *
 *  How to identify  (WHY TOTAL - LEFT?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "balance point", "left sum equals right sum"
 *  ✔ Reason  : right sum = total - left - a[i]. Keep a running left
 *    sum → one pass, O(1) memory (no prefix array needed).
 *
 *        total = 28
 *
 *        i  a[i]  left  right = 28 - left - a[i]   equal?
 *        ─  ────  ────  ──────────────────────────  ──────
 *        0   1      0   27                          no
 *        1   7      1   20                          no
 *        2   3      8   17                          no
 *        3   6     11   11                          YES → 3
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME      SPACE
 *   ───────────────────────────────  ────────  ──────
 *   1. sum both sides for each i     O(n²)     O(1)
 *   2. total + running left (best)   O(n)      O(1)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Brute force ->  recompute both sums for every index
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int pivotIndex(const vector<int>& a) {
    int n = a.size();
    for (int i = 0; i < n; i++) {
        int L = 0, R = 0;
        for (int j = 0; j < i; j++) L += a[j];
        for (int j = i + 1; j < n; j++) R += a[j];
        if (L == R) return i;
    }
    return -1;
}

int main() {

    cout << pivotIndex({1, 7, 3, 6, 5, 6}) << " " << pivotIndex({1, 2, 3})
         << " " << pivotIndex({2, 1, -1}) << endl;     // 3 -1 0

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Total + running left (BEST)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <numeric>
using namespace std;

int pivotIndex(const vector<int>& a) {
    int total = accumulate(a.begin(), a.end(), 0), left = 0;
    for (int i = 0; i < (int)a.size(); i++) {
        if (left == total - left - a[i]) return i;
        left += a[i];
    }
    return -1;
}

int main() {

    cout << pivotIndex({1, 7, 3, 6, 5, 6}) << " " << pivotIndex({1, 2, 3})
         << " " << pivotIndex({2, 1, -1}) << endl;     // 3 -1 0

    return 0;
}
