/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                         21.  LONGEST HAPPY PREFIX                         ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : lps of the whole string  /  rolling hash  Source : LC 1392
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ A "happy prefix" is a non-empty prefix that is ALSO a suffix
 *    (not the whole string). Return the longest one, or "".
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        "level"   → "l"
 *        "ababab"  → "abab"
 *        "abc"     → ""
 *
 *  How to identify  (WHY LPS?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "prefix that is also a suffix" = the DEFINITION of the
 *    KMP lps value. The answer is simply s.substr(0, lps[n-1]).
 *
 *        s = a b a b a b
 *        lps = 0 0 1 2 3 4    → lps[5] = 4 → "abab" ✔
 *
 *        prefix  a b a b . .
 *        suffix  . . a b a b       (they overlap — that's allowed)
 *
 *  ✔ Rolling hash way: grow length L = 1..n-1, keep hash of the
 *    prefix (add at the right) and of the suffix (add at the left);
 *    equal hashes → candidate (verify to be safe)
 *
 *        L   prefix hash adds     suffix hash adds
 *        ─   ─────────────────    ────────────────
 *        1   s[0] at the right    s[n-1] at the left
 *        2   s[1] at the right    s[n-2] at the left (× B^1)
 *        ...
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME      SPACE
 *   ───────────────────────────────  ────────  ──────
 *   1. try every length, compare     O(n²)     O(1)
 *   2. KMP lps  (best)               O(n)      O(n)
 *   3. rolling hash                  O(n)      O(1)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Brute force ->  longest L with prefix == suffix
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
using namespace std;

string longestPrefix(const string& s) {
    int n = s.size();
    for (int L = n - 1; L > 0; L--)
        if (s.compare(0, L, s, n - L, L) == 0) return s.substr(0, L);
    return "";
}

int main() {

    cout << "[" << longestPrefix("level") << "] [" << longestPrefix("ababab")
         << "] [" << longestPrefix("abc") << "]" << endl;   // [l] [abab] []

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  KMP lps (BEST) ->  answer length = lps[n - 1]
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
#include <vector>
using namespace std;

string longestPrefix(const string& s) {
    int n = s.size();
    vector<int> lps(n, 0);
    for (int i = 1, len = 0; i < n; i++) {
        while (len > 0 && s[i] != s[len]) len = lps[len - 1];
        if (s[i] == s[len]) len++;
        lps[i] = len;
    }
    return s.substr(0, lps[n - 1]);
}

int main() {

    cout << "[" << longestPrefix("level") << "] [" << longestPrefix("ababab")
         << "] [" << longestPrefix("abc") << "]" << endl;   // [l] [abab] []

    return 0;
}


/*
┌── Approach 3 ─────────────────────────────────────────────────────────────┐
│  Rolling hash ->  prefix grows right, suffix grows left
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
using namespace std;

string longestPrefix(const string& s) {
    const long long B = 131, M = 1e9 + 7;
    long long pre = 0, suf = 0, pw = 1;
    int n = s.size(), best = 0;
    for (int L = 1; L < n; L++) {
        pre = (pre * B + s[L - 1]) % M;             // add on the right
        suf = (s[n - L] * pw + suf) % M;            // add on the left
        pw = pw * B % M;
        if (pre == suf && s.compare(0, L, s, n - L, L) == 0) best = L;
    }
    return s.substr(0, best);
}

int main() {

    cout << "[" << longestPrefix("level") << "] [" << longestPrefix("ababab")
         << "] [" << longestPrefix("abc") << "]" << endl;   // [l] [abab] []

    return 0;
}
