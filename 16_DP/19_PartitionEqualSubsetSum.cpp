/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                      19.  PARTITION EQUAL SUBSET SUM                      ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Subset sum (0/1 knapsack, bool)  Source : LeetCode 416
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Can the array be split into TWO groups with EQUAL sums?
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        [1, 5, 11, 5]  → true     {1, 5, 5} and {11}  (both 11)
 *        [1, 2, 3, 5]   → false    total 11 is odd
 *
 *  How to identify  (WHY DP?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "split into two equal parts", "pick a subset with sum X"
 *  ✔ Rephrase: total must be EVEN, and we need ONE subset with sum
 *    total / 2 (the rest automatically has the other half).
 *    → SUBSET SUM = 0/1 knapsack where "value" is just reachable or not.
 *
 *        total = 22 → target = 11 → is there a subset summing to 11?
 *
 *  STATE + RECURRENCE
 *  ────────────────────────────────────────────────────────────────────────────
 *        dp[i][s] = true if some subset of the first i numbers sums to s
 *        dp[i][s] = dp[i-1][s]                  (skip number i)
 *                OR dp[i-1][s - a[i-1]]         (take it, if s >= a)
 *        base  : dp[i][0] = true (empty subset)
 *        answer: dp[n][target]
 *
 *  1D table, number by number  ([1, 5, 11, 5], target 11)
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        s →            0  1  2  3  4  5  6  7  8  9  10 11
 *        start          T  .  .  .  .  .  .  .  .  .  .  .
 *        + 1            T  T  .  .  .  .  .  .  .  .  .  .
 *        + 5            T  T  .  .  .  T  T  .  .  .  .  .
 *        + 11           T  T  .  .  .  T  T  .  .  .  .  T  ◄ 11 alone
 *        + 5            T  T  .  .  .  T  T  .  .  .  T  T
 *                                                         ▲ dp[11] = T ✔
 *
 *        (T = this sum can be made; loop s BACKWARDS so each number is
 *         used once — same rule as 0/1 knapsack)
 *
 *  Approaches  (n numbers, S = target)
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME        SPACE
 *   ───────────────────────────────  ──────────  ──────────
 *   1. recursion (take / skip)       O(2^n)      O(n)
 *   2. memoization                   O(n × S)    O(n × S)
 *   3. 2D tabulation                 O(n × S)    O(n × S)
 *   4. 1D bool, s backwards          O(n × S)    O(S)
 *   5. bitset trick                  O(n × S/64) O(S)
 */


/*
┌── Version 1 ──────────────────────────────────────────────────────────────┐
│  Recursion ->  f(i, s): can numbers i.. make s?
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <numeric>
using namespace std;

vector<int> a = {1, 5, 11, 5};

bool f(int i, int s) {
    if (s == 0) return true;
    if (i == (int)a.size() || s < 0) return false;
    return f(i + 1, s - a[i]) || f(i + 1, s);   // take or skip
}

int main() {

    int total = accumulate(a.begin(), a.end(), 0);
    cout << boolalpha << (total % 2 == 0 && f(0, total / 2)) << endl;  // true

    return 0;
}


/*
┌── Version 2 ──────────────────────────────────────────────────────────────┐
│  Memoization ->  memo[i][s]: -1 unknown, 0 false, 1 true
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <numeric>
using namespace std;

vector<int> a = {1, 2, 3, 5};
vector<vector<int>> memo;

bool f(int i, int s) {
    if (s == 0) return true;
    if (i == (int)a.size() || s < 0) return false;
    if (memo[i][s] != -1) return memo[i][s];
    memo[i][s] = f(i + 1, s - a[i]) || f(i + 1, s);
    return memo[i][s];
}

int main() {

    int total = accumulate(a.begin(), a.end(), 0);
    bool ok = false;
    if (total % 2 == 0) {
        memo.assign(a.size(), vector<int>(total / 2 + 1, -1));
        ok = f(0, total / 2);
    }
    cout << boolalpha << ok << endl;        // false

    return 0;
}


/*
┌── Version 3 ──────────────────────────────────────────────────────────────┐
│  2D tabulation ->  dp[i][s]
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <numeric>
using namespace std;

int main() {

    vector<int> a = {1, 5, 11, 5};
    int total = accumulate(a.begin(), a.end(), 0);
    if (total % 2) { cout << "false" << endl; return 0; }
    int S = total / 2, n = a.size();
    vector<vector<bool>> dp(n + 1, vector<bool>(S + 1, false));
    for (int i = 0; i <= n; i++) dp[i][0] = true;
    for (int i = 1; i <= n; i++)
        for (int s = 1; s <= S; s++) {
            dp[i][s] = dp[i - 1][s];
            if (s >= a[i - 1]) dp[i][s] = dp[i][s] || dp[i - 1][s - a[i - 1]];
        }
    cout << boolalpha << dp[n][S] << endl;  // true

    return 0;
}


/*
┌── Version 4 ──────────────────────────────────────────────────────────────┐
│  1D bool, s BACKWARDS (BEST) ->  print the row after each number
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <numeric>
using namespace std;

int main() {

    vector<int> a = {1, 5, 11, 5};
    int total = accumulate(a.begin(), a.end(), 0), S = total / 2;
    vector<bool> dp(S + 1, false);
    dp[0] = true;
    for (int x : a) {
        for (int s = S; s >= x; s--) dp[s] = dp[s] || dp[s - x];
        cout << "+" << x << ": ";
        for (int s = 0; s <= S; s++) cout << (dp[s] ? 'T' : '.');
        cout << endl;
    }
    // +1: TT..........
    // +5: TT...TT.....
    // +11: TT...TT....T
    // +5: TT...TT...TT
    cout << boolalpha << (total % 2 == 0 && dp[S]) << endl;    // true

    return 0;
}


/*
┌── Approach 5 ─────────────────────────────────────────────────────────────┐
│  bitset trick ->  bits |= bits << x  (all sums at once)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <bitset>
#include <numeric>
using namespace std;

int main() {

    vector<int> a = {1, 5, 11, 5};
    int total = accumulate(a.begin(), a.end(), 0);
    bitset<10001> bits;
    bits[0] = 1;
    for (int x : a) bits |= bits << x;      // add x to every reachable sum
    cout << boolalpha << (total % 2 == 0 && bits[total / 2]) << endl;  // true

    return 0;
}
