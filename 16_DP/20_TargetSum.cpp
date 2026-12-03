/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                              20.  TARGET SUM                              ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : +/- → count subsets with sum  Source : LeetCode 494
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Put '+' or '-' before EVERY number. Count the ways the expression
 *    equals target.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        nums = [1, 1, 1, 1, 1],  target = 3   → 5 ways
 *
 *        -1 +1 +1 +1 +1 = 3
 *        +1 -1 +1 +1 +1 = 3
 *        +1 +1 -1 +1 +1 = 3
 *        +1 +1 +1 -1 +1 = 3
 *        +1 +1 +1 +1 -1 = 3
 *
 *  How to identify  (WHY DP?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "count the ways" with a +/- (or take / don't) choice
 *    for every element
 *  ✔ Brute force: 2^n sign patterns
 *  ✔ The math trick: split numbers into P (plus) and N (minus).
 *        sum(P) - sum(N) = target
 *        sum(P) + sum(N) = total
 *        → sum(P) = (total + target) / 2
 *    So: COUNT the subsets with sum (total + target) / 2
 *    (if total + target is odd or negative → 0 ways)
 *
 *        [1,1,1,1,1], target 3:  total 5 → sum(P) = (5+3)/2 = 4
 *        count subsets of five 1s with sum 4 = C(5,4) = 5 ✔
 *
 *  STATE + RECURRENCE  (subset COUNT, 1D)
 *  ────────────────────────────────────────────────────────────────────────────
 *        dp[s] = number of subsets (of numbers seen so far) with sum s
 *        for each x:  for s from S down to x:  dp[s] += dp[s - x]
 *        base  : dp[0] = 1
 *
 *        dp after each 1  (S = 4):
 *        s →        0  1  2  3  4
 *        start      1  0  0  0  0
 *        +1         1  1  0  0  0
 *        +1         1  2  1  0  0
 *        +1         1  3  3  1  0
 *        +1         1  4  6  4  1
 *        +1         1  5 10 10  5  ◄ dp[4] = 5 ✔   (Pascal's triangle!)
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME          SPACE
 *   ───────────────────────────────  ────────────  ──────────
 *   1. recursion (+ or - each)       O(2^n)        O(n)
 *   2. memo on (index, running sum)  O(n × total)  O(n × total)
 *   3. subset count, 1D  (best)      O(n × S)      O(S)
 */


/*
┌── Version 1 ──────────────────────────────────────────────────────────────┐
│  Recursion ->  try + and - for every number
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

vector<int> a = {1, 1, 1, 1, 1};

int f(int i, int sum, int target) {
    if (i == (int)a.size()) return sum == target ? 1 : 0;
    return f(i + 1, sum + a[i], target) + f(i + 1, sum - a[i], target);
}

int main() {

    cout << f(0, 0, 3) << endl;             // 5

    return 0;
}


/*
┌── Version 2 ──────────────────────────────────────────────────────────────┐
│  Memoization ->  key (i, sum); shift sum by total to keep it >= 0
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <numeric>
using namespace std;

vector<int> a = {1, 1, 1, 1, 1};
int total, target = 3;
vector<vector<int>> memo;

int f(int i, int sum) {
    if (i == (int)a.size()) return sum == target ? 1 : 0;
    int& m = memo[i][sum + total];
    if (m != -1) return m;
    return m = f(i + 1, sum + a[i]) + f(i + 1, sum - a[i]);
}

int main() {

    total = accumulate(a.begin(), a.end(), 0);
    memo.assign(a.size(), vector<int>(2 * total + 1, -1));
    cout << f(0, 0) << endl;                // 5

    return 0;
}


/*
┌── Version 3 ──────────────────────────────────────────────────────────────┐
│  Subset count (BEST) ->  count subsets with sum (total + target) / 2
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <numeric>
#include <cstdlib>
using namespace std;

int findTargetSumWays(const vector<int>& a, int target) {
    int total = accumulate(a.begin(), a.end(), 0);
    if (abs(target) > total || (total + target) % 2) return 0;
    int S = (total + target) / 2;
    vector<int> dp(S + 1, 0);
    dp[0] = 1;
    for (int x : a)
        for (int s = S; s >= x; s--) dp[s] += dp[s - x];
    return dp[S];
}

int main() {

    cout << findTargetSumWays({1, 1, 1, 1, 1}, 3) << endl;  // 5
    cout << findTargetSumWays({1}, 1) << endl;              // 1
    cout << findTargetSumWays({1, 2, 7, 9, 981}, 1000000000) << endl;  // 0

    return 0;
}
