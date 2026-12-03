/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                      13.  ★ COUNTING BITS  (0 .. n)                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : DP on bits  dp[i] = dp[i >> 1] + (i & 1)  Source : LC 338
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ For every i from 0 to n, return the number of 1s in binary of i
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        n = 5   → [0, 1, 1, 2, 1, 2]
 *
 *  How to identify  (WHY BITS + DP?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : popcount for a WHOLE RANGE 0..n → reuse smaller answers
 *  ✔ Idea 1  : i >> 1 is i WITHOUT its last bit, and it is SMALLER than
 *    i → its answer is already known. Add back the dropped bit.
 *
 *        dp[i] = dp[i >> 1] + (i & 1)
 *
 *          i = 13 = 1 1 0 1
 *          i >> 1 = 1 1 0      (= 6, dp[6] = 2)
 *          i & 1  =       1    (dropped bit)
 *          dp[13] = 2 + 1 = 3 ✔
 *
 *  ✔ Idea 2  : i & (i - 1) is i with its LOWEST 1 removed → one less 1
 *
 *        dp[i] = dp[i & (i - 1)] + 1
 *
 *          i = 12 = 1 1 0 0,  i & (i-1) = 1 0 0 0 = 8,  dp[8] = 1
 *          dp[12] = 1 + 1 = 2 ✔
 *
 *  DP table  (using dp[i >> 1] + (i & 1))
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        i   binary   i >> 1   dp[i >> 1]   i & 1   dp[i]
 *        ─   ──────   ──────   ──────────   ─────   ─────
 *        0   0000       0          -          0       0
 *        1   0001       0          0          1       1
 *        2   0010       1          1          0       1
 *        3   0011       1          1          1       2
 *        4   0100       2          1          0       1
 *        5   0101       2          1          1       2
 *        6   0110       3          2          0       2
 *        7   0111       3          2          1       3
 *        8   1000       4          1          0       1
 *
 *        notice: dp of an EVEN number = dp of its half
 *                (a 0 was just added at the end)
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME          SPACE
 *   ───────────────────────────────  ────────────  ──────
 *   1. popcount every i              O(n log n)    O(1) extra
 *   2. dp[i >> 1] + (i & 1)  (best)  O(n)          O(1) extra
 *   3. dp[i & (i - 1)] + 1           O(n)          O(1) extra
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Count bits of each number separately (Kernighan)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

vector<int> countBits(int n) {
    vector<int> ans(n + 1);
    for (int i = 0; i <= n; i++) {
        int x = i, c = 0;
        while (x) { x &= x - 1; c++; }
        ans[i] = c;
    }
    return ans;
}

int main() {

    for (int v : countBits(5)) cout << v << " ";
    cout << endl;                           // 0 1 1 2 1 2

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  DP with right shift (BEST) ->  dp[i] = dp[i >> 1] + (i & 1)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

vector<int> countBits(int n) {
    vector<int> dp(n + 1, 0);
    for (int i = 1; i <= n; i++)
        dp[i] = dp[i >> 1] + (i & 1);
    return dp;
}

int main() {

    for (int v : countBits(8)) cout << v << " ";
    cout << endl;                           // 0 1 1 2 1 2 2 3 1

    return 0;
}


/*
┌── Approach 3 ─────────────────────────────────────────────────────────────┐
│  DP with lowest-bit removal ->  dp[i] = dp[i & (i - 1)] + 1
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

vector<int> countBits(int n) {
    vector<int> dp(n + 1, 0);
    for (int i = 1; i <= n; i++)
        dp[i] = dp[i & (i - 1)] + 1;
    return dp;
}

int main() {

    for (int v : countBits(8)) cout << v << " ";
    cout << endl;                           // 0 1 1 2 1 2 2 3 1

    return 0;
}
