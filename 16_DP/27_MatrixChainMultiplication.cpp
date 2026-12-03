/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                     27.  MATRIX CHAIN MULTIPLICATION                      ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Interval DP (try every split)  Source : GFG / CLRS
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Matrices A1, A2, ..., An where Ai has size dims[i-1] × dims[i].
 *    Multiplying (p × q) by (q × r) costs p·q·r. Find the order of
 *    multiplication (where to put brackets) with the MINIMUM total cost.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        dims = [10, 30, 5, 60]   → A1: 10×30, A2: 30×5, A3: 5×60
 *
 *        (A1 A2) A3 :  10·30·5 + 10·5·60  = 1500 + 3000 = 4500  ✔
 *        A1 (A2 A3) :  30·5·60 + 10·30·60 = 9000 + 18000 = 27000
 *
 *        same answer, but the bracket order changes the cost 6×!
 *
 *  How to identify  (WHY DP?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "best order to combine / merge / multiply a sequence",
 *    "where to put brackets", "burst balloons", "merge stones"
 *  ✔ Whatever order we choose, there is a LAST multiplication that
 *    splits the chain into a LEFT part (i..k) and a RIGHT part (k+1..j).
 *    Try every split k; each part is the same problem on a smaller
 *    interval → INTERVAL DP.
 *
 *        chain A_i ... A_j, split at k:
 *
 *        ( A_i ... A_k )  ×  ( A_k+1 ... A_j )
 *          cost(i, k)          cost(k+1, j)
 *          result: dims[i-1] × dims[k]   result: dims[k] × dims[j]
 *        + last multiply = dims[i-1] · dims[k] · dims[j]
 *
 *  STATE + RECURRENCE
 *  ────────────────────────────────────────────────────────────────────────────
 *        dp[i][j] = min cost to multiply A_i .. A_j   (1-based)
 *        dp[i][j] = min over k in [i, j-1] of
 *                   dp[i][k] + dp[k+1][j] + dims[i-1]·dims[k]·dims[j]
 *        base  : dp[i][i] = 0 (one matrix, nothing to multiply)
 *        order : by chain LENGTH 2, 3, ..., n  (smaller intervals first)
 *        answer: dp[1][n]
 *
 *  Table  (dims = [10, 30, 5, 60])
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *              j:   1        2        3
 *        i=1     [  0     1500     4500 ]  ✔
 *        i=2     [           0     9000 ]
 *        i=3     [                    0 ]
 *
 *        length 2:  dp[1][2] = 10·30·5 = 1500
 *                   dp[2][3] = 30·5·60 = 9000
 *        length 3:  dp[1][3] = min( k=1: 0 + 9000 + 10·30·60 = 27000,
 *                                   k=2: 1500 + 0 + 10·5·60  = 4500 )
 *                            = 4500
 *
 *        fill order (diagonals):   ① main diagonal (0)
 *                                  ② length 2
 *                                  ③ length 3 ...
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME      SPACE
 *   ───────────────────────────────  ────────  ──────
 *   1. recursion (try every split)   O(2^n)    O(n)
 *   2. memoization                   O(n³)     O(n²)
 *   3. tabulation by length          O(n³)     O(n²)
 */


/*
┌── Version 1 ──────────────────────────────────────────────────────────────┐
│  Recursion ->  f(i, j) = min over k of f(i,k) + f(k+1,j) + cost
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <climits>
#include <algorithm>
using namespace std;

vector<int> d = {10, 30, 5, 60};

int f(int i, int j) {
    if (i == j) return 0;
    int best = INT_MAX;
    for (int k = i; k < j; k++)
        best = min(best, f(i, k) + f(k + 1, j) + d[i - 1] * d[k] * d[j]);
    return best;
}

int main() {

    cout << f(1, d.size() - 1) << endl;     // 4500

    return 0;
}


/*
┌── Version 2 ──────────────────────────────────────────────────────────────┐
│  Memoization ->  memo[i][j]
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <climits>
#include <algorithm>
using namespace std;

vector<int> d = {40, 20, 30, 10, 30};
vector<vector<int>> memo;

int f(int i, int j) {
    if (i == j) return 0;
    if (memo[i][j] != -1) return memo[i][j];
    int best = INT_MAX;
    for (int k = i; k < j; k++)
        best = min(best, f(i, k) + f(k + 1, j) + d[i - 1] * d[k] * d[j]);
    return memo[i][j] = best;
}

int main() {

    int n = d.size() - 1;
    memo.assign(n + 1, vector<int>(n + 1, -1));
    cout << f(1, n) << endl;                // 26000

    return 0;
}


/*
┌── Version 3 ──────────────────────────────────────────────────────────────┐
│  Tabulation by length ->  len = 2..n, every i, every split k
│  ✔ Also print the bracket order using split[i][j]
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
#include <climits>
using namespace std;

vector<vector<int>> split;

string brackets(int i, int j) {
    if (i == j) return "A" + to_string(i);
    int k = split[i][j];
    return "(" + brackets(i, k) + " " + brackets(k + 1, j) + ")";
}

int main() {

    vector<int> d = {40, 20, 30, 10, 30};
    int n = d.size() - 1;
    vector<vector<long long>> dp(n + 1, vector<long long>(n + 1, 0));
    split.assign(n + 1, vector<int>(n + 1, 0));
    for (int len = 2; len <= n; len++)
        for (int i = 1; i + len - 1 <= n; i++) {
            int j = i + len - 1;
            dp[i][j] = LLONG_MAX;
            for (int k = i; k < j; k++) {
                long long cost = dp[i][k] + dp[k + 1][j]
                                 + (long long)d[i - 1] * d[k] * d[j];
                if (cost < dp[i][j]) { dp[i][j] = cost; split[i][j] = k; }
            }
        }
    cout << dp[1][n] << endl;               // 26000
    cout << brackets(1, n) << endl;         // ((A1 (A2 A3)) A4)

    return 0;
}
