/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                   08.  ★ JUMP GAME II  (minimum jumps)                    ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : BFS levels by reach (greedy)  Source : LeetCode 45
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Same jumps as Jump Game; the end is always reachable. Return the
 *    MINIMUM number of jumps to reach the last index.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        [2, 3, 1, 1, 4]   → 2     (0 → 1 → 4)
 *        [2, 3, 0, 1, 4]   → 2
 *
 *  How to identify  (WHY LEVELS?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "minimum jumps / steps" with ranges
 *  ✔ Reason  : think BFS: level 0 = {index 0}. Level k = all indexes
 *    reachable with exactly k jumps — and they form a CONTIGUOUS
 *    range. The next range ends at the farthest reach from the current
 *    range. Count ranges until the range covers n - 1.
 *
 *        nums  =   2   3   1   1   4
 *        index =   0   1   2   3   4
 *
 *        jumps 0:  [0]
 *        jumps 1:      [1   2]          farthest from {0}: 0+2 = 2
 *        jumps 2:              [3   4]  farthest from {1,2}: 1+3 = 4 ✔
 *
 *        i   farthest   end of current level   jumps
 *        ─   ────────   ────────────────────   ─────
 *        0      2       end=0 reached → end=2    1
 *        1      4
 *        2      4       end=2 reached → end=4    2
 *        3      4                               (stop: end >= 4)
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME      SPACE
 *   ───────────────────────────────  ────────  ──────
 *   1. DP: dp[j] = min(dp[i]) + 1    O(n²)     O(n)
 *   2. greedy BFS levels  (best)     O(n)      O(1)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  DP ->  dp[i] = min jumps to reach i
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int jump(const vector<int>& a) {
    int n = a.size();
    vector<int> dp(n, 1e9);
    dp[0] = 0;
    for (int i = 0; i < n; i++)
        for (int j = i + 1; j <= min(n - 1, i + a[i]); j++)
            dp[j] = min(dp[j], dp[i] + 1);
    return dp[n - 1];
}

int main() {

    cout << jump({2, 3, 1, 1, 4}) << " " << jump({2, 3, 0, 1, 4})
         << endl;                           // 2 2

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Greedy levels (BEST) ->  when i hits the level end, jump once more
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int jump(const vector<int>& a) {
    int jumps = 0, end = 0, farthest = 0;
    for (int i = 0; i + 1 < (int)a.size(); i++) {   // no jump needed from last
        farthest = max(farthest, i + a[i]);
        if (i == end) {                     // current level finished
            jumps++;
            end = farthest;                 // next level ends here
        }
    }
    return jumps;
}

int main() {

    cout << jump({2, 3, 1, 1, 4}) << " " << jump({2, 3, 0, 1, 4}) << " "
         << jump({0}) << " " << jump({1, 1, 1, 1}) << endl;     // 2 2 0 3

    return 0;
}
