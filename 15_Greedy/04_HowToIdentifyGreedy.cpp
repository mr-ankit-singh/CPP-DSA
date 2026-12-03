/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                   04.  HOW TO IDENTIFY A GREEDY PROBLEM                   ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Signals  →  greedy key
 *  ────────────────────────────────────────────────────────────────────────────
 *   SIGNAL IN THE QUESTION                       GREEDY KEY / TOOL
 *   ───────────────────────────────────────────  ──────────────────────
 *   max number of non-overlapping intervals      sort by END
 *   min intervals to remove / min arrows         sort by END
 *   merge / insert intervals                     sort by START
 *   min rooms / platforms at once                sweep line or min-heap
 *   "can you reach the end?"                     farthest reach so far
 *   min jumps / min steps with ranges            BFS by levels of reach
 *   match two lists (cookies, boats, people)     sort both, two pointers
 *   split items, take part of an item            value / weight ratio
 *   deadlines + profit                           max profit first,
 *                                                latest free slot
 *   each neighbour rule (candy, ratings)         two passes L→R, R→L
 *   "profit from every rise"                     add positive diffs
 *   "choose k smallest / largest each time"      heap (Heap folder)
 *   pick cheapest relative choice                sort by a DIFFERENCE
 *
 *
 *  Greedy or DP?  (quick test)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Try a small counter-example to the greedy rule (file 02).
 *    Found one → DP. Can't find one + an exchange argument works →
 *    greedy.
 *  ✔ Words like "count the ways", "all possible" → usually DP
 *  ✔ Items can be SPLIT (fractional) → greedy; items are 0/1 → DP
 *  ✔ Constraint n up to 10⁵ ... 10⁶ → expects O(n log n) → greedy
 *    (DP over values would be too slow)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   TEMPLATES                                                               ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   NEED                         CODE
 *   ───────────────────────────  ──────────────────────────────────
 *   sort by end                  sort(v, [](a,b){return a[1]<b[1];})
 *   keep non-overlapping         if (s >= lastEnd) {cnt++; lastEnd=e;}
 *   merge after sort by start    if (s <= res.back()[1])
 *                                    res.back()[1] = max(.., e);
 *   farthest reach               reach = max(reach, i + a[i]);
 *   two passes                   L→R: if a[i]>a[i-1] c[i]=c[i-1]+1
 *                                R→L: c[i]=max(c[i], c[i+1]+1)
 */


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Interval template ->  merge after sorting by start
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {

    vector<vector<int>> v = {{1, 3}, {8, 10}, {2, 6}, {15, 18}};
    sort(v.begin(), v.end());
    vector<vector<int>> res;
    for (auto& x : v) {
        if (!res.empty() && x[0] <= res.back()[1])
            res.back()[1] = max(res.back()[1], x[1]);   // overlap → extend
        else
            res.push_back(x);                           // new interval
    }
    for (auto& x : res) cout << "[" << x[0] << "," << x[1] << "] ";
    cout << endl;                           // [1,6] [8,10] [15,18]

    return 0;
}
