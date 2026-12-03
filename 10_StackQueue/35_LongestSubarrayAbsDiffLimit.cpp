/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║             35.  ★ LONGEST SUBARRAY WITH |max - min| <= LIMIT             ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Sliding window + TWO monotonic deques  Source : LC 1438
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Longest contiguous subarray where (max - min) <= limit
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        nums = [8, 2, 4, 7],          limit = 4   → 2   ([2,4] / [4,7])
 *        nums = [10, 1, 2, 4, 7, 2],   limit = 5   → 4   ([2,4,7,2])
 *
 *  How to identify  (WHY TWO DEQUES?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "longest window" + condition on BOTH max and min of
 *    the window → variable sliding window, and we need the window's
 *    max AND min quickly as it grows / shrinks
 *  ✔ Reason  :
 *        maxDq = DECREASING deque → front = window max   (file 24)
 *        minDq = INCREASING deque → front = window min
 *    grow right; while max - min > limit → move left, and pop a front
 *    if its index fell out of the window.
 *
 *        maxDq front                  minDq front
 *          ↓                            ↓
 *        [ 7, 4, 2 ]  values ↓        [ 2, 4, 7 ]  values ↑
 *
 *  Window trace  (nums = [10, 1, 2, 4, 7, 2], limit = 5)
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        r  val  maxDq (vals)  minDq (vals)  max-min  shrink   window  len
 *        ─  ───  ────────────  ────────────  ───────  ───────  ──────  ───
 *        0  10   [10]          [10]           0       -        0..0     1
 *        1   1   [10,1]        [1]            9       l=1      1..1     1
 *                [1]  (10 out)
 *        2   2   [2]           [1,2]          1       -        1..2     2
 *        3   4   [4]           [1,2,4]        3       -        1..3     3
 *        4   7   [7]           [1,2,4,7]      6       l=2      2..4     3
 *                              [2,4,7] (1 out)  → 5
 *        5   2   [7,2]         [2,2]          5       -        2..5     4 ★
 *
 *        best = 4 ✔
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME         SPACE
 *   ───────────────────────────────  ───────────  ──────
 *   1. every start, running max/min  O(n²)        O(1)
 *   2. window + multiset             O(n log n)   O(n)
 *   3. window + two deques (best)    O(n)         O(n)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Brute force ->  fix the start, extend while max - min <= limit
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int longest(const vector<int>& a, int limit) {
    int best = 0;
    for (int i = 0; i < (int)a.size(); i++) {
        int mx = a[i], mn = a[i];
        for (int j = i; j < (int)a.size(); j++) {
            mx = max(mx, a[j]);
            mn = min(mn, a[j]);
            if (mx - mn > limit) break;
            best = max(best, j - i + 1);
        }
    }
    return best;
}

int main() {

    cout << longest({8, 2, 4, 7}, 4) << " "
         << longest({10, 1, 2, 4, 7, 2}, 5) << endl;    // 2 4

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Sliding window + multiset ->  begin() = min, rbegin() = max
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <set>
#include <algorithm>
using namespace std;

int longest(const vector<int>& a, int limit) {
    multiset<int> win;
    int l = 0, best = 0;
    for (int r = 0; r < (int)a.size(); r++) {
        win.insert(a[r]);
        while (*win.rbegin() - *win.begin() > limit)
            win.erase(win.find(a[l++]));    // erase ONE copy
        best = max(best, r - l + 1);
    }
    return best;
}

int main() {

    cout << longest({8, 2, 4, 7}, 4) << " "
         << longest({10, 1, 2, 4, 7, 2}, 5) << endl;    // 2 4

    return 0;
}


/*
┌── Approach 3 ─────────────────────────────────────────────────────────────┐
│  Two monotonic deques (BEST) ->  max deque + min deque, O(n)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <deque>
#include <algorithm>
using namespace std;

int longestSubarray(const vector<int>& a, int limit) {
    deque<int> mx, mn;                      // indexes
    int l = 0, best = 0;
    for (int r = 0; r < (int)a.size(); r++) {
        while (!mx.empty() && a[mx.back()] <= a[r]) mx.pop_back();
        while (!mn.empty() && a[mn.back()] >= a[r]) mn.pop_back();
        mx.push_back(r);
        mn.push_back(r);
        while (a[mx.front()] - a[mn.front()] > limit) {
            l++;                            // shrink from the left
            if (mx.front() < l) mx.pop_front();
            if (mn.front() < l) mn.pop_front();
        }
        best = max(best, r - l + 1);
    }
    return best;
}

int main() {

    cout << longestSubarray({8, 2, 4, 7}, 4) << endl;           // 2
    cout << longestSubarray({10, 1, 2, 4, 7, 2}, 5) << endl;    // 4
    cout << longestSubarray({4, 2, 2, 2, 4, 4, 2, 2}, 0) << endl;  // 3

    return 0;
}
