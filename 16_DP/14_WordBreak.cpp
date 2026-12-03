/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                              14.  WORD BREAK                              ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : 1D DP, try every last word  Source : LeetCode 139
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Can string s be split into a sequence of dictionary words?
 *    (words can be reused)
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        s = "leetcode",  dict = ["leet", "code"]          → true
 *        s = "applepenapple", dict = ["apple", "pen"]      → true
 *        s = "catsandog", dict = [cats, dog, sand, and, cat] → false
 *
 *        l e e t c o d e
 *        └──────┘└──────┘
 *         "leet"  "code"
 *
 *  How to identify  (WHY DP?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "can it be split / segmented into ...", yes / no
 *  ✔ Think: the prefix s[0..i) is breakable if for SOME j < i
 *        s[0..j) is breakable   AND   s[j..i) is a dictionary word
 *    Many prefixes are checked again and again in plain recursion
 *    → DP over prefix lengths.
 *
 *  STATE + RECURRENCE
 *  ────────────────────────────────────────────────────────────────────────────
 *        dp[i] = true if the first i characters can be split
 *        dp[i] = OR over j < i of ( dp[j] && dict has s[j..i) )
 *        base  : dp[0] = true (empty prefix)
 *        answer: dp[n]
 *
 *  Table filled step by step  ("leetcode")
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        i :   0  1  2  3  4  5  6  7  8
 *        dp:   T  F  F  F  T  F  F  F  T
 *              ▲           ▲           ▲
 *            empty      "leet"      "leet"+"code"
 *
 *        dp[4]: j=0 → dp[0]=T and "leet" in dict ✔ → T
 *        dp[8]: j=4 → dp[4]=T and "code" in dict ✔ → T
 *
 *        pictured as arrows (dp[j] → dp[i] if s[j..i) is a word):
 *
 *        [0] ──"leet"──► [4] ──"code"──► [8] ✔
 *
 *  Approaches  (n = |s|)
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME          SPACE
 *   ───────────────────────────────  ────────────  ──────
 *   1. recursion (try every prefix)  O(2^n)        O(n)
 *   2. memoization on start index    O(n² × L)     O(n)
 *   3. tabulation dp[i]              O(n² × L)     O(n)
 *   4. same, j limited to max word   O(n × maxW)   O(n)
 *      length (faster)
 */


/*
┌── Version 1 ──────────────────────────────────────────────────────────────┐
│  Recursion ->  from start, try every word that matches the prefix
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
#include <unordered_set>
using namespace std;

string s = "applepenapple";
unordered_set<string> dict = {"apple", "pen"};

bool f(int start) {
    if (start == (int)s.size()) return true;
    for (int end = start + 1; end <= (int)s.size(); end++)
        if (dict.count(s.substr(start, end - start)) && f(end)) return true;
    return false;
}

int main() {

    cout << boolalpha << f(0) << endl;      // true

    return 0;
}


/*
┌── Version 2 ──────────────────────────────────────────────────────────────┐
│  Memoization ->  memo[start]: 0 unknown, 1 true, 2 false
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
#include <vector>
#include <unordered_set>
using namespace std;

string s = "catsandog";
unordered_set<string> dict = {"cats", "dog", "sand", "and", "cat"};
vector<int> memo;

bool f(int start) {
    if (start == (int)s.size()) return true;
    if (memo[start]) return memo[start] == 1;
    for (int end = start + 1; end <= (int)s.size(); end++)
        if (dict.count(s.substr(start, end - start)) && f(end)) {
            memo[start] = 1;
            return true;
        }
    memo[start] = 2;
    return false;
}

int main() {

    memo.assign(s.size(), 0);
    cout << boolalpha << f(0) << endl;      // false

    return 0;
}


/*
┌── Version 3 ──────────────────────────────────────────────────────────────┐
│  Tabulation ->  dp[i] = OR of (dp[j] && word s[j..i))
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
#include <vector>
#include <unordered_set>
using namespace std;

bool wordBreak(const string& s, const unordered_set<string>& dict) {
    int n = s.size();
    vector<bool> dp(n + 1, false);
    dp[0] = true;
    for (int i = 1; i <= n; i++)
        for (int j = 0; j < i && !dp[i]; j++)
            if (dp[j] && dict.count(s.substr(j, i - j))) dp[i] = true;
    return dp[n];
}

int main() {

    cout << boolalpha;
    cout << wordBreak("leetcode", {"leet", "code"}) << endl;        // true
    cout << wordBreak("applepenapple", {"apple", "pen"}) << endl;   // true
    cout << wordBreak("catsandog",
                      {"cats", "dog", "sand", "and", "cat"}) << endl; // false

    return 0;
}


/*
┌── Version 4 ──────────────────────────────────────────────────────────────┐
│  Limit j by the longest word ->  only check the last maxLen characters
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
#include <vector>
#include <unordered_set>
#include <algorithm>
using namespace std;

int main() {

    string s = "leetcode";
    unordered_set<string> dict = {"leet", "code"};
    int maxLen = 0;
    for (auto& w : dict) maxLen = max(maxLen, (int)w.size());

    int n = s.size();
    vector<bool> dp(n + 1, false);
    dp[0] = true;
    for (int i = 1; i <= n; i++)
        for (int len = 1; len <= maxLen && len <= i; len++)
            if (dp[i - len] && dict.count(s.substr(i - len, len))) {
                dp[i] = true;
                break;
            }
    for (int i = 0; i <= n; i++) cout << (dp[i] ? 'T' : 'F') << " ";
    cout << endl;                           // T F F F T F F F T

    return 0;
}
