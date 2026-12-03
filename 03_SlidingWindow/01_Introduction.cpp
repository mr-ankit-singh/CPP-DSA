/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                      SLIDING WINDOW  —  INTRODUCTION                      ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  What is it?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ A WINDOW = a contiguous part a[l..r] of an array / string
 *  ✔ Instead of recomputing every subarray from scratch, we SLIDE the
 *    window: add the element entering on the right, remove the one
 *    leaving on the left. Each element enters once and leaves once
 *    → O(n) instead of O(n²) or O(n·k).
 *  ✔ It is a special two-pointers pattern: l and r BOTH move only to
 *    the RIGHT.
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  FIXED-SIZE WINDOW                                                   ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Window size is always k. Each step: add a[r], remove a[r - k].
 *
 *        max sum of size 3 in [2, 1, 5, 1, 3, 2]
 *
 *        window        enters   leaves   sum
 *        ───────────   ──────   ──────   ────
 *        [2 1 5]                          8
 *          [1 5 1]       1        2       7
 *            [5 1 3]     3        1       9  ◄ max
 *              [1 3 2]   2        5       6
 *
 *        brute force: recompute each sum → O(n · k)
 *        window     : one add + one remove → O(n)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  VARIABLE-SIZE WINDOW                                                ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ r moves right one step at a time (EXPAND). While the window
 *    breaks the rule, move l right (SHRINK). Record the answer when the
 *    window is valid.
 *
 *        for (r = 0; r < n; r++) {
 *            add a[r] to the window
 *            while (window is NOT valid) remove a[l++]
 *            answer = best(answer, r - l + 1)       // LONGEST
 *        }
 *
 *  ✔ For SHORTEST windows, flip it: while the window IS valid, record
 *    the answer and shrink.
 *
 *        longest substring without repeats in "abcabcbb"
 *
 *        r   char   window     repeat?   action          best
 *        ─   ────   ────────   ───────   ─────────────   ────
 *        0   a      a          no                         1
 *        1   b      ab         no                         2
 *        2   c      abc        no                         3
 *        3   a      abca       YES       drop 'a' → bca   3
 *        4   b      bcab       YES       drop 'b' → cab   3
 *        ...                                              3
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  WHY IT WORKS  (the key condition)                                   ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ The window trick needs MONOTONIC behaviour:
 *        making the window BIGGER can only make it "more invalid"
 *        making it SMALLER can only make it "more valid"
 *  ✔ True for: sums of POSITIVE numbers, counts of distinct chars,
 *    number of zeros, repeats...
 *  ✘ FALSE for sums with NEGATIVE numbers (adding can decrease the sum)
 *    → use prefix sum + hash map (01_Array/15)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   4)  THE "AT MOST K" TRICK  (for "exactly K" counting)                   ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Counting windows with EXACTLY k of something is hard directly.
 *    Counting windows with AT MOST k is easy (each r adds r - l + 1
 *    windows ending at r). Then:
 *
 *        exactly(k) = atMost(k) - atMost(k - 1)
 *
 *        atMost(2) counts windows with 0, 1 or 2 distinct
 *        atMost(1) counts windows with 0 or 1 distinct
 *        difference = windows with EXACTLY 2 distinct ✔
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   5)  WHEN TO USE / WHEN NOT                                              ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   USE SLIDING WINDOW WHEN                DON'T, USE INSTEAD
 *   ─────────────────────────────────────  ───────────────────────────
 *   contiguous subarray / substring        subsequence (gaps) → DP
 *   "longest / shortest / count" with a    sum = k with negatives
 *   rule (distinct, sum >= x, repeats)     → prefix sum + hash map
 *   fixed size k window stats              max of every window → deque
 *                                          (13_Heap/34)
 */


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Fixed window ->  max sum of any subarray of size k
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {

    vector<int> a = {2, 1, 5, 1, 3, 2};
    int k = 3, sum = 0, best = 0;
    for (int r = 0; r < (int)a.size(); r++) {
        sum += a[r];                        // enter
        if (r >= k) sum -= a[r - k];        // leave
        if (r >= k - 1) best = max(best, sum);
    }
    cout << best << endl;                   // 9

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Variable window (longest) ->  longest subarray with sum <= S
│  ✔ All numbers are positive, so shrinking always lowers the sum
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {

    vector<int> a = {3, 1, 2, 1, 4, 1, 1};
    int S = 5, l = 0, sum = 0, best = 0;
    for (int r = 0; r < (int)a.size(); r++) {
        sum += a[r];
        while (sum > S) sum -= a[l++];      // shrink until valid
        best = max(best, r - l + 1);
    }
    cout << best << endl;                   // 3  ([1, 2, 1])

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Variable window (shortest) ->  shortest subarray with sum >= S
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <climits>
#include <algorithm>
using namespace std;

int main() {

    vector<int> a = {2, 3, 1, 2, 4, 3};
    int S = 7, l = 0, sum = 0, best = INT_MAX;
    for (int r = 0; r < (int)a.size(); r++) {
        sum += a[r];
        while (sum >= S) {                  // valid → record + shrink
            best = min(best, r - l + 1);
            sum -= a[l++];
        }
    }
    cout << best << endl;                   // 2  ([4, 3])

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Why negatives break the window ->  [5, -3, 4], want sum >= 6
│  ✔ The window would drop 5 too early; the true answer uses all three
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {

    vector<int> a = {5, -3, 4};
    // brute force: subarray sums
    for (int i = 0; i < 3; i++) {
        int s = 0;
        for (int j = i; j < 3; j++) {
            s += a[j];
            cout << "[" << i << ".." << j << "]=" << s << " ";
        }
    }
    cout << endl;   // [0..0]=5 [0..1]=2 [0..2]=6 [1..1]=-3 [1..2]=1 [2..2]=4
    // sum goes 5 → 2 → 6: adding made it SMALLER, then bigger again,
    // so "shrink while too big / grow while too small" is not safe

    return 0;
}
