/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                    25.  LONGEST PALINDROMIC SUBSTRING                     ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : dp[i][j] by length / expand Source : LeetCode 5
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Return the longest CONTIGUOUS substring that is a palindrome
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        "babad"  → "bab"  (or "aba")
 *        "cbbd"   → "bb"
 *
 *  SUBSTRING vs SUBSEQUENCE (file 23)
 *  ────────────────────────────────────────────────────────────────────────────
 *        "bbbab": longest palindromic SUBSTRING   = "bbb"   (3)
 *                 longest palindromic SUBSEQUENCE = "bbbb"  (4)
 *
 *  How to identify  (WHY DP?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "longest palindromic substring"
 *  ✔ s[i..j] is a palindrome if the ENDS match AND the inside s[i+1..j-1]
 *    is a palindrome → the answer for (i, j) reuses (i+1, j-1)
 *    → interval DP, filled by LENGTH (short substrings first)
 *  ✔ Faster in practice: EXPAND AROUND CENTER (no table). Every
 *    palindrome has a center (a letter or a gap between two letters).
 *
 *  STATE + RECURRENCE
 *  ────────────────────────────────────────────────────────────────────────────
 *        dp[i][j] = true if s[i..j] is a palindrome
 *        dp[i][j] = s[i] == s[j]  AND  (j - i < 2  OR  dp[i+1][j-1])
 *        order : by length 1, 2, 3, ... (or i from n-1 down)
 *
 *  Table for "babad"  (T = palindrome)
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *              j:  0   1   2   3   4
 *                  b   a   b   a   d
 *        i=0  b  [ T   .   T   .   . ]    "bab"  (0..2) ✔
 *        i=1  a  [     T   .   T   . ]    "aba"  (1..3)
 *        i=2  b  [         T   .   . ]
 *        i=3  a  [             T   . ]
 *        i=4  d  [                 T ]
 *
 *        dp[0][2]: s[0]=s[2]='b' and dp[1][1]=T → T
 *
 *  Expand around center  ("babad", center at index 2)
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        b a [b] a d       start: "b"
 *        b [a b a] d       a = a → "aba"
 *        [b a b a d]?      b ≠ d → stop.  length 3
 *
 *        try all 2n-1 centers (n letters + n-1 gaps)
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME      SPACE
 *   ───────────────────────────────  ────────  ──────
 *   1. check every substring         O(n³)     O(1)
 *   2. dp[i][j] table                O(n²)     O(n²)
 *   3. expand around center (best)   O(n²)     O(1)
 *   (Manacher's algorithm: O(n), advanced)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Brute force ->  every (i, j), check with two pointers
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
using namespace std;

bool isPal(const string& s, int l, int r) {
    while (l < r) if (s[l++] != s[r--]) return false;
    return true;
}

int main() {

    string s = "babad";
    int bestL = 0, bestLen = 1;
    for (int i = 0; i < (int)s.size(); i++)
        for (int j = i; j < (int)s.size(); j++)
            if (j - i + 1 > bestLen && isPal(s, i, j)) {
                bestL = i;
                bestLen = j - i + 1;
            }
    cout << s.substr(bestL, bestLen) << endl;   // bab

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  dp[i][j] table ->  i from n-1 down, j from i up
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
#include <vector>
using namespace std;

string longestPal(const string& s) {
    int n = s.size(), bestL = 0, bestLen = 1;
    vector<vector<bool>> dp(n, vector<bool>(n, false));
    for (int i = n - 1; i >= 0; i--)
        for (int j = i; j < n; j++) {
            dp[i][j] = s[i] == s[j] && (j - i < 2 || dp[i + 1][j - 1]);
            if (dp[i][j] && j - i + 1 > bestLen) {
                bestL = i;
                bestLen = j - i + 1;
            }
        }
    return s.substr(bestL, bestLen);
}

int main() {

    cout << longestPal("babad") << " " << longestPal("cbbd") << " "
         << longestPal("forgeeksskeegfor") << endl;     // aba bb geeksskeeg

    return 0;
}


/*
┌── Approach 3 ─────────────────────────────────────────────────────────────┐
│  Expand around center (BEST) ->  odd center i, even center (i, i+1)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
using namespace std;

string longestPal(const string& s) {
    int n = s.size(), bestL = 0, bestLen = n ? 1 : 0;
    auto expand = [&](int l, int r) {
        while (l >= 0 && r < n && s[l] == s[r]) { l--; r++; }
        if (r - l - 1 > bestLen) { bestLen = r - l - 1; bestL = l + 1; }
    };
    for (int i = 0; i < n; i++) {
        expand(i, i);                       // odd length
        expand(i, i + 1);                   // even length
    }
    return s.substr(bestL, bestLen);
}

int main() {

    cout << longestPal("babad") << " " << longestPal("cbbd") << " "
         << longestPal("bbbab") << endl;    // bab bb bbb

    return 0;
}
