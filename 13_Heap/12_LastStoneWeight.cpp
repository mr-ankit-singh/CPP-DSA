/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                          12.  LAST STONE WEIGHT                           ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Greedy + heap               Source : LeetCode 1046
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Each turn, pick the TWO HEAVIEST stones x <= y and smash them:
 *        x == y → both are destroyed
 *        x != y → x is destroyed, y becomes y - x
 *  ✔ Return the weight of the last stone left (0 if none)
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        Input  : [2, 7, 4, 1, 8, 1]
 *        Output : 1
 *        8,7 → 1      [2, 4, 1, 1, 1]
 *        4,2 → 2      [2, 1, 1, 1]
 *        2,1 → 1      [1, 1, 1]
 *        1,1 → 0      [1]           → answer 1
 *
 *  How to identify  (WHY HEAP?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal : "pick the two heaviest" again and again
 *  ✔ Reason : after every smash a NEW stone (y - x) is added. So the
 *    data keeps changing and we need the max AGAIN. Sorting once is
 *    not enough; sorting after every turn is slow. A max-heap gives
 *    the max in O(1) and insert / remove in O(log N).
 *  ✔ Which heap? we use the biggest next → MAX-heap (same heap rule
 *    for greedy)
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME            SPACE
 *   ───────────────────────────────  ──────────────  ──────
 *   1. sort again every turn         O(N^2 log N)    O(1)
 *   2. max-heap  (best)              O(N log N)      O(N)
 *
 *  Dry run of approach 2
 *  ────────────────────────────────────────────────────────────────────────────
 *   heap (max first)        pop x, y   push y-x
 *   ──────────────────────  ─────────  ─────────
 *   [8, 7, 4, 2, 1, 1]      8, 7       1
 *   [4, 2, 1, 1, 1]         4, 2       2
 *   [2, 1, 1, 1]            2, 1       1
 *   [1, 1, 1]               1, 1       (none)
 *   [1]                     size 1 → answer 1  ✔
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Brute force ->  sort the vector before every smash
│  ✔ Time O(N^2 log N) → N turns, each turn sorts N items
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int lastStone(vector<int> s) {
    while (s.size() > 1) {
        sort(s.begin(), s.end());           // biggest at the end
        int y = s.back(); s.pop_back();
        int x = s.back(); s.pop_back();
        if (y != x) s.push_back(y - x);
    }
    return s.empty() ? 0 : s[0];
}

int main() {

    cout << lastStone({2, 7, 4, 1, 8, 1}) << endl;    // 1
    cout << lastStone({3, 3}) << endl;                // 0

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Max-heap (BEST) ->  pop two, push the difference
│  ✔ Time O(N log N), Space O(N)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <queue>
using namespace std;

int lastStone(const vector<int>& stones) {
    priority_queue<int> pq(stones.begin(), stones.end());
    while (pq.size() > 1) {
        int y = pq.top(); pq.pop();         // heaviest
        int x = pq.top(); pq.pop();         // 2nd heaviest
        if (y != x) pq.push(y - x);
    }
    return pq.empty() ? 0 : pq.top();
}

int main() {

    cout << lastStone({2, 7, 4, 1, 8, 1}) << endl;    // 1
    cout << lastStone({3, 3}) << endl;                // 0
    cout << lastStone({10}) << endl;                  // 10

    return 0;
}
