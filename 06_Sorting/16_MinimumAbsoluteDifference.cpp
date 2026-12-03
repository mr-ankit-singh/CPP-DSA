/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                     16.  MINIMUM ABSOLUTE DIFFERENCE                      ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : after sorting only NEIGHBOURS matter  Source : LC 1200
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Distinct integers. Return all pairs [a, b] (a < b) with the
 *    minimum absolute difference, in ascending order.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        [4, 2, 1, 3]                     → [[1,2],[2,3],[3,4]]
 *        [3, 8, -10, 23, 19, -4, -14, 27] → [[-14,-10],[19,23],[23,27]]
 *
 *  How to identify  (WHY SORT?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "closest pair", "minimum difference"
 *  ✔ Reason  : in sorted order, any non-neighbour pair a[i], a[j]
 *    (j > i + 1) has a[j] - a[i] >= a[i+1] - a[i]. So the minimum is
 *    always between NEIGHBOURS → n - 1 candidates, not n².
 *
 *        sorted:  -14  -10  -4   3   8   19   23   27
 *        diffs :     4    6   7   5   11    4    4
 *        min = 4 → pairs (-14,-10), (19,23), (23,27) ✔
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME         SPACE
 *   ───────────────────────────────  ───────────  ──────
 *   1. every pair                    O(n²)        O(1)
 *   2. sort + neighbours  (best)     O(n log n)   O(1)
 */


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Sort + one pass for the min, collect the pairs
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>
using namespace std;

vector<vector<int>> minimumAbsDifference(vector<int> a) {
    sort(a.begin(), a.end());
    int best = INT_MAX;
    for (int i = 1; i < (int)a.size(); i++) best = min(best, a[i] - a[i - 1]);
    vector<vector<int>> res;
    for (int i = 1; i < (int)a.size(); i++)
        if (a[i] - a[i - 1] == best) res.push_back({a[i - 1], a[i]});
    return res;
}

int main() {

    for (auto& p : minimumAbsDifference({3, 8, -10, 23, 19, -4, -14, 27}))
        cout << "[" << p[0] << "," << p[1] << "] ";
    cout << endl;                           // [-14,-10] [19,23] [23,27]

    return 0;
}
