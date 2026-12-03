/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                           19.  MERGE INTERVALS                            ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Sort by start + merge       Source : LeetCode 56
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Merge all OVERLAPPING intervals and return the result
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        [[1,3], [2,6], [8,10], [15,18]]
 *
 *        0    2    4    6    8    10   12   14   16   18
 *        ├────┼────┼────┼────┼────┼────┼────┼────┼────┤
 *         [1───3]
 *            [2────────6]
 *                           [8───10]
 *                                          [15────18]
 *        ──────────────────────────────────────────────
 *         [1───────────6]   [8───10]       [15────18]   ← merged
 *
 *        Output : [[1,6], [8,10], [15,18]]
 *
 *  How to identify  (WHICH ARRAY TECHNIQUE?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal    : "intervals", "overlapping", "merge", meetings, ranges
 *  ✔ Technique : SORT by start. Now an interval can only overlap the
 *    LAST merged interval:
 *        start <= last.end → overlap → last.end = max(last.end, end)
 *        else              → new separate interval
 *
 *        sorted   last merged      action
 *        ──────   ─────────────    ──────────────────────
 *        [1,3]    -                push [1,3]
 *        [2,6]    [1,3]            2 <= 3 → extend to [1,6]
 *        [8,10]   [1,6]            8 > 6  → push [8,10]
 *        [15,18]  [8,10]           push [15,18]
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME          SPACE
 *   ───────────────────────────────  ────────────  ──────
 *   1. merge pairs until no change   O(n²)+        O(n)
 *   2. sort + one pass  (best)       O(n log n)    O(n)
 */


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Sort + merge (BEST) ->  compare with the last merged interval
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

vector<vector<int>> mergeIntervals(vector<vector<int>> v) {
    sort(v.begin(), v.end());
    vector<vector<int>> res;
    for (auto& iv : v) {
        if (!res.empty() && iv[0] <= res.back()[1])
            res.back()[1] = max(res.back()[1], iv[1]);      // overlap
        else
            res.push_back(iv);
    }
    return res;
}

int main() {

    for (auto& iv : mergeIntervals({{1, 3}, {2, 6}, {8, 10}, {15, 18}}))
        cout << "[" << iv[0] << "," << iv[1] << "] ";
    cout << endl;                           // [1,6] [8,10] [15,18]

    for (auto& iv : mergeIntervals({{1, 4}, {4, 5}, {0, 2}}))
        cout << "[" << iv[0] << "," << iv[1] << "] ";
    cout << endl;                           // [0,5]

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Related: insert a new interval ->  add before / merge / add after
│  ✔ Intervals are already sorted and non-overlapping → O(n)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {

    vector<vector<int>> v = {{1, 2}, {3, 5}, {6, 7}, {8, 10}, {12, 16}};
    vector<int> nw = {4, 8};
    vector<vector<int>> res;
    int i = 0, n = v.size();
    while (i < n && v[i][1] < nw[0]) res.push_back(v[i++]);     // before
    while (i < n && v[i][0] <= nw[1]) {                        // overlap
        nw[0] = min(nw[0], v[i][0]);
        nw[1] = max(nw[1], v[i][1]);
        i++;
    }
    res.push_back(nw);
    while (i < n) res.push_back(v[i++]);                        // after

    for (auto& iv : res) cout << "[" << iv[0] << "," << iv[1] << "] ";
    cout << endl;                           // [1,2] [3,10] [12,16]

    return 0;
}
