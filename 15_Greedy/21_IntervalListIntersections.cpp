/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                     21.  INTERVAL LIST INTERSECTIONS                      ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : two pointers, drop the one that ends first  Source : LC 986
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Two lists of closed intervals, each sorted and disjoint. Return
 *    all intersections.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        A = [[0,2],[5,10],[13,23],[24,25]]
 *        B = [[1,5],[8,12],[15,24],[25,26]]
 *        → [[1,2],[5,5],[8,10],[15,23],[24,24],[25,25]]
 *
 *  How to identify  (WHY TWO POINTERS?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : two SORTED lists of intervals → like merging two sorted
 *    arrays
 *  ✔ Reason  :
 *        common part of a and b = [max(starts), min(ends)]
 *        it exists if  max(starts) <= min(ends)
 *    Then move the pointer of the interval that ENDS FIRST — it can't
 *    meet anything else in the other list (later ones start later).
 *
 *        x:  0 1 2 3 4 5 6 7 8 9 10 11 12
 *        A:  [===]       [===========]
 *        B:    [=======]       [==========]
 *        ∩:    [=]     █       [=====]
 *             [1,2]  [5,5]     [8,10]
 *
 *        i  j   A[i]     B[j]     common          move
 *        ─  ─   ──────   ──────   ─────────────   ────────────────
 *        0  0   [0,2]    [1,5]    [1,2]           i (A ends at 2)
 *        1  0   [5,10]   [1,5]    [5,5]           j (B ends at 5)
 *        1  1   [5,10]   [8,12]   [8,10]          i
 *        2  1   [13,23]  [8,12]   none (13 > 12)  j
 *        2  2   [13,23]  [15,24]  [15,23]         i ... and so on
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME         SPACE
 *   ───────────────────────────────  ───────────  ──────
 *   1. every pair                    O(m × n)     O(1)
 *   2. two pointers  (best)          O(m + n)     O(1)
 */


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Two pointers (BEST) ->  intersect, then advance the earlier end
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

vector<vector<int>> intervalIntersection(const vector<vector<int>>& A,
                                         const vector<vector<int>>& B) {
    vector<vector<int>> res;
    int i = 0, j = 0;
    while (i < (int)A.size() && j < (int)B.size()) {
        int lo = max(A[i][0], B[j][0]);
        int hi = min(A[i][1], B[j][1]);
        if (lo <= hi) res.push_back({lo, hi});
        if (A[i][1] < B[j][1]) i++; else j++;
    }
    return res;
}

int main() {

    auto r = intervalIntersection({{0, 2}, {5, 10}, {13, 23}, {24, 25}},
                                  {{1, 5}, {8, 12}, {15, 24}, {25, 26}});
    for (auto& x : r) cout << "[" << x[0] << "," << x[1] << "] ";
    cout << endl;   // [1,2] [5,5] [8,10] [15,23] [24,24] [25,25]

    return 0;
}
