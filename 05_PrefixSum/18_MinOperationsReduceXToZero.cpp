/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                18.  MINIMUM OPERATIONS TO REDUCE X TO ZERO                ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : flip it → longest MIDDLE subarray with sum total - x
 *  Source  : LeetCode 1658
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Each operation removes the leftmost OR rightmost element and
 *    subtracts it from x. Minimum operations to make x exactly 0
 *    (-1 if impossible). All nums are positive.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        [1, 1, 4, 2, 3],     x = 5    → 2    (take 2 and 3 from right)
 *        [5, 6, 7, 8, 9],     x = 4    → -1
 *        [3, 2, 20, 1, 1, 3], x = 10   → 5    (3, 2 left + 1, 1, 3 right)
 *
 *  How to identify  (WHY FLIP TO THE MIDDLE?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "remove from BOTH ends" — hard to handle two ends
 *  ✔ Reason  : what we remove is a prefix + a suffix. What STAYS is a
 *    contiguous middle part with sum = total - x. Fewest removals =
 *    LONGEST middle with that sum → "longest subarray with sum k"
 *    (file 04), answer = n - longest.
 *
 *        [3, 2, 20, 1, 1, 3]   total 30, x 10 → middle sum must be 20
 *
 *         removed     kept       removed
 *        ├─3──2─┤├───20───┤├─1──1──3─┤
 *                 length 1 → answer 6 - 1 = 5 ✔
 *
 *  ✔ All positive → sliding window also finds the longest window with
 *    sum exactly k (shrink while sum > k)
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME      SPACE
 *   ───────────────────────────────  ────────  ──────
 *   1. try every (left count,        O(n²)     O(1)
 *      right count) with prefix sums
 *   2. longest middle, prefix + map  O(n)      O(n)
 *   3. longest middle, sliding win.  O(n)      O(1)
 */


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Longest middle with sum total - x ->  prefix + first index map
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <unordered_map>
#include <numeric>
#include <algorithm>
using namespace std;

int minOperations(const vector<int>& a, int x) {
    long long target = accumulate(a.begin(), a.end(), 0LL) - x;
    if (target < 0) return -1;
    unordered_map<long long, int> first{{0, -1}};
    long long P = 0;
    int longest = -1;
    for (int j = 0; j < (int)a.size(); j++) {
        P += a[j];
        auto it = first.find(P - target);
        if (it != first.end()) longest = max(longest, j - it->second);
        if (!first.count(P)) first[P] = j;
    }
    return longest == -1 ? -1 : (int)a.size() - longest;
}

int main() {

    cout << minOperations({1, 1, 4, 2, 3}, 5) << " "
         << minOperations({5, 6, 7, 8, 9}, 4) << " "
         << minOperations({3, 2, 20, 1, 1, 3}, 10) << endl;    // 2 -1 5

    return 0;
}


/*
┌── Approach 3 ─────────────────────────────────────────────────────────────┐
│  Sliding window (all positive) ->  longest window with sum == target
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <numeric>
#include <algorithm>
using namespace std;

int minOperations(const vector<int>& a, int x) {
    long long target = accumulate(a.begin(), a.end(), 0LL) - x;
    if (target < 0) return -1;
    long long sum = 0;
    int l = 0, longest = -1;
    for (int r = 0; r < (int)a.size(); r++) {
        sum += a[r];
        while (sum > target) sum -= a[l++];
        if (sum == target) longest = max(longest, r - l + 1);
    }
    return longest == -1 ? -1 : (int)a.size() - longest;
}

int main() {

    cout << minOperations({1, 1, 4, 2, 3}, 5) << " "
         << minOperations({5, 6, 7, 8, 9}, 4) << " "
         << minOperations({3, 2, 20, 1, 1, 3}, 10) << " "
         << minOperations({1, 1}, 2) << endl;      // 2 -1 5 2

    return 0;
}
