/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                      03.  ★ INTERVALS  —  THE BASICS                      ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  An interval = [start, end]
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        time:   0   1   2   3   4   5   6   7   8
 *        A = [1, 4]  ├───────────┤
 *        B = [3, 6]          ├───────────┤
 *        C = [7, 8]                          ├───┤
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  THE OVERLAP TEST  (memorise this one line)                          ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        a and b overlap  ⟺  a.start <= b.end  AND  b.start <= a.end
 *
 *        easier to think of the opposite — NO overlap if one ends
 *        before the other starts:
 *            a.end < b.start   OR   b.end < a.start
 *
 *        after SORTING by start (a.start <= b.start) it becomes:
 *            overlap  ⟺  b.start <= a.end
 *
 *        ⚠ touching: [1,3] and [3,5] — overlap or not? Read the
 *          question! (merge intervals: yes; meetings: usually no,
 *          one can start when the other ends → use <, not <=)
 *
 *        merged / common part:
 *            union        = [min(starts), max(ends)]   (if overlapping)
 *            intersection = [max(starts), min(ends)]   (if start <= end)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  SORT BY START  or  SORT BY END ?                                    ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   SORT BY    USE FOR                               WHY
 *   ─────────  ────────────────────────────────────  ─────────────────
 *   START      merge, insert, meeting rooms,         intervals come in
 *              can attend all, rooms needed          time order, compare
 *                                                    with the last one
 *   END        max non-overlapping, min removals,    finishing early
 *              min arrows, activity selection        leaves the most
 *                                                    room for the rest
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  SWEEP LINE  —  "how many intervals at the same time?"               ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        turn each interval into 2 events: +1 at start, -1 at end.
 *        sort events by time, walk left → right, keep a running sum.
 *        max running sum = max overlap (rooms / platforms needed)
 *
 *        intervals: [1,4] [2,5] [6,8]
 *
 *        time   event   running
 *        ────   ─────   ───────
 *         1      +1        1
 *         2      +1        2   ← max = 2
 *         4      -1        1
 *         5      -1        0
 *         6      +1        1
 *         8      -1        0
 *
 *        (at equal times put -1 before +1 if touching should NOT
 *         count as overlapping)
 */


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Overlap test + union + intersection
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <algorithm>
using namespace std;

int main() {

    int a1 = 1, a2 = 4, b1 = 3, b2 = 6;
    bool overlap = a1 <= b2 && b1 <= a2;
    cout << overlap << endl;                                    // 1
    cout << "union [" << min(a1, b1) << "," << max(a2, b2) << "]" << endl;
    // union [1,6]
    cout << "common [" << max(a1, b1) << "," << min(a2, b2) << "]" << endl;
    // common [3,4]

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Sweep line ->  maximum number of overlapping intervals
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {

    vector<pair<int, int>> iv = {{1, 4}, {2, 5}, {6, 8}};
    vector<pair<int, int>> ev;              // {time, +1 / -1}
    for (auto& [s, e] : iv) {
        ev.push_back({s, +1});
        ev.push_back({e, -1});
    }
    sort(ev.begin(), ev.end());             // -1 sorts before +1 at a tie
    int cur = 0, best = 0;
    for (auto& [t, d] : ev) {
        cur += d;
        best = max(best, cur);
    }
    cout << best << endl;                   // 2

    return 0;
}
