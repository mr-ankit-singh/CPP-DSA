/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                             10.  DECODE WAYS                              ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : 1D DP (take 1 or 2 chars)   Source : LeetCode 91
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ 'A' = 1, 'B' = 2, ..., 'Z' = 26. Given a digit string, count how
 *    many ways it can be decoded into letters.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        "226"  → 3 ways:
 *
 *        2 | 2 | 6   → B B F
 *        22 | 6      → V F
 *        2 | 26      → B Z
 *
 *        "06"   → 0 ways  ('0' alone is not a letter, "06" is not 6)
 *
 *  How to identify  (WHY DP?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "count the ways" to split a string, each piece is 1 or
 *    2 characters → same shape as climbing stairs (1 or 2 steps), but
 *    some steps are NOT allowed
 *  ✔ A 1-digit piece is valid if it is '1'..'9'
 *    A 2-digit piece is valid if it is "10".."26"
 *
 *  STATE + RECURRENCE
 *  ────────────────────────────────────────────────────────────────────────────
 *        dp[i] = number of ways to decode the FIRST i characters
 *
 *        dp[i] =  (s[i-1] != '0'        ? dp[i-1] : 0)    ◄ last piece 1 char
 *              +  (10 <= s[i-2..i-1] <= 26 ? dp[i-2] : 0)  ◄ last piece 2 chars
 *
 *        base  : dp[0] = 1 (empty string: one way, decode nothing)
 *        answer: dp[n]
 *
 *  Table filled step by step  ("226")
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        i   prefix   1-char piece    2-char piece     dp[i]
 *        ─   ──────   ─────────────   ──────────────   ─────
 *        0   ""       -               -                  1
 *        1   "2"      '2' ok → dp0=1  -                  1
 *        2   "22"     '2' ok → dp1=1  "22" ok → dp0=1    2
 *        3   "226"    '6' ok → dp2=2  "26" ok → dp1=1    3 ✔
 *
 *        "2101":
 *        i:   0   1   2   3   4
 *        dp:  1   1   1   1   1     ("10" must stay together, "01" ✘)
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME        SPACE
 *   ───────────────────────────────  ──────────  ──────
 *   1. recursion                     O(2^n)      O(n)
 *   2. memoization                   O(n)        O(n)
 *   3. tabulation                    O(n)        O(n)
 *   4. two variables                 O(n)        O(1)
 */


/*
┌── Version 1 ──────────────────────────────────────────────────────────────┐
│  Recursion ->  from index i: take 1 char, or take 2 chars
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
using namespace std;

string s = "226";

int f(int i) {                              // ways to decode s[i..]
    if (i == (int)s.size()) return 1;
    if (s[i] == '0') return 0;              // can't start with 0
    int ways = f(i + 1);                    // one char
    bool twoOk = i + 1 < (int)s.size() &&
                 (s[i] == '1' || (s[i] == '2' && s[i + 1] <= '6'));
    if (twoOk) ways += f(i + 2);            // two chars (10..26)
    return ways;
}

int main() {

    cout << f(0) << endl;                   // 3

    return 0;
}


/*
┌── Version 2 ──────────────────────────────────────────────────────────────┐
│  Memoization ->  memo[i] for each start index
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
#include <vector>
using namespace std;

string s = "11106";
vector<int> memo;

int f(int i) {
    if (i == (int)s.size()) return 1;
    if (s[i] == '0') return 0;
    if (memo[i] != -1) return memo[i];
    int ways = f(i + 1);
    int two = (i + 1 < (int)s.size()) ? stoi(s.substr(i, 2)) : 0;
    if (two >= 10 && two <= 26) ways += f(i + 2);
    return memo[i] = ways;
}

int main() {

    memo.assign(s.size(), -1);
    cout << f(0) << endl;                   // 2  (1 1 10 6, 11 10 6)

    return 0;
}


/*
┌── Version 3 ──────────────────────────────────────────────────────────────┐
│  Tabulation ->  dp[i] = ways for the first i characters
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
#include <vector>
using namespace std;

int numDecodings(const string& s) {
    int n = s.size();
    vector<int> dp(n + 1, 0);
    dp[0] = 1;
    for (int i = 1; i <= n; i++) {
        if (s[i - 1] != '0') dp[i] += dp[i - 1];
        if (i >= 2) {
            int two = (s[i - 2] - '0') * 10 + (s[i - 1] - '0');
            if (two >= 10 && two <= 26) dp[i] += dp[i - 2];
        }
    }
    return dp[n];
}

int main() {

    cout << numDecodings("226") << " " << numDecodings("06") << " "
         << numDecodings("2101") << endl;   // 3 0 1

    return 0;
}


/*
┌── Version 4 ──────────────────────────────────────────────────────────────┐
│  Space optimized ->  prev1 = dp[i-1], prev2 = dp[i-2]
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
using namespace std;

int main() {

    string s = "12121";
    int prev2 = 0, prev1 = 1;               // dp[-1] (unused), dp[0]
    for (int i = 1; i <= (int)s.size(); i++) {
        int cur = (s[i - 1] != '0') ? prev1 : 0;
        if (i >= 2) {
            int two = (s[i - 2] - '0') * 10 + (s[i - 1] - '0');
            if (two >= 10 && two <= 26) cur += prev2;
        }
        prev2 = prev1;
        prev1 = cur;
    }
    cout << prev1 << endl;                  // 8

    return 0;
}
