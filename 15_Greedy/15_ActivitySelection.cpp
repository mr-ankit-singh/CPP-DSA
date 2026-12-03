/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║            15.  ★ ACTIVITY SELECTION  (N meetings in one room)            ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : sort by END, take if it starts after the last end
 *  Source  : GFG classic
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ One room, n meetings [start, end]. A meeting can start only
 *    AFTER the previous one ends (strictly). Max meetings?
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        start = [1, 3, 0, 5, 8, 5]
 *        end   = [2, 4, 6, 7, 9, 9]       → 4
 *
 *  How to identify  (WHY SORT BY END?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "maximum number of non-overlapping activities"
 *  ✔ Reason  : the meeting that ENDS FIRST leaves the most time for
 *    the others (exchange proof in file 02)
 *
 *        sorted by end:
 *
 *        time  0 1 2 3 4 5 6 7 8 9
 *        m0      [=]                   (1,2)  take ✔  lastEnd = 2
 *        m1          [=]               (3,4)  3 > 2 take ✔  lastEnd = 4
 *        m2    [===========]           (0,6)  0 <= 4 skip
 *        m3              [===]         (5,7)  5 > 4 take ✔  lastEnd = 7
 *        m4                    [=]     (8,9)  8 > 7 take ✔  lastEnd = 9
 *        m5              [=======]     (5,9)  5 <= 9 skip
 *
 *        answer 4 ✔
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME         SPACE
 *   ───────────────────────────────  ───────────  ──────
 *   1. try all subsets               O(2ⁿ × n)    O(n)
 *   2. sort by end + one pass        O(n log n)   O(n)
 */


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Sort by end (BEST) ->  take if start > lastEnd
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int maxMeetings(const vector<int>& st, const vector<int>& en) {
    vector<pair<int, int>> m;               // {end, start}
    for (int i = 0; i < (int)st.size(); i++) m.push_back({en[i], st[i]});
    sort(m.begin(), m.end());
    int cnt = 0, lastEnd = -1;
    for (auto& [e, s] : m)
        if (s > lastEnd) { cnt++; lastEnd = e; }
    return cnt;
}

int main() {

    cout << maxMeetings({1, 3, 0, 5, 8, 5}, {2, 4, 6, 7, 9, 9}) << endl;  // 4
    cout << maxMeetings({10, 12, 20}, {20, 25, 30}) << endl;            // 1

    return 0;
}
