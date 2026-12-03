/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                     12.  LONGEST CONSECUTIVE SEQUENCE                     ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Hash set + "start" check    Source : LeetCode 128
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Unsorted array. Return the length of the longest run of
 *    consecutive numbers (x, x+1, x+2, ...). Must be O(n).
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        [100, 4, 200, 1, 3, 2]
 *
 *        number line:   1   2   3   4  ...  100  ...  200
 *                       ●───●───●───●        ●         ●
 *                       └── run of 4 ─┘
 *        Output : 4
 *
 *  How to identify  (WHICH ARRAY TECHNIQUE?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal    : "consecutive", "unsorted", "O(n)"
 *  ✔ Sorting   : easy but O(n log n) → not allowed
 *  ✔ Technique : put all numbers in a HASH SET (O(1) lookup).
 *    Only START counting from x if (x - 1) is NOT in the set → x is
 *    the beginning of a run. Then count x+1, x+2, ...
 *  ✔ Why O(n)? every number is "counted" only inside ONE run
 *
 *        x     x-1 in set?    start?    count run
 *        ───   ───────────    ──────    ───────────────
 *        100   no             yes       100 → length 1
 *        4     yes (3)        no        skip
 *        200   no             yes       200 → length 1
 *        1     no             yes       1,2,3,4 → length 4 ✔
 *        3     yes            no        skip
 *        2     yes            no        skip
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME          SPACE
 *   ───────────────────────────────  ────────────  ──────
 *   1. sort, count runs              O(n log n)    O(1)
 *   2. hash set + start check        O(n)          O(n)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Sort ->  walk once; equal → skip, +1 → extend, else reset
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int longestConsecutive(vector<int> a) {
    if (a.empty()) return 0;
    sort(a.begin(), a.end());
    int best = 1, cur = 1;
    for (int i = 1; i < (int)a.size(); i++) {
        if (a[i] == a[i - 1]) continue;             // duplicate
        if (a[i] == a[i - 1] + 1) cur++;
        else cur = 1;
        best = max(best, cur);
    }
    return best;
}

int main() {

    cout << longestConsecutive({100, 4, 200, 1, 3, 2}) << endl;          // 4
    cout << longestConsecutive({0, 3, 7, 2, 5, 8, 4, 6, 0, 1}) << endl;  // 9

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Hash set (BEST) ->  start only where x-1 is missing
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <unordered_set>
#include <algorithm>
using namespace std;

int longestConsecutive(const vector<int>& a) {
    unordered_set<int> s(a.begin(), a.end());
    int best = 0;
    for (int x : s) {
        if (s.count(x - 1)) continue;               // not a start
        int len = 1;
        while (s.count(x + len)) len++;
        best = max(best, len);
    }
    return best;
}

int main() {

    cout << longestConsecutive({100, 4, 200, 1, 3, 2}) << endl;          // 4
    cout << longestConsecutive({0, 3, 7, 2, 5, 8, 4, 6, 0, 1}) << endl;  // 9
    cout << longestConsecutive({}) << endl;                              // 0

    return 0;
}
