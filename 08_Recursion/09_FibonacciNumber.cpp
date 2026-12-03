/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                           09.  FIBONACCI NUMBER                           ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Tree recursion → memo       Source : LeetCode 509
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ F(0) = 0, F(1) = 1, F(n) = F(n-1) + F(n-2). Return F(n).
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        n    : 0  1  2  3  4  5  6  7   8   9   10
 *        F(n) : 0  1  1  2  3  5  8  13  21  34  55
 *
 *  How to identify  (WHY RECURSION?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : the definition itself is recursive (2 smaller calls)
 *  ✔ Lesson  : this is THE example of why plain recursion can be very
 *    slow, and how MEMOIZATION fixes it → the bridge to DP
 *
 *  Recursion tree of F(5)  (repeated work marked)
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *                                  F(5)
 *                       /                      \
 *                  F(4)                          F(3) ◄ again
 *               /        \                     /      \
 *           F(3)          F(2) ◄ again      F(2)      F(1)
 *          /    \        /    \            /    \
 *       F(2)   F(1)   F(1)   F(0)       F(1)   F(0)
 *      /    \
 *    F(1)  F(0)
 *
 *        F(3) computed 2 times, F(2) 3 times → 15 calls for n = 5
 *        F(40) → over 300 million calls!
 *
 *  With MEMO (remember answers): each F(k) is computed ONCE
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        F(5) → F(4) → F(3) → F(2) → F(1), F(0)
 *                              ↑      F(2) is now in memo → reuse
 *                       ↑ F(3) in memo → reuse
 *        only n + 1 real computations → O(n)
 *
 *        memo after F(5):  [0, 1, 1, 2, 3, 5]
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME        SPACE
 *   ───────────────────────────────  ──────────  ──────────
 *   1. plain recursion               O(2^n)      O(n)
 *   2. recursion + memo (top-down)   O(n)        O(n)
 *   3. table (bottom-up)             O(n)        O(n)
 *   4. two variables                 O(n)        O(1)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Plain recursion ->  exactly the definition (exponential!)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
using namespace std;

int fib(int n) {
    if (n <= 1) return n;
    return fib(n - 1) + fib(n - 2);
}

int main() {

    cout << fib(10) << endl;                // 55

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Memoization ->  store each answer the first time, reuse after
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

vector<long long> memo;

long long fib(int n) {
    if (n <= 1) return n;
    if (memo[n] != -1) return memo[n];      // already known
    return memo[n] = fib(n - 1) + fib(n - 2);
}

int main() {

    int n = 50;
    memo.assign(n + 1, -1);
    cout << fib(n) << endl;                 // 12586269025

    return 0;
}


/*
┌── Approach 3 ─────────────────────────────────────────────────────────────┐
│  Bottom-up table ->  fill dp[0], dp[1], dp[2] ... in order
│
│        i     : 0  1  2  3  4  5
│        dp[i] : 0  1  1  2  3  5      dp[i] = dp[i-1] + dp[i-2]
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {

    int n = 10;
    vector<long long> dp(n + 1);
    dp[0] = 0; dp[1] = 1;
    for (int i = 2; i <= n; i++) dp[i] = dp[i - 1] + dp[i - 2];
    cout << dp[n] << endl;                  // 55

    return 0;
}


/*
┌── Approach 4 ─────────────────────────────────────────────────────────────┐
│  Two variables (BEST) ->  only the last two values are ever needed
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
using namespace std;

int main() {

    int n = 10;
    long long prev2 = 0, prev1 = 1;         // F(0), F(1)
    for (int i = 2; i <= n; i++) {
        long long cur = prev1 + prev2;
        prev2 = prev1;
        prev1 = cur;
    }
    cout << (n == 0 ? 0 : prev1) << endl;   // 55

    return 0;
}
