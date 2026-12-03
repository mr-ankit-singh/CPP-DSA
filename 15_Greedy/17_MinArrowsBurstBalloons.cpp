/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                   17.  MINIMUM ARROWS TO BURST BALLOONS                   ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : shoot at the earliest END  Source : LeetCode 452
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Balloons are intervals [x_start, x_end] on a line. A vertical
 *    arrow at x bursts every balloon with start <= x <= end. Minimum
 *    arrows to burst all?
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        [[10,16],[2,8],[1,6],[7,12]]   → 2    (x = 6 and x = 12)
 *        [[1,2],[3,4],[5,6],[7,8]]      → 4
 *        [[1,2],[2,3],[3,4],[4,5]]      → 2    (touching counts)
 *
 *  How to identify  (WHY THE EARLIEST END?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "minimum points that hit / cover all intervals"
 *  ✔ Reason  : the balloon that ends first MUST be hit by an arrow at
 *    or before its end. Shooting exactly AT its end hits as many other
 *    balloons as possible. Then skip every balloon that arrow hits.
 *
 *        sorted by end: [1,6] [2,8] [7,12] [10,16]
 *
 *        x:  1   2       6 7   8    10   12       16
 *            [===========]                       [1,6]
 *                [===============]               [2,8]
 *                          [===============]     [7,12]
 *                                 [==============] [10,16]
 *                        ↑ arrow 1 at 6        ↑ arrow 2 at 12
 *
 *        balloon   start <= arrow?   action        arrow
 *        ───────   ───────────────   ───────────   ─────
 *        [1,6]     (no arrow yet)    shoot at 6      6
 *        [2,8]     2 <= 6 ✔          already hit     6
 *        [7,12]    7 <= 6 ✘          shoot at 12    12
 *        [10,16]   10 <= 12 ✔        already hit    12   → 2 ✔
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME         SPACE
 *   ───────────────────────────────  ───────────  ──────
 *   1. sort by end + one pass        O(n log n)   O(1)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Sort by end ->  new arrow only when a balloon starts after it
│  ✔ compare with < not "-": ends can be near INT_MAX (overflow)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>
using namespace std;

int findMinArrowShots(vector<vector<int>> p) {
    sort(p.begin(), p.end(), [](auto& a, auto& b) { return a[1] < b[1]; });
    int arrows = 1;
    long long arrow = p[0][1];
    for (auto& b : p)
        if (b[0] > arrow) {                 // this balloon is missed
            arrows++;
            arrow = b[1];
        }
    return arrows;
}

int main() {

    cout << findMinArrowShots({{10, 16}, {2, 8}, {1, 6}, {7, 12}}) << " "
         << findMinArrowShots({{1, 2}, {3, 4}, {5, 6}, {7, 8}}) << " "
         << findMinArrowShots({{1, 2}, {2, 3}, {3, 4}, {4, 5}}) << " "
         << findMinArrowShots({{INT_MIN, INT_MAX}, {0, 1}}) << endl;
    // 2 4 2 1

    return 0;
}
