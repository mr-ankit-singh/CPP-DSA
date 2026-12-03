/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                       10.  MAX CONSECUTIVE ONES III                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Variable window, ≤ k zeros  Source : LeetCode 1004
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Binary array. You may flip at most k zeros to ones. Return the
 *    longest run of 1s you can get.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        a = [1,1,1,0,0,0,1,1,1,1,0],  k = 2
 *
 *        1 1 1 0 0 0 1 1 1 1 0
 *                  └────────────┘   flip the two 0s → six 1s
 *        Output : 6
 *
 *  How to identify  (WHY SLIDING WINDOW?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "longest subarray", "flip / replace at most k"
 *  ✔ Reason  : rephrase → "longest window with AT MOST k zeros".
 *    More length can only mean more zeros (monotonic) → grow r, and
 *    when zeros > k, move l until zeros <= k.
 *
 *        index:  0 1 2 3 4 5 6 7 8 9 10
 *        a    :  1 1 1 0 0 0 1 1 1 1 0
 *                          l─────────r    window 5..10 → zeros 2 → len 6
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME      SPACE
 *   ───────────────────────────────  ────────  ──────
 *   1. every start, extend           O(n²)     O(1)
 *   2. sliding window  (best)        O(n)      O(1)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Brute force ->  extend from every start while zeros <= k
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {

    vector<int> a = {1, 1, 1, 0, 0, 0, 1, 1, 1, 1, 0};
    int k = 2, best = 0;
    for (int i = 0; i < (int)a.size(); i++) {
        int zeros = 0;
        for (int j = i; j < (int)a.size(); j++) {
            zeros += a[j] == 0;
            if (zeros > k) break;
            best = max(best, j - i + 1);
        }
    }
    cout << best << endl;                   // 6

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Sliding window (BEST) ->  count zeros, shrink while zeros > k
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int longestOnes(const vector<int>& a, int k) {
    int l = 0, zeros = 0, best = 0;
    for (int r = 0; r < (int)a.size(); r++) {
        if (a[r] == 0) zeros++;
        while (zeros > k) if (a[l++] == 0) zeros--;
        best = max(best, r - l + 1);
    }
    return best;
}

int main() {

    cout << longestOnes({1, 1, 1, 0, 0, 0, 1, 1, 1, 1, 0}, 2) << endl;  // 6
    cout << longestOnes({0, 0, 1, 1, 0, 0, 1, 1, 1, 0, 1, 1, 0, 0, 0,
                         1, 1, 1, 1}, 3) << endl;                     // 10

    return 0;
}
