/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                          18.  ★ INSERT INTERVAL                           ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : three phases — before / overlap / after  Source : LC 57
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ intervals are sorted by start and do NOT overlap. Insert newI and
 *    merge where needed. Keep the result sorted and non-overlapping.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        [[1,3],[6,9]],  new [2,5]                  → [[1,5],[6,9]]
 *        [[1,2],[3,5],[6,7],[8,10],[12,16]], [4,8]  → [[1,2],[3,10],[12,16]]
 *
 *  How to identify  (WHY 3 PHASES?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "insert into sorted intervals"
 *  ✔ Reason  : because the list is sorted, intervals fall into 3 runs:
 *        1. end < new.start        → fully BEFORE, copy
 *        2. start <= new.end       → OVERLAP, grow new:
 *              new = [min(starts), max(ends)]
 *        3. the rest               → fully AFTER, copy
 *
 *        x:  1  2  3  4  5  6  7  8  9  10    12    16
 *            [==]                                       [1,2]   before
 *                  [=====]                              [3,5]   ┐
 *                           [==]                        [6,7]   │ overlap
 *                                 [======]              [8,10]  ┘
 *                     [===============]                 new [4,8]
 *                                             [========] [12,16] after
 *
 *        merged overlap = [min(3,4), max(10,8)] = [3,10]
 *        result: [1,2] [3,10] [12,16] ✔
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME         SPACE
 *   ───────────────────────────────  ───────────  ──────
 *   1. append + sort + merge         O(n log n)   O(n)
 *   2. three linear phases (best)    O(n)         O(n)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Append, sort, merge ->  reuse the merge-intervals template
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

vector<vector<int>> insert(vector<vector<int>> v, vector<int> ni) {
    v.push_back(ni);
    sort(v.begin(), v.end());
    vector<vector<int>> res;
    for (auto& x : v) {
        if (!res.empty() && x[0] <= res.back()[1])
            res.back()[1] = max(res.back()[1], x[1]);
        else res.push_back(x);
    }
    return res;
}

int main() {

    for (auto& x : insert({{1, 3}, {6, 9}}, {2, 5}))
        cout << "[" << x[0] << "," << x[1] << "] ";
    cout << endl;                           // [1,5] [6,9]

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Three phases (BEST) ->  before, merge overlaps, after
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

vector<vector<int>> insert(const vector<vector<int>>& v, vector<int> ni) {
    vector<vector<int>> res;
    int i = 0, n = v.size();
    while (i < n && v[i][1] < ni[0]) res.push_back(v[i++]);    // before
    while (i < n && v[i][0] <= ni[1]) {                        // overlap
        ni[0] = min(ni[0], v[i][0]);
        ni[1] = max(ni[1], v[i][1]);
        i++;
    }
    res.push_back(ni);
    while (i < n) res.push_back(v[i++]);                       // after
    return res;
}

int main() {

    for (auto& x : insert({{1, 2}, {3, 5}, {6, 7}, {8, 10}, {12, 16}}, {4, 8}))
        cout << "[" << x[0] << "," << x[1] << "] ";
    cout << endl;                           // [1,2] [3,10] [12,16]
    for (auto& x : insert({}, {5, 7}))
        cout << "[" << x[0] << "," << x[1] << "] ";
    cout << endl;                           // [5,7]

    return 0;
}
