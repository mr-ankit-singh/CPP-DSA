/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                      07.  MINIMUM SIZE SUBARRAY SUM                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Variable window (shortest)  Source : LeetCode 209
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ All numbers POSITIVE. Return the length of the SHORTEST
 *    contiguous subarray with sum >= target (0 if none).
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        target = 7,  a = [2, 3, 1, 2, 4, 3]     → 2   ([4, 3])
 *
 *  How to identify  (WHY SLIDING WINDOW?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "minimum length subarray", "sum >= target", POSITIVE
 *  ✔ Reason  : positive numbers → bigger window = bigger sum
 *    (monotonic). Grow r until sum >= target (valid), then shrink l as
 *    much as possible WHILE still valid, recording the length.
 *
 *        r  add  window            sum   valid? → shrink        best
 *        ─  ───  ───────────────   ───   ─────────────────────   ────
 *        0   2   [2]                2    no
 *        1   3   [2 3]              5    no
 *        2   1   [2 3 1]            6    no
 *        3   2   [2 3 1 2]          8    yes → len 4, drop 2      4
 *        4   4   [3 1 2 4]         10    yes → len 4, drop 3      4
 *                [1 2 4]            7    yes → len 3, drop 1      3
 *        5   3   [2 4 3]            9    yes → len 3, drop 2      3
 *                [4 3]              7    yes → len 2, drop 4      2 ✔
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME          SPACE
 *   ───────────────────────────────  ────────────  ──────
 *   1. all subarrays                 O(n²)         O(1)
 *   2. prefix sum + binary search    O(n log n)    O(n)
 *   3. sliding window  (best)        O(n)          O(1)
 */


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Prefix + binary search ->  for each start, first end with enough sum
│  ✔ prefix is increasing (positive numbers) → lower_bound works
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <climits>
#include <algorithm>
using namespace std;

int main() {

    vector<int> a = {2, 3, 1, 2, 4, 3};
    int target = 7, n = a.size(), best = INT_MAX;
    vector<long long> pre(n + 1, 0);
    for (int i = 0; i < n; i++) pre[i + 1] = pre[i] + a[i];
    for (int i = 0; i < n; i++) {
        auto it = lower_bound(pre.begin(), pre.end(), pre[i] + target);
        if (it != pre.end()) best = min(best, int(it - pre.begin()) - i);
    }
    cout << (best == INT_MAX ? 0 : best) << endl;   // 2

    return 0;
}


/*
┌── Approach 3 ─────────────────────────────────────────────────────────────┐
│  Sliding window (BEST) ->  while (sum >= target) record, shrink
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <climits>
#include <algorithm>
using namespace std;

int minSubArrayLen(int target, const vector<int>& a) {
    int l = 0, sum = 0, best = INT_MAX;
    for (int r = 0; r < (int)a.size(); r++) {
        sum += a[r];
        while (sum >= target) {
            best = min(best, r - l + 1);
            sum -= a[l++];
        }
    }
    return best == INT_MAX ? 0 : best;
}

int main() {

    cout << minSubArrayLen(7, {2, 3, 1, 2, 4, 3}) << endl;      // 2
    cout << minSubArrayLen(4, {1, 4, 4}) << endl;               // 1
    cout << minSubArrayLen(11, {1, 1, 1, 1, 1, 1}) << endl;     // 0

    return 0;
}
