/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                   22.  LONGEST COMMON SUBSEQUENCE (LCS)                   ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Two strings dp[i][j]        Source : LeetCode 1143
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Return the length of the longest subsequence that appears in BOTH
 *    strings (order kept, gaps allowed)
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        text1 = "abcde",  text2 = "ace"    → 3   ("ace")
 *
 *        a b c d e
 *        ▲   ▲   ▲
 *        a   c   e          matched in order
 *
 *  How to identify  (WHY DP?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : TWO strings + "common / longest / subsequence"
 *  ✔ Look at the LAST characters a[i-1] and b[j-1]:
 *        SAME      → they can be the last char of the LCS:
 *                    1 + LCS(a without last, b without last)
 *        DIFFERENT → at least one of them is not used:
 *                    max( LCS(a without last, b), LCS(a, b without last) )
 *    The pairs (i, j) repeat a lot → 2D DP.
 *
 *  STATE + RECURRENCE
 *  ────────────────────────────────────────────────────────────────────────────
 *        dp[i][j] = LCS length of a[0..i) and b[0..j)
 *
 *        a[i-1] == b[j-1]:   dp[i][j] = dp[i-1][j-1] + 1     ↖ + 1
 *        otherwise       :   dp[i][j] = max(dp[i-1][j],      ↑
 *                                           dp[i][j-1])      ←
 *        base  : dp[0][*] = dp[*][0] = 0  (empty string)
 *        answer: dp[n][m]
 *
 *  Table filled row by row
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *                  ""   a    c    e
 *            ""  [  0    0    0    0 ]
 *            a   [  0   ↖1   ←1   ←1 ]    'a' = 'a' → diagonal + 1
 *            b   [  0   ↑1   ↑1   ↑1 ]
 *            c   [  0   ↑1   ↖2   ←2 ]    'c' = 'c' → 1 + 1
 *            d   [  0   ↑1   ↑2   ↑2 ]
 *            e   [  0   ↑1   ↑2   ↖3 ]  ✔ 'e' = 'e' → 2 + 1
 *
 *        follow the arrows back from the corner: every ↖ is a matched
 *        letter → e, c, a → reversed "ace"
 *
 *  Approaches  (n, m = lengths)
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME        SPACE
 *   ───────────────────────────────  ──────────  ──────────
 *   1. recursion                     O(2^(n+m))  O(n + m)
 *   2. memoization                   O(n × m)    O(n × m)
 *   3. tabulation (+ print the LCS)  O(n × m)    O(n × m)
 *   4. two rows                      O(n × m)    O(m)
 */


/*
┌── Version 1 ──────────────────────────────────────────────────────────────┐
│  Recursion ->  match → 1 + f(i-1, j-1), else max of dropping one
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

string a = "abcde", b = "ace";

int f(int i, int j) {                       // lengths of prefixes
    if (i == 0 || j == 0) return 0;
    if (a[i - 1] == b[j - 1]) return 1 + f(i - 1, j - 1);
    return max(f(i - 1, j), f(i, j - 1));
}

int main() {

    cout << f(a.size(), b.size()) << endl;  // 3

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

string a = "AGGTAB", b = "GXTXAYB";
vector<vector<int>> memo;

int f(int i, int j) {
    if (i == 0 || j == 0) return 0;
    if (memo[i][j] != -1) return memo[i][j];
    if (a[i - 1] == b[j - 1]) return memo[i][j] = 1 + f(i - 1, j - 1);
    return memo[i][j] = max(f(i - 1, j), f(i, j - 1));
}

int main() {

    memo.assign(a.size() + 1, vector<int>(b.size() + 1, -1));
    cout << f(a.size(), b.size()) << endl;  // 4  ("GTAB")

    return 0;
}


/*
┌── Version 3 ──────────────────────────────────────────────────────────────┐
│  Tabulation + rebuild the LCS string ->  walk back from dp[n][m]
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;

int main() {

    string a = "AGGTAB", b = "GXTXAYB";
    int n = a.size(), m = b.size();
    vector<vector<int>> dp(n + 1, vector<int>(m + 1, 0));
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= m; j++)
            dp[i][j] = (a[i - 1] == b[j - 1]) ? dp[i - 1][j - 1] + 1
                                              : max(dp[i - 1][j], dp[i][j - 1]);

    string lcs;
    for (int i = n, j = m; i > 0 && j > 0; ) {
        if (a[i - 1] == b[j - 1]) { lcs += a[i - 1]; i--; j--; }   // ↖
        else if (dp[i - 1][j] >= dp[i][j - 1]) i--;                // ↑
        else j--;                                                  // ←
    }
    reverse(lcs.begin(), lcs.end());
    cout << dp[n][m] << " " << lcs << endl; // 4 GTAB

    return 0;
}


/*
┌── Version 4 ──────────────────────────────────────────────────────────────┐
│  Two rows ->  prev = row i-1, cur = row i
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;

int lcs(const string& a, const string& b) {
    int m = b.size();
    vector<int> prev(m + 1, 0), cur(m + 1, 0);
    for (char ca : a) {
        for (int j = 1; j <= m; j++)
            cur[j] = (ca == b[j - 1]) ? prev[j - 1] + 1
                                      : max(prev[j], cur[j - 1]);
        swap(prev, cur);
    }
    return prev[m];
}

int main() {

    cout << lcs("abcde", "ace") << " " << lcs("abc", "def") << endl;   // 3 0

    return 0;
}
