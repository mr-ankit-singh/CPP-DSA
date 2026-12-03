/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                   23.  LONGEST PALINDROMIC SUBSEQUENCE                    ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : LCS with the reverse / dp[i][j]  Source : LeetCode 516
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Return the length of the longest SUBSEQUENCE of s that is a
 *    palindrome (gaps allowed)
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        s = "bbbab"   → 4    ("bbbb")
 *        s = "cbbd"    → 2    ("bb")
 *
 *        b b b a b
 *        ▲ ▲ ▲   ▲      skip the 'a' → "bbbb"
 *
 *  How to identify  (WHY DP?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "longest palindromic SUBSEQUENCE" (not substring)
 *  ✔ Way 1 (reuse!): a palindrome reads the same backwards, so
 *        LPS(s) = LCS(s, reverse(s))       ← file 22
 *  ✔ Way 2 (interval DP on one string): look at both ENDS s[i], s[j]:
 *        same      → 2 + LPS(inside: i+1 .. j-1)
 *        different → max( LPS(i+1 .. j), LPS(i .. j-1) )
 *
 *  STATE + RECURRENCE  (way 2)
 *  ────────────────────────────────────────────────────────────────────────────
 *        dp[i][j] = LPS length inside s[i..j]
 *        s[i] == s[j]:  dp[i][j] = dp[i+1][j-1] + 2
 *        otherwise   :  dp[i][j] = max(dp[i+1][j], dp[i][j-1])
 *        base  : dp[i][i] = 1 (one letter is a palindrome)
 *        order : i goes from n-1 DOWN to 0 (needs row i+1 first)
 *        answer: dp[0][n-1]
 *
 *  Table ("bbbab")  — fill bottom row first, right part only
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *                 j:   0   1   2   3   4
 *                      b   b   b   a   b
 *        i=0  b     [  1   2   3   3   4 ]  ✔ dp[0][4]: b==b → dp[1][3]+2
 *        i=1  b     [      1   2   2   3 ]
 *        i=2  b     [          1   1   3 ]  ← dp[2][4]: b==b → dp[3][3]+2
 *        i=3  a     [              1   1 ]
 *        i=4  b     [                  1 ]
 *
 *        each cell uses:  ↙ dp[i+1][j-1]   ↓ dp[i+1][j]   ← dp[i][j-1]
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME      SPACE
 *   ───────────────────────────────  ────────  ──────────
 *   1. recursion on (i, j)           O(2^n)    O(n)
 *   2. memoization                   O(n²)     O(n²)
 *   3. LCS(s, reverse s)             O(n²)     O(n²)
 *   4. interval table, one row       O(n²)     O(n)
 */


/*
┌── Version 1 ──────────────────────────────────────────────────────────────┐
│  Recursion ->  ends equal → 2 + inside, else drop one end
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

string s = "bbbab";

int f(int i, int j) {
    if (i > j) return 0;
    if (i == j) return 1;
    if (s[i] == s[j]) return 2 + f(i + 1, j - 1);
    return max(f(i + 1, j), f(i, j - 1));
}

int main() {

    cout << f(0, s.size() - 1) << endl;     // 4

    return 0;
}


/*
┌── Version 2 ──────────────────────────────────────────────────────────────┐
│  Memoization ->  memo[i][j]
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;

string s = "agbdba";
vector<vector<int>> memo;

int f(int i, int j) {
    if (i > j) return 0;
    if (i == j) return 1;
    if (memo[i][j] != -1) return memo[i][j];
    if (s[i] == s[j]) return memo[i][j] = 2 + f(i + 1, j - 1);
    return memo[i][j] = max(f(i + 1, j), f(i, j - 1));
}

int main() {

    memo.assign(s.size(), vector<int>(s.size(), -1));
    cout << f(0, s.size() - 1) << endl;     // 5  ("abdba")

    return 0;
}


/*
┌── Version 3 ──────────────────────────────────────────────────────────────┐
│  LCS with the reverse ->  reuse file 22
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;

int main() {

    string s = "bbbab", r(s.rbegin(), s.rend());
    int n = s.size();
    vector<vector<int>> dp(n + 1, vector<int>(n + 1, 0));
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= n; j++)
            dp[i][j] = (s[i - 1] == r[j - 1]) ? dp[i - 1][j - 1] + 1
                                              : max(dp[i - 1][j], dp[i][j - 1]);
    cout << dp[n][n] << endl;               // 4

    return 0;
}


/*
┌── Version 4 ──────────────────────────────────────────────────────────────┐
│  Interval table in one row ->  i from n-1 down, keep dp[i+1][*]
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;

int lps(const string& s) {
    int n = s.size();
    vector<int> dp(n, 0);                   // dp[j] = row i+1 values
    for (int i = n - 1; i >= 0; i--) {
        int diag = 0;                       // dp[i+1][j-1]
        dp[i] = 1;
        for (int j = i + 1; j < n; j++) {
            int below = dp[j];              // dp[i+1][j]
            if (s[i] == s[j]) dp[j] = diag + 2;
            else dp[j] = max(below, dp[j - 1]);
            diag = below;
        }
    }
    return dp[n - 1];
}

int main() {

    cout << lps("bbbab") << " " << lps("cbbd") << " " << lps("agbdba")
         << endl;                           // 4 2 5

    return 0;
}
