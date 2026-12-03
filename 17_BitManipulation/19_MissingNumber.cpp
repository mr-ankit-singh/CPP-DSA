/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                            19.  MISSING NUMBER                            ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : XOR indexes with values  Source : LeetCode 268
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ nums has n DISTINCT numbers from the range 0..n. One number of
 *    that range is missing. Find it.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        nums = [3, 0, 1]             n = 3   → 2
 *        nums = [9,6,4,2,3,5,7,0,1]   n = 9   → 8
 *
 *  How to identify  (WHY XOR?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "range 0..n / 1..n, one missing (or one extra)"
 *  ✔ Reason  : XOR all numbers 0..n AND all values in nums. Every
 *    number that is present appears TWICE → cancels. The missing one
 *    appears only once (from the range) → it stays.
 *
 *        range :  0  1  2  3
 *        nums  :  3  0  1
 *                 ──────────
 *        pairs :  0↔0  1↔1  3↔3   cancel,   2 has no partner → 2 ✔
 *
 *  ✔ Trick: use the INDEXES 0..n-1 plus n itself as "the range"
 *
 *        x = n
 *        for each i: x ^= i ^ nums[i]
 *
 *        i   nums[i]   x after          (n = 3, start x = 3)
 *        ─   ───────   ───────────────
 *        0      3      3 ^ 0 ^ 3 = 0
 *        1      0      0 ^ 1 ^ 0 = 1
 *        2      1      1 ^ 2 ^ 1 = 2   → 2 ✔
 *
 *  ✔ Sum way: n(n+1)/2 - sum(nums) also works, but can overflow for
 *    huge n. XOR never overflows.
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME         SPACE
 *   ───────────────────────────────  ───────────  ──────
 *   1. sort, find the first gap      O(n log n)   O(1)
 *   2. sum formula                   O(n)         O(1)
 *   3. XOR index ^ value  (best)     O(n)         O(1)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Sort ->  the first index where nums[i] != i is the answer
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int missingNumber(vector<int> a) {
    sort(a.begin(), a.end());
    for (int i = 0; i < (int)a.size(); i++)
        if (a[i] != i) return i;
    return a.size();
}

int main() {

    cout << missingNumber({3, 0, 1}) << " "
         << missingNumber({9, 6, 4, 2, 3, 5, 7, 0, 1}) << endl;    // 2 8

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Sum formula ->  expected - actual (use long long)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int missingNumber(const vector<int>& a) {
    long long n = a.size(), sum = 0;
    for (int x : a) sum += x;
    return n * (n + 1) / 2 - sum;
}

int main() {

    cout << missingNumber({3, 0, 1}) << " "
         << missingNumber({9, 6, 4, 2, 3, 5, 7, 0, 1}) << endl;    // 2 8

    return 0;
}


/*
┌── Approach 3 ─────────────────────────────────────────────────────────────┐
│  XOR (BEST) ->  start with n, XOR every index and every value
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int missingNumber(const vector<int>& a) {
    int x = a.size();
    for (int i = 0; i < (int)a.size(); i++) x ^= i ^ a[i];
    return x;
}

int main() {

    cout << missingNumber({3, 0, 1}) << endl;                     // 2
    cout << missingNumber({9, 6, 4, 2, 3, 5, 7, 0, 1}) << endl;   // 8
    cout << missingNumber({0, 1}) << endl;                        // 2

    return 0;
}
