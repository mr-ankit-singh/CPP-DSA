/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                   DYNAMIC PROGRAMMING  —  INTRODUCTION                    ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  What is DP? (one line)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ DP = solve each SMALL subproblem ONCE, SAVE its answer, and build
 *    bigger answers from the saved ones.
 *  ✔ "Those who cannot remember the past are condemned to repeat it."
 *
 *  Real-life picture
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        Teacher writes  1+1+1+1+1+1+1+1 = ?   You count: 8.
 *        Teacher adds one more  +1  at the end:  = ?
 *        You instantly say 9 — you REMEMBERED 8 and added 1.
 *        That is DP. Recounting from scratch is plain recursion.
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  THE TWO CONDITIONS FOR DP                                           ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ (A) OVERLAPPING SUBPROBLEMS — the same smaller problem is needed
 *    again and again
 *
 *                              fib(5)
 *                       /                \
 *                  fib(4)                 fib(3) ◄─┐
 *                /        \              /     \   │ SAME
 *           fib(3) ◄──┐   fib(2) ◄┐   fib(2)◄┐ fib(1)
 *           /    \    │    / \     │   / \    │
 *       fib(2)◄ fib(1)│   ...      │  ...     │
 *                     └─ computed again and again ─┘
 *
 *  ✔ (B) OPTIMAL SUBSTRUCTURE — the best answer for the big problem is
 *    made from best answers of smaller problems
 *        shortest path A→C through B = shortest A→B + shortest B→C
 *        min coins for 11 = 1 + min coins for (11 - some coin)
 *
 *  ✔ (A) without (B) → just memoize a calculation
 *  ✔ (B) without (A) → divide & conquer (merge sort: halves never
 *    repeat) — no table needed
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  THE BIG IDEA IN ONE PICTURE                                         ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        plain recursion                   with a memo table
 *
 *        fib(5) asks fib(4), fib(3)        fib(5) asks fib(4), fib(3)
 *        fib(4) asks fib(3), fib(2)        fib(4) asks fib(3), fib(2)
 *        fib(3) asks fib(2), fib(1)        fib(3) asks fib(2), fib(1)
 *        fib(2) asks fib(1), fib(0)        fib(2) asks fib(1), fib(0)
 *        fib(3) AGAIN → asks again ...     fib(3) → look up memo[3] ✔
 *        fib(2) AGAIN → asks again ...     fib(2) → look up memo[2] ✔
 *
 *        15 calls → 2^n growth             9 calls → linear growth
 *
 *        memo table after fib(5):
 *        n      :  0   1   2   3   4   5
 *        memo[n]:  0   1   1   2   3   5
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  DP vs RECURSION vs GREEDY vs DIVIDE & CONQUER                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   METHOD             IDEA                          EXAMPLE
 *   ─────────────────  ────────────────────────────  ────────────────────
 *   plain recursion    break into smaller, no saving fib (slow)
 *   divide & conquer   break into INDEPENDENT parts  merge sort
 *                      (no repeats)
 *   DP                 break into OVERLAPPING parts, coin change, LCS,
 *                      save answers                  knapsack
 *   greedy             take the best-looking choice  coin change with
 *                      now, never look back          1,2,5,10 (works);
 *                                                    with 1,3,4 (fails)
 *
 *  ✔ Greedy fails example: coins [1, 3, 4], amount 6
 *        greedy: 4 + 1 + 1 = 3 coins      DP: 3 + 3 = 2 coins ✔
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   4)  WHERE DP IS USED                                                    ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Shortest / cheapest paths (Bellman-Ford, Floyd are DP)
 *  ✔ Text: spell check (edit distance), diff tools (LCS), DNA matching
 *  ✔ Resource planning: knapsack (budget, cargo, CPU time)
 *  ✔ Finance: best time to buy / sell with rules
 *  ✔ Games: counting ways, optimal play
 *  ✔ Compilers / AI: parsing, Viterbi (speech recognition)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   5)  WHERE NOT TO USE DP                                                 ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✘ Subproblems never repeat              → plain recursion / D&C
 *  ✘ A greedy choice is PROVABLY optimal   → greedy (simpler, faster)
 *  ✘ Need to LIST all solutions            → backtracking (DP counts,
 *                                            it doesn't list)
 *  ✘ State is too big (e.g. 2^40 states)   → find a smarter state or
 *                                            another method
 */


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Plain recursion vs memo ->  count calls for fib(30)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

long long callsPlain = 0, callsMemo = 0;
vector<long long> memo;

long long fibPlain(int n) {
    callsPlain++;
    if (n <= 1) return n;
    return fibPlain(n - 1) + fibPlain(n - 2);
}

long long fibMemo(int n) {
    callsMemo++;
    if (n <= 1) return n;
    if (memo[n] != -1) return memo[n];
    return memo[n] = fibMemo(n - 1) + fibMemo(n - 2);
}

int main() {

    int n = 30;
    memo.assign(n + 1, -1);
    cout << fibPlain(n) << " in " << callsPlain << " calls" << endl;
    // 832040 in 2692537 calls
    cout << fibMemo(n) << " in " << callsMemo << " calls" << endl;
    // 832040 in 59 calls

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Greedy fails, DP works ->  coins [1, 3, 4], amount 6
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>
using namespace std;

int main() {

    vector<int> coins = {1, 3, 4};
    int amount = 6;

    // greedy: always the biggest coin that fits
    int left = amount, greedyCount = 0;
    for (int i = coins.size() - 1; i >= 0; i--)
        while (left >= coins[i]) { left -= coins[i]; greedyCount++; }

    // DP: dp[a] = min coins for amount a
    vector<int> dp(amount + 1, INT_MAX);
    dp[0] = 0;
    for (int a = 1; a <= amount; a++)
        for (int c : coins)
            if (c <= a && dp[a - c] != INT_MAX)
                dp[a] = min(dp[a], dp[a - c] + 1);

    cout << "greedy: " << greedyCount << "  dp: " << dp[amount] << endl;
    // greedy: 3  dp: 2

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Remembering = speed ->  how many ways to climb n stairs (1 or 2 steps)
│  ✔ dp[i] = dp[i-1] + dp[i-2]; each value computed once
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {

    int n = 10;
    vector<long long> dp(n + 1);
    dp[0] = 1; dp[1] = 1;
    for (int i = 2; i <= n; i++) dp[i] = dp[i - 1] + dp[i - 2];
    for (int i = 0; i <= n; i++) cout << dp[i] << " ";
    cout << endl;                   // 1 1 2 3 5 8 13 21 34 55 89

    return 0;
}
