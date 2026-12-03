/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                             07.  ★ JUMP GAME                              ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : farthest reach so far  Source : LeetCode 55
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ nums[i] = max jump length from index i. Start at index 0. Can you
 *    reach the last index?
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        [2, 3, 1, 1, 4]    → true
 *        [3, 2, 1, 0, 4]    → false   (everyone gets stuck at index 3)
 *
 *  How to identify  (WHY GREEDY?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "can you reach the end", jumps with max lengths
 *  ✔ Reason  : we don't care HOW we reach a spot, only how FAR we can
 *    possibly get. Keep reach = farthest index reachable so far. If the
 *    loop arrives at an index > reach, it is unreachable → false.
 *
 *        nums  =  3   2   1   0   4
 *        index =  0   1   2   3   4
 *
 *        i   i <= reach?   i + nums[i]   reach
 *        ─   ───────────   ───────────   ─────
 *        0      ✔              3           3
 *        1      ✔              3           3
 *        2      ✔              3           3
 *        3      ✔              3           3
 *        4      ✘ (4 > 3)                       → false
 *
 *        0 ─┬──► 1, 2, 3        every path ends at 3, and nums[3] = 0
 *           └ max reach 3       the wall:  ██ at index 3
 *
 *  ✔ Backward view: goal = n - 1. Walk right to left; if i can reach
 *    goal (i + nums[i] >= goal), move goal = i. Answer: goal == 0.
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME      SPACE
 *   ───────────────────────────────  ────────  ──────
 *   1. DP: can[i] from the right     O(n²)     O(n)
 *   2. farthest reach (best)         O(n)      O(1)
 *   3. move the goal backwards       O(n)      O(1)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  DP ->  can[i] = some j in (i, i + nums[i]] with can[j]
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

bool canJump(const vector<int>& a) {
    int n = a.size();
    vector<bool> can(n, false);
    can[n - 1] = true;
    for (int i = n - 2; i >= 0; i--)
        for (int j = i + 1; j <= min(n - 1, i + a[i]) && !can[i]; j++)
            can[i] = can[j];
    return can[0];
}

int main() {

    cout << canJump({2, 3, 1, 1, 4}) << canJump({3, 2, 1, 0, 4}) << endl;  // 10

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Farthest reach (BEST) ->  stuck when i > reach
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

bool canJump(const vector<int>& a) {
    int reach = 0;
    for (int i = 0; i < (int)a.size(); i++) {
        if (i > reach) return false;        // can't even stand here
        reach = max(reach, i + a[i]);
    }
    return true;
}

int main() {

    cout << canJump({2, 3, 1, 1, 4}) << canJump({3, 2, 1, 0, 4})
         << canJump({0}) << endl;           // 101

    return 0;
}


/*
┌── Approach 3 ─────────────────────────────────────────────────────────────┐
│  Goal moves backwards ->  can i reach the current goal?
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

bool canJump(const vector<int>& a) {
    int goal = a.size() - 1;
    for (int i = a.size() - 2; i >= 0; i--)
        if (i + a[i] >= goal) goal = i;
    return goal == 0;
}

int main() {

    cout << canJump({2, 3, 1, 1, 4}) << canJump({3, 2, 1, 0, 4}) << endl;  // 10

    return 0;
}
