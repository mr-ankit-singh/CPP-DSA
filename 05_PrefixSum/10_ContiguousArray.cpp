/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                10.  ★ CONTIGUOUS ARRAY  (equal 0s and 1s)                 ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : 0 → -1, longest subarray with sum 0  Source : LeetCode 525
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Binary array. Longest contiguous subarray with an EQUAL number of
 *    0s and 1s.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        [0, 1]                        → 2
 *        [0, 1, 0]                     → 2
 *        [0, 1, 1, 1, 1, 1, 0, 0, 0]   → 6
 *
 *  How to identify  (WHY -1?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "equal number of X and Y"
 *  ✔ Reason  : count 0 as -1 and 1 as +1. Equal counts ⟺ sum == 0.
 *    Sum of a[i..j] == 0 ⟺ P[j+1] == P[i] → for each P remember the
 *    FIRST index where it appeared; length = j - first[P].
 *
 *        a     :    0   1   1   1   1   1   0   0   0
 *        as ±1 :   -1  +1  +1  +1  +1  +1  -1  -1  -1
 *        P     : 0 -1   0   1   2   3   4   3   2   1
 *        index :-1  0   1   2   3   4   5   6   7   8
 *
 *        P = 0 first at -1, again at 1      → length 2
 *        P = 1 first at 2,  again at 8      → length 6 ★
 *        P = 2 first at 3,  again at 7      → length 4
 *
 *        running sum
 *          4 │              ●
 *          3 │           ●     ●
 *          2 │        ●           ●
 *          1 │     ●                 ●      same height again =
 *          0 ●  ●                           balanced in between
 *         -1 │●
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME      SPACE
 *   ───────────────────────────────  ────────  ──────
 *   1. every subarray, count         O(n²)     O(1)
 *   2. ±1 prefix + first index       O(n)      O(n)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Brute force ->  running balance from each start
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int findMaxLength(const vector<int>& a) {
    int best = 0;
    for (int i = 0; i < (int)a.size(); i++) {
        int bal = 0;
        for (int j = i; j < (int)a.size(); j++) {
            bal += a[j] ? 1 : -1;
            if (bal == 0) best = max(best, j - i + 1);
        }
    }
    return best;
}

int main() {

    cout << findMaxLength({0, 1}) << " " << findMaxLength({0, 1, 0}) << " "
         << findMaxLength({0, 1, 1, 1, 1, 1, 0, 0, 0}) << endl;    // 2 2 6

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  ±1 prefix + first index (BEST)
│  ✔ P ranges over -n..n → an array of size 2n + 1 replaces the map
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int findMaxLength(const vector<int>& a) {
    int n = a.size(), P = 0, best = 0;
    vector<int> first(2 * n + 1, -2);       // -2 = not seen yet
    first[n] = -1;                          // P = 0 before index 0
    for (int j = 0; j < n; j++) {
        P += a[j] ? 1 : -1;
        if (first[P + n] != -2) best = max(best, j - first[P + n]);
        else first[P + n] = j;
    }
    return best;
}

int main() {

    cout << findMaxLength({0, 1}) << " " << findMaxLength({0, 1, 0}) << " "
         << findMaxLength({0, 1, 1, 1, 1, 1, 0, 0, 0}) << endl;    // 2 2 6

    return 0;
}
