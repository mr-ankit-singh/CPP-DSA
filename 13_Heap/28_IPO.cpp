/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                       28.  IPO  (MAXIMIZE CAPITAL)                        ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Two heaps / sort + heap     Source : LeetCode 502
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ You start with capital w. Project i needs capital[i] to start and
 *    gives profit[i] (added to your capital). Do at most k projects.
 *    Return the maximum final capital.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        Input  : k = 2, w = 0, profits = [1, 2, 3], capital = [0, 1, 1]
 *        Output : 4
 *        w=0 → only project 0 possible → +1 → w=1
 *        w=1 → projects 1, 2 possible → best is +3 → w=4
 *
 *  How to identify  (WHY HEAP?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal : "at most k times, each time pick the best you can afford"
 *  ✔ Reason : each step = among the AFFORDABLE projects, take the one
 *    with MAX profit (greedy). After it, w grows, so MORE projects
 *    become affordable → new items join the pool. "Max of a growing
 *    pool, again and again" → MAX-heap of profits.
 *  ✔ To unlock projects in order, sort them by capital (or keep a
 *    MIN-heap of capital) → that is the "two heaps" view.
 *  ✔ Which heap? MAX-heap of profits (+ sorted list / min-heap capital)
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME              SPACE
 *   ───────────────────────────────  ────────────────  ──────
 *   1. k times scan all projects     O(k * N)          O(N)
 *   2. sort by capital + max-heap    O(N log N)        O(N)
 *
 *  Dry run of approach 2
 *  ────────────────────────────────────────────────────────────────────────────
 *   sorted by capital: (0,1) (1,2) (1,3)      {capital, profit}
 *
 *   step  w   unlock (cap <= w)    heap of profits   take   new w
 *   ────  ──  ──────────────────   ───────────────   ────   ─────
 *    1    0   (0,1)                [1]               1      1
 *    2    1   (1,2) (1,3)          [3, 2]            3      4  ✔
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Brute force ->  k times: scan all, pick max profit you can afford
│  ✔ Time O(k * N)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int findMaxCapital(int k, int w, const vector<int>& profit,
                   const vector<int>& capital) {
    int n = profit.size();
    vector<bool> used(n, false);
    for (int step = 0; step < k; step++) {
        int best = -1;
        for (int i = 0; i < n; i++)
            if (!used[i] && capital[i] <= w &&
                (best == -1 || profit[i] > profit[best]))
                best = i;
        if (best == -1) break;              // nothing affordable
        used[best] = true;
        w += profit[best];
    }
    return w;
}

int main() {

    cout << findMaxCapital(2, 0, {1, 2, 3}, {0, 1, 1}) << endl;   // 4
    cout << findMaxCapital(3, 0, {1, 2, 3}, {0, 1, 2}) << endl;   // 6

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Sort by capital + max-heap of profits (BEST) ->
│        unlock all affordable, pop the max profit, repeat k times
│  ✔ Time O(N log N), Space O(N)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
using namespace std;

int findMaxCapital(int k, int w, const vector<int>& profit,
                   const vector<int>& capital) {
    int n = profit.size();
    vector<pair<int, int>> proj;            // {capital, profit}
    for (int i = 0; i < n; i++) proj.push_back({capital[i], profit[i]});
    sort(proj.begin(), proj.end());

    priority_queue<int> pq;                 // affordable profits
    int i = 0;
    while (k--) {
        while (i < n && proj[i].first <= w) pq.push(proj[i++].second);
        if (pq.empty()) break;
        w += pq.top();
        pq.pop();
    }
    return w;
}

int main() {

    cout << findMaxCapital(2, 0, {1, 2, 3}, {0, 1, 1}) << endl;   // 4
    cout << findMaxCapital(3, 0, {1, 2, 3}, {0, 1, 2}) << endl;   // 6

    return 0;
}
