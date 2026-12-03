/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║               26.  LARGEST COMBINATION WITH BITWISE AND > 0               ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : count per bit, take the max  Source : LeetCode 2275
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Choose a group of numbers whose AND is > 0. Return the size of
 *    the LARGEST such group.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        candidates = [16, 17, 71, 62, 12, 24, 14]   → 4
 *        e.g. {16, 17, 62, 24}: AND = 16 > 0
 *
 *  How to identify  (WHY PER-BIT COUNT?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "AND of a group > 0", "largest group"
 *  ✔ Reason  : AND > 0 ⟺ at least ONE bit position is 1 in EVERY
 *    chosen number. So pick a bit b and take all numbers that have
 *    bit b → their AND has bit b → > 0. Best group = the bit that the
 *    most numbers share.
 *
 *        num   b6 b5 b4 b3 b2 b1 b0
 *        ───   ── ── ── ── ── ── ──
 *         16    0  0  1  0  0  0  0
 *         17    0  0  1  0  0  0  1
 *         71    1  0  0  0  1  1  1
 *         62    0  1  1  1  1  1  0
 *         12    0  0  0  1  1  0  0
 *         24    0  0  1  1  0  0  0
 *         14    0  0  0  1  1  1  0
 *        ──────────────────────────
 *        count  1  1  4  4  4  3  2      max = 4 ✔
 *
 *        bit 4 column → {16, 17, 62, 24} all have bit 4 → AND >= 16
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME          SPACE
 *   ───────────────────────────────  ────────────  ──────
 *   1. try every subset (tiny n)     O(2ⁿ × n)     O(1)
 *   2. count each bit, take max      O(24 × n)     O(1)
 *      (values <= 10⁷ < 2²⁴)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Every subset (only for small n) ->  check the AND
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int largestCombination(const vector<int>& a) {
    int n = a.size(), best = 0;
    for (int mask = 1; mask < (1 << n); mask++) {
        int andv = -1;                      // all ones
        for (int i = 0; i < n; i++)
            if ((mask >> i) & 1) andv &= a[i];
        if (andv > 0) best = max(best, __builtin_popcount(mask));
    }
    return best;
}

int main() {

    cout << largestCombination({16, 17, 71, 62, 12, 24, 14}) << endl;  // 4
    cout << largestCombination({8, 8}) << endl;                        // 2

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Count per bit (BEST) ->  the most shared bit wins
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int largestCombination(const vector<int>& a) {
    int best = 0;
    for (int b = 0; b < 24; b++) {
        int cnt = 0;
        for (int x : a) cnt += (x >> b) & 1;
        best = max(best, cnt);
    }
    return best;
}

int main() {

    cout << largestCombination({16, 17, 71, 62, 12, 24, 14}) << endl;  // 4
    cout << largestCombination({8, 8}) << endl;                        // 2

    return 0;
}
