/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                         17.  BOATS TO SAVE PEOPLE                         ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Sort + greedy two pointers  Source : LeetCode 881
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ people[i] = weight. Each boat carries at most 2 people and at
 *    most `limit` weight. Return the MINIMUM number of boats.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        people = [3, 2, 2, 1],  limit = 3
 *        sorted : [1, 2, 2, 3]
 *
 *        boat 1: 3        (3 can't share: 3 + 1 = 4 > 3)
 *        boat 2: 1 + 2
 *        boat 3: 2                               → Output : 3
 *
 *  How to identify  (WHY TWO POINTERS?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "pairs of at most 2", "minimum groups", weight limit
 *  ✔ Reason  : the HEAVIEST person must go in some boat. The best
 *    partner for them is the LIGHTEST person (if even the lightest
 *    doesn't fit, nobody fits). Sort, then l = lightest, r = heaviest:
 *        a[l] + a[r] <= limit → both go (l++, r--)
 *        else                 → heaviest goes alone (r--)
 *    one boat per step
 *
 *        [1, 2, 2, 3]
 *         l        r     1 + 3 = 4 > 3 → 3 alone        boats = 1
 *         l     r        1 + 2 = 3 ok  → pair (1, 2)    boats = 2
 *            lr          2 alone                         boats = 3 ✔
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME          SPACE
 *   ───────────────────────────────  ────────────  ──────
 *   1. sort + two pointers (greedy)  O(n log n)    O(1)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Sort + two pointers ->  heaviest takes the lightest if possible
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int numRescueBoats(vector<int> p, int limit) {
    sort(p.begin(), p.end());
    int l = 0, r = p.size() - 1, boats = 0;
    while (l <= r) {
        if (p[l] + p[r] <= limit) l++;      // lightest joins
        r--;                                // heaviest always goes
        boats++;
    }
    return boats;
}

int main() {

    cout << numRescueBoats({3, 2, 2, 1}, 3) << endl;    // 3
    cout << numRescueBoats({1, 2}, 3) << endl;          // 1
    cout << numRescueBoats({3, 5, 3, 4}, 5) << endl;    // 4

    return 0;
}
