/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                            10.  ★ MAXIMUM GAP                             ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : buckets (pigeonhole) for O(n)  Source : LeetCode 164 (Hard)
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Return the maximum difference between two SUCCESSIVE elements in
 *    sorted order, in O(n) time. (0 if fewer than 2 elements)
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        [3, 6, 9, 1]   → 3     sorted 1 3 6 9 → gaps 2 3 3
 *        [10]           → 0
 *
 *  How to identify  (WHY BUCKETS?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "sorted order" + "must be linear time"
 *  ✔ Pigeonhole: n numbers between min and max have n - 1 gaps whose
 *    SUM is (max - min). So the biggest gap >= (max - min) / (n - 1).
 *  ✔ Make buckets of size  b = max(1, (max - min) / (n - 1)).
 *    A gap INSIDE one bucket is < b, so it can't be the answer (the
 *    answer is >= b). → the answer is always BETWEEN buckets:
 *        next bucket's min - previous non-empty bucket's max
 *    So each bucket only stores its min and max.
 *
 *        a = [1, 3, 6, 9]   min 1, max 9, n 4   b = 8/3 → 2
 *        bucket = (x - min) / b
 *
 *        bucket   range     values   min  max
 *        ──────   ───────   ──────   ───  ───
 *          0      1..2      1         1    1
 *          1      3..4      3         3    3
 *          2      5..6      6         6    6
 *          3      7..8      -
 *          4      9..10     9         9    9
 *
 *        gaps between non-empty buckets: 3-1=2, 6-3=3, 9-6=3 → 3 ✔
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME         SPACE
 *   ───────────────────────────────  ───────────  ──────
 *   1. sort + scan neighbours        O(n log n)   O(1)
 *   2. radix sort + scan             O(n · d)     O(n)
 *   3. bucket min / max  (best)      O(n)         O(n)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Sort + scan ->  simple, O(n log n)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int maximumGap(vector<int> a) {
    if (a.size() < 2) return 0;
    sort(a.begin(), a.end());
    int best = 0;
    for (int i = 1; i < (int)a.size(); i++) best = max(best, a[i] - a[i - 1]);
    return best;
}

int main() {

    cout << maximumGap({3, 6, 9, 1}) << " " << maximumGap({10}) << endl;  // 3 0

    return 0;
}


/*
┌── Approach 3 ─────────────────────────────────────────────────────────────┐
│  Buckets with min / max only (BEST) ->  answer is between buckets
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>
using namespace std;

int maximumGap(const vector<int>& a) {
    int n = a.size();
    if (n < 2) return 0;
    int mn = *min_element(a.begin(), a.end());
    int mx = *max_element(a.begin(), a.end());
    if (mn == mx) return 0;
    int b = max(1, (mx - mn) / (n - 1));    // bucket size
    int cnt = (mx - mn) / b + 1;
    vector<int> bmin(cnt, INT_MAX), bmax(cnt, INT_MIN);
    for (int x : a) {
        int id = (x - mn) / b;
        bmin[id] = min(bmin[id], x);
        bmax[id] = max(bmax[id], x);
    }
    int best = 0, prevMax = mn;
    for (int i = 0; i < cnt; i++) {
        if (bmin[i] == INT_MAX) continue;   // empty bucket
        best = max(best, bmin[i] - prevMax);
        prevMax = bmax[i];
    }
    return best;
}

int main() {

    cout << maximumGap({3, 6, 9, 1}) << " " << maximumGap({10}) << " "
         << maximumGap({1, 10000000}) << " " << maximumGap({1, 1, 1, 1})
         << endl;                           // 3 0 9999999 0

    return 0;
}
