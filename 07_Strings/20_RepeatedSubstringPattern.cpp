/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                      20.  REPEATED SUBSTRING PATTERN                      ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : divisors  /  s+s trick  /  KMP lps  Source : LeetCode 459
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Can s be built by repeating one of its substrings 2+ times?
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        "abab"           → true    ("ab" × 2)
 *        "aba"            → false
 *        "abcabcabcabc"   → true    ("abc" × 4)
 *
 *  How to identify  (WHY LPS?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "made of repeats", "period of a string"
 *  ✔ Way 1 — divisors: the block length L must divide n. Try every
 *    such L and check s == block repeated.
 *  ✔ Way 2 — s+s: if s has a period, s appears inside (s+s) at a
 *    position other than 0 and n. Drop the first and last char of
 *    s+s and search.
 *
 *        s = abab,  s+s = a b a b a b a b
 *        cut ends:          b a b a b a      contains "abab" ✔
 *
 *  ✔ Way 3 — KMP: L = n - lps[n-1] is the smallest period.
 *    s is a repeat  ⟺  lps[n-1] > 0  AND  n % L == 0
 *
 *        s = a b c a b c a b c a b c      n = 12
 *        lps[11] = 9  ("abcabcabc" is prefix and suffix)
 *        L = 12 - 9 = 3,  12 % 3 == 0 → true ✔
 *
 *        s = a b a                         lps[2] = 1, L = 2,
 *                                          3 % 2 != 0 → false
 *
 *        why: prefix = suffix of length lps means s shifted by L
 *        matches itself → s[i] = s[i + L] for every i → period L
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME            SPACE
 *   ───────────────────────────────  ──────────────  ──────
 *   1. try each divisor length       O(n × d(n))     O(n)
 *   2. (s+s) minus ends contains s   O(n) with KMP   O(n)
 *   3. KMP lps formula  (best)       O(n)            O(n)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Try every block length that divides n
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
using namespace std;

bool repeatedSubstringPattern(const string& s) {
    int n = s.size();
    for (int L = 1; L <= n / 2; L++) {
        if (n % L) continue;
        bool ok = true;
        for (int i = L; i < n && ok; i++) ok = (s[i] == s[i - L]);
        if (ok) return true;
    }
    return false;
}

int main() {

    cout << repeatedSubstringPattern("abab") << repeatedSubstringPattern("aba")
         << repeatedSubstringPattern("abcabcabcabc") << endl;  // 101

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  s+s trick ->  search s inside (s+s) without first and last char
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
using namespace std;

bool repeatedSubstringPattern(const string& s) {
    string d = s + s;
    return d.substr(1, d.size() - 2).find(s) != string::npos;
}

int main() {

    cout << repeatedSubstringPattern("abab") << repeatedSubstringPattern("aba")
         << repeatedSubstringPattern("abcabcabcabc") << endl;  // 101

    return 0;
}


/*
┌── Approach 3 ─────────────────────────────────────────────────────────────┐
│  KMP lps (BEST) ->  smallest period L = n - lps[n-1]
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
#include <vector>
using namespace std;

bool repeatedSubstringPattern(const string& s) {
    int n = s.size();
    vector<int> lps(n, 0);
    for (int i = 1, len = 0; i < n; i++) {
        while (len > 0 && s[i] != s[len]) len = lps[len - 1];
        if (s[i] == s[len]) len++;
        lps[i] = len;
    }
    int L = n - lps[n - 1];
    return lps[n - 1] > 0 && n % L == 0;
}

int main() {

    cout << repeatedSubstringPattern("abab") << repeatedSubstringPattern("aba")
         << repeatedSubstringPattern("abcabcabcabc")
         << repeatedSubstringPattern("abac") << endl;           // 1010

    return 0;
}
