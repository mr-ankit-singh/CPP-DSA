/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                           17.  ★ REVERSE PAIRS                            ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : count across halves during merge sort  Source : LC 493 (Hard)
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Count pairs i < j with nums[i] > 2 × nums[j]
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        [1, 3, 2, 3, 1]   → 2     (3,1) at (1,4) and (3,4)
 *        [2, 4, 3, 5, 1]   → 3     (4,1) (3,1) (5,1)
 *
 *  How to identify  (WHY MERGE SORT?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "count pairs i < j" with a condition on the VALUES
 *    (same family as count inversions, 01_Array/26)
 *  ✔ Reason  : merge sort splits into left L and right R. Every pair
 *    is either inside L, inside R (counted recursively), or crosses
 *    (i in L, j in R) — and i < j holds automatically for those!
 *    Both halves are SORTED at merge time → count crossing pairs with
 *    two pointers in O(n), then merge normally.
 *
 *        L = [1 3 3]   R = [1 2]      (two sorted halves, example)
 *
 *        for each x in L, move p in R while R[p] × 2 < x:
 *        x   pointer p stops at        pairs added (p)
 *        ─   ──────────────────────    ───────────────
 *        1   p=0 (1×2=2 not < 1)          0
 *        3   p=1 (1×2=2 < 3, 2×2=4 no)    1
 *        3   p=1                          1      → 2 crossing pairs
 *
 *        p never moves back because L is sorted → O(n) per level
 *
 *  ⚠ 2 × nums[j] overflows int (nums up to 2³¹-1) → use long long
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME         SPACE
 *   ───────────────────────────────  ───────────  ──────
 *   1. every pair                    O(n²)        O(1)
 *   2. merge sort + count  (best)    O(n log n)   O(n)
 *   (Fenwick tree on compressed values also works)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Brute force ->  check all pairs
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int reversePairs(const vector<int>& a) {
    int cnt = 0;
    for (int i = 0; i < (int)a.size(); i++)
        for (int j = i + 1; j < (int)a.size(); j++)
            if ((long long)a[i] > 2LL * a[j]) cnt++;
    return cnt;
}

int main() {

    cout << reversePairs({1, 3, 2, 3, 1}) << " "
         << reversePairs({2, 4, 3, 5, 1})
         << endl;                           // 2 3

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Merge sort (BEST) ->  count crossing pairs, then merge
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>
using namespace std;

long long sortCount(vector<int>& a, int lo, int hi) {
    if (lo >= hi) return 0;
    int mid = lo + (hi - lo) / 2;
    long long cnt = sortCount(a, lo, mid) + sortCount(a, mid + 1, hi);
    int p = mid + 1;
    for (int i = lo; i <= mid; i++) {       // both halves sorted
        while (p <= hi && (long long)a[i] > 2LL * a[p]) p++;
        cnt += p - (mid + 1);
    }
    inplace_merge(a.begin() + lo, a.begin() + mid + 1, a.begin() + hi + 1);
    return cnt;
}

int reversePairs(vector<int> a) { return sortCount(a, 0, a.size() - 1); }

int main() {

    cout << reversePairs({1, 3, 2, 3, 1}) << " "
         << reversePairs({2, 4, 3, 5, 1})
         << " " << reversePairs({INT_MAX, INT_MAX, INT_MAX}) << endl;  // 2 3 0

    return 0;
}
