/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║           17.  AGGRESSIVE COWS  (maximize the minimum distance)           ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Answer search (max x)       Source : SPOJ AGGRCOW /
 *                                                  LeetCode 1552
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ n stalls at positions on a line. Place c cows in stalls so that
 *    the MINIMUM distance between any two cows is as LARGE as
 *    possible. Return that distance.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        stalls = [1, 2, 4, 8, 9],  cows = 3
 *
 *        position:  1   2   3   4   5   6   7   8   9
 *        stall   :  S   S       S               S   S
 *        cow     :  C           C                   C     gaps 3, 5
 *        (1, 4, 9) → min gap = 3   → Output : 3
 *
 *  How to identify  (WHY BINARY SEARCH?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "maximize the minimum distance / gap"
 *  ✔ Reason  : guess a distance d. Greedily place cows left to right,
 *    each in the first stall at least d away from the last cow. If we
 *    can place all c → d works. Bigger d → harder (monotonic):
 *        d     :  1   2   3   4   5
 *        fits? :  Y   Y   Y   N   N     → LAST Y = 3
 *    → binary search the MAX x (round mid UP)
 *  ✔ Sort the stalls first
 *
 *        check d = 3:  cow at 1 → next >= 4 → cow at 4 → next >= 7
 *                      → cow at 8  → 3 cows ✔
 *        check d = 4:  1 → 8 (first >= 5) → next >= 12 none → 2 ✘
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME                    SPACE
 *   ───────────────────────────────  ──────────────────────  ──────
 *   1. try every d from 1 upward     O(n × range)            O(1)
 *   2. binary search on d  (best)    O(n log n + n log range) O(1)
 */


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Binary search on distance (BEST) ->  greedy placement check,
│                                       mid rounded up
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

bool canPlace(const vector<int>& s, int cows, int d) {
    int placed = 1, last = s[0];
    for (int i = 1; i < (int)s.size(); i++)
        if (s[i] - last >= d) {
            placed++;
            last = s[i];
            if (placed == cows) return true;
        }
    return placed >= cows;
}

int aggressiveCows(vector<int> s, int cows) {
    sort(s.begin(), s.end());
    int lo = 1, hi = s.back() - s.front();
    while (lo < hi) {
        int mid = lo + (hi - lo + 1) / 2;   // looking for the LAST yes
        if (canPlace(s, cows, mid)) lo = mid;
        else hi = mid - 1;
    }
    return lo;
}

int main() {

    cout << aggressiveCows({1, 2, 4, 8, 9}, 3) << endl;         // 3
    cout << aggressiveCows({1, 2, 3, 4, 7}, 3) << endl;         // 3
    cout << aggressiveCows({5, 4, 3, 2, 1, 1000000000}, 2) << endl;
    // 999999999

    return 0;
}
