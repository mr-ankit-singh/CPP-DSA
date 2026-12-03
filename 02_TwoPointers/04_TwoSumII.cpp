/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                      04.  TWO SUM II  (sorted array)                      ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Opposite ends               Source : LeetCode 167
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ The array is SORTED. Return the 1-based indexes of the two
 *    numbers that add up to target. Use O(1) extra space.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        numbers = [2, 7, 11, 15],  target = 9   → [1, 2]
 *
 *  How to identify  (WHY TWO POINTERS?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : SORTED + "two numbers sum to" + "O(1) space"
 *  ✔ Reason  : sum too small → only moving l RIGHT makes it bigger;
 *    sum too big → only moving r LEFT makes it smaller. Every step
 *    throws away one value that can never be in the answer.
 *  ✔ Compare : unsorted version (01_Array/07) needs a hash map (O(n)
 *    space). Sorted input lets us drop the map.
 *
 *        [ 2   7   11   15 ]
 *          l             r    2 + 15 = 17 > 9  → r--
 *          l        r         2 + 11 = 13 > 9  → r--
 *          l    r             2 + 7  = 9  ✔    → [1, 2]
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME          SPACE
 *   ───────────────────────────────  ────────────  ──────
 *   1. for each i, binary search     O(n log n)    O(1)
 *      target - a[i]
 *   2. two pointers  (best)          O(n)          O(1)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Binary search ->  for each i, look for target - a[i] to its right
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

vector<int> twoSum(const vector<int>& a, int target) {
    for (int i = 0; i < (int)a.size(); i++) {
        auto it = lower_bound(a.begin() + i + 1, a.end(), target - a[i]);
        if (it != a.end() && *it == target - a[i])
            return {i + 1, int(it - a.begin()) + 1};
    }
    return {};
}

int main() {

    auto r = twoSum({2, 7, 11, 15}, 9);
    cout << r[0] << " " << r[1] << endl;    // 1 2

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Two pointers (BEST) ->  too small: l++, too big: r--
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

vector<int> twoSum(const vector<int>& a, int target) {
    int l = 0, r = a.size() - 1;
    while (l < r) {
        int s = a[l] + a[r];
        if (s == target) return {l + 1, r + 1};
        if (s < target) l++;
        else r--;
    }
    return {};
}

int main() {

    auto r1 = twoSum({2, 7, 11, 15}, 9);
    auto r2 = twoSum({2, 3, 4}, 6);
    auto r3 = twoSum({-1, 0}, -1);
    cout << r1[0] << " " << r1[1] << endl;  // 1 2
    cout << r2[0] << " " << r2[1] << endl;  // 1 3
    cout << r3[0] << " " << r3[1] << endl;  // 1 2

    return 0;
}
