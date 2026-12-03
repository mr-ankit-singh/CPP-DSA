/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                     16.  ★ NON-OVERLAPPING INTERVALS                      ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : remove = n - (max kept, sorted by end)  Source : LC 435
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Minimum number of intervals to REMOVE so the rest don't overlap.
 *    Touching ([1,2] and [2,3]) is allowed.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        [[1,2],[2,3],[3,4],[1,3]]   → 1    (remove [1,3])
 *        [[1,2],[1,2],[1,2]]         → 2
 *        [[1,2],[2,3]]               → 0
 *
 *  How to identify  (WHY = ACTIVITY SELECTION?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "minimum removals so nothing overlaps"
 *  ✔ Reason  : removing the fewest = KEEPING the most. Max kept is
 *    activity selection (file 15): sort by end, keep if start >=
 *    lastEnd (>= because touching is fine here).
 *
 *        sorted by end: [1,2] [2,3] [1,3] [3,4]
 *
 *        interval  start >= lastEnd?   action    lastEnd
 *        ────────  ─────────────────   ───────   ───────
 *        [1,2]     1 >= -inf ✔         keep        2
 *        [2,3]     2 >= 2 ✔            keep        3
 *        [1,3]     1 >= 3 ✘            remove      3
 *        [3,4]     3 >= 3 ✔            keep        4
 *
 *        removed = 1 ✔
 *
 *        time  1   2   3   4
 *              [===]
 *                  [===]
 *              [=======]  ✘ overlaps both → the one to drop
 *                      [===]
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME         SPACE
 *   ───────────────────────────────  ───────────  ──────
 *   1. DP (sort by start, LIS-like)  O(n²)        O(n)
 *   2. greedy by end  (best)         O(n log n)   O(1)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  DP ->  keep[i] = most intervals ending with interval i
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int eraseOverlapIntervals(vector<vector<int>> v) {
    sort(v.begin(), v.end());
    int n = v.size(), best = 0;
    vector<int> keep(n, 1);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < i; j++)
            if (v[j][1] <= v[i][0]) keep[i] = max(keep[i], keep[j] + 1);
        best = max(best, keep[i]);
    }
    return n - best;
}

int main() {

    cout << eraseOverlapIntervals({{1, 2}, {2, 3}, {3, 4}, {1, 3}}) << " "
         << eraseOverlapIntervals({{1, 2}, {1, 2}, {1, 2}}) << endl;   // 1 2

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Greedy by end (BEST) ->  count the ones that must go
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>
using namespace std;

int eraseOverlapIntervals(vector<vector<int>> v) {
    sort(v.begin(), v.end(), [](auto& a, auto& b) { return a[1] < b[1]; });
    int removed = 0, lastEnd = INT_MIN;
    for (auto& x : v) {
        if (x[0] >= lastEnd) lastEnd = x[1];    // keep
        else removed++;                         // overlaps → remove
    }
    return removed;
}

int main() {

    cout << eraseOverlapIntervals({{1, 2}, {2, 3}, {3, 4}, {1, 3}}) << " "
         << eraseOverlapIntervals({{1, 2}, {1, 2}, {1, 2}}) << " "
         << eraseOverlapIntervals({{1, 2}, {2, 3}}) << endl;   // 1 2 0

    return 0;
}
