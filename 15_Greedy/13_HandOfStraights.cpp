/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                          13.  HAND OF STRAIGHTS                           ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : smallest card must START a group  Source : LeetCode 846
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Can the cards be split into groups of size k, each group being
 *    k CONSECUTIVE values?
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        hand = [1,2,3,6,2,3,4,7,8], k = 3   → true
 *                [1,2,3] [2,3,4] [6,7,8]
 *        hand = [1,2,3,4,5], k = 4           → false
 *
 *  How to identify  (WHY START FROM THE SMALLEST?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "split into consecutive groups"
 *  ✔ Reason  : the SMALLEST remaining card can't be in the middle or
 *    end of a group (nothing smaller is left). So it MUST start a
 *    group: x, x+1, ..., x+k-1. Take them all; any missing → false.
 *    Use a sorted map (value → count).
 *
 *        counts: 1:1  2:2  3:2  4:1  6:1  7:1  8:1
 *
 *        smallest  group taken   counts after
 *        ────────  ───────────   ─────────────────────────
 *           1      1 2 3         2:1 3:1 4:1 6:1 7:1 8:1
 *           2      2 3 4         6:1 7:1 8:1
 *           6      6 7 8         (empty) → true ✔
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME            SPACE
 *   ───────────────────────────────  ──────────────  ──────
 *   1. sorted map, start at min      O(n log n)      O(n)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Sorted map ->  the smallest key starts a run of k
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <map>
using namespace std;

bool isNStraightHand(const vector<int>& hand, int k) {
    if (hand.size() % k) return false;
    map<int, int> cnt;
    for (int x : hand) cnt[x]++;
    while (!cnt.empty()) {
        int start = cnt.begin()->first;     // smallest card
        for (int v = start; v < start + k; v++) {
            auto it = cnt.find(v);
            if (it == cnt.end()) return false;  // gap in the run
            if (--it->second == 0) cnt.erase(it);
        }
    }
    return true;
}

int main() {

    cout << isNStraightHand({1, 2, 3, 6, 2, 3, 4, 7, 8}, 3)
         << isNStraightHand({1, 2, 3, 4, 5}, 4) << endl;    // 10

    return 0;
}
