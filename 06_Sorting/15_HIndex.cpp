/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                               15.  H-INDEX                                ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : sort descending / counting buckets  Source : LeetCode 274
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ citations[i] = citations of paper i. The h-index is the largest h
 *    such that at least h papers have >= h citations each.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        [3, 0, 6, 1, 5]   → 3    (papers with 3, 6, 5 citations)
 *        [1, 3, 1]         → 1
 *
 *  How to identify  (WHY SORT?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "at least h items with value >= h"
 *  ✔ Reason  : sort DESCENDING. Paper at position i (0-based) is the
 *    (i+1)-th best. While c[i] >= i + 1, there are i + 1 papers with
 *    at least i + 1 citations → h = i + 1.
 *
 *        sorted desc:  6   5   3   1   0
 *        position+1 :  1   2   3   4   5
 *        c >= pos+1 :  ✔   ✔   ✔   ✘          → h = 3
 *
 *        citations
 *          6 █
 *          5 █ █
 *          4 █ █             the h-index is the side of the biggest
 *          3 █ █ █           square that fits under the bars
 *          2 █ █ █           (3 × 3 here)
 *          1 █ █ █ █
 *            ─────────
 *
 *  ✔ O(n) way: h can't exceed n. Bucket counts: cnt[min(c, n)]++.
 *    Walk h from n down, adding papers with >= h citations; the first
 *    h where total >= h is the answer.
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME         SPACE
 *   ───────────────────────────────  ───────────  ──────
 *   1. sort descending + scan        O(n log n)   O(1)
 *   2. counting buckets  (best)      O(n)         O(n)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Sort descending ->  last position with c[i] >= i + 1
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int hIndex(vector<int> c) {
    sort(c.rbegin(), c.rend());
    int h = 0;
    while (h < (int)c.size() && c[h] >= h + 1) h++;
    return h;
}

int main() {

    cout << hIndex({3, 0, 6, 1, 5}) << " " << hIndex({1, 3, 1}) << endl;  // 3 1

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Counting buckets (BEST) ->  cap citations at n
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int hIndex(const vector<int>& c) {
    int n = c.size();
    vector<int> cnt(n + 1, 0);
    for (int x : c) cnt[min(x, n)]++;
    int papers = 0;                         // papers with >= h citations
    for (int h = n; h >= 0; h--) {
        papers += cnt[h];
        if (papers >= h) return h;
    }
    return 0;
}

int main() {

    cout << hIndex({3, 0, 6, 1, 5}) << " " << hIndex({1, 3, 1}) << " "
         << hIndex({0}) << " " << hIndex({100}) << endl;   // 3 1 0 1

    return 0;
}
