/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                      16.  BINARY SUBARRAYS WITH SUM                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : atMost trick / prefix hash  Source : LeetCode 930
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Binary array (0s and 1s). Count the subarrays whose sum is
 *    exactly goal.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        a = [1, 0, 1, 0, 1],  goal = 2
 *
 *        [1,0,1]  [1,0,1,0]  [0,1,0,1]  [1,0,1]     → 4
 *         0..2      0..3       1..4      2..4
 *
 *  How to identify  (WHY SLIDING WINDOW?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "count subarrays with sum EXACTLY goal", values >= 0
 *  ✔ Reason  : all values are 0/1 (non-negative) → "sum <= goal" is
 *    monotonic → count with a window. Then
 *        exactly(goal) = atMost(goal) - atMost(goal - 1)
 *  ✔ Same as file 14, only the rule changes (sum instead of distinct)
 *  ✔ Prefix sum + hash map (01_Array/15) also works, and handles negatives
 *
 *        atMost(2) = 14,  atMost(1) = 10   → 14 - 10 = 4 ✔
 *
 *  ✔ Same pattern: "count subarrays with exactly k odd numbers"
 *    (turn odd → 1, even → 0)
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME      SPACE
 *   ───────────────────────────────  ────────  ──────
 *   1. every subarray                O(n²)     O(1)
 *   2. prefix sum + hash map         O(n)      O(n)
 *   3. atMost(goal) - atMost(goal-1) O(n)      O(1)
 */


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Prefix sum + hash map ->  count[prefix - goal]
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <unordered_map>
using namespace std;

int main() {

    vector<int> a = {1, 0, 1, 0, 1};
    int goal = 2, sum = 0, ans = 0;
    unordered_map<int, int> seen = {{0, 1}};
    for (int x : a) {
        sum += x;
        if (seen.count(sum - goal)) ans += seen[sum - goal];
        seen[sum]++;
    }
    cout << ans << endl;                    // 4

    return 0;
}


/*
┌── Approach 3 ─────────────────────────────────────────────────────────────┐
│  atMost trick (O(1) space) ->  window with sum <= g, add r - l + 1
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int atMost(const vector<int>& a, int g) {
    if (g < 0) return 0;
    int l = 0, sum = 0, total = 0;
    for (int r = 0; r < (int)a.size(); r++) {
        sum += a[r];
        while (sum > g) sum -= a[l++];
        total += r - l + 1;
    }
    return total;
}

int main() {

    vector<int> a = {1, 0, 1, 0, 1};
    cout << atMost(a, 2) - atMost(a, 1) << endl;    // 4

    vector<int> z = {0, 0, 0, 0, 0};
    cout << atMost(z, 0) - atMost(z, -1) << endl;   // 15

    // exactly k odd numbers: [1,1,2,1,1], k = 3 → map odd → 1
    vector<int> nums = {1, 1, 2, 1, 1}, bits;
    for (int x : nums) bits.push_back(x % 2);
    cout << atMost(bits, 3) - atMost(bits, 2) << endl;  // 2

    return 0;
}
