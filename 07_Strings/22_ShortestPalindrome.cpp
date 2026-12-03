/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                        22.  ★ SHORTEST PALINDROME                         ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : longest palindromic PREFIX via KMP  Source : LC 214 (Hard)
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Add characters ONLY in front of s to make it a palindrome.
 *    Return the shortest such palindrome.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        "aacecaaa"  → "aaacecaaa"     (add "a")
 *        "abcd"      → "dcbabcd"       (add "dcb")
 *
 *  How to identify  (WHY LONGEST PALINDROMIC PREFIX?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "add characters in front → palindrome"
 *  ✔ Reason  : the part of s that is ALREADY a palindrome at the start
 *    can stay in the middle. Everything after it must be mirrored in
 *    front.
 *
 *        s = [ a a c e c a a ] a
 *              └ longest palindromic prefix ┘└ rest = "a"
 *        answer = reverse(rest) + s = "a" + "aacecaaa" ✔
 *
 *        s = [a] b c d   → rest = "bcd" → "dcb" + "abcd"
 *
 *  ✔ Finding the longest palindromic prefix fast:
 *        a prefix P is a palindrome ⟺ P equals a SUFFIX of reverse(s)
 *        → build  t = s + "#" + reverse(s)  and take lps of t
 *        lps[last] = longest prefix of s that is a suffix of rev(s)
 *        ("#" stops matches crossing the middle)
 *
 *        s = abcd:   t = a b c d # d c b a
 *        lps(t) last value = 1  ("a")  → palindromic prefix "a" ✔
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME      SPACE
 *   ───────────────────────────────  ────────  ──────
 *   1. check each prefix (longest    O(n²)     O(n)
 *      first) for palindrome
 *   2. KMP on s + "#" + rev(s)       O(n)      O(n)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Brute force ->  longest prefix that is a palindrome
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

bool isPal(const string& s, int r) {        // is s[0..r] a palindrome?
    for (int l = 0; l < r; l++, r--) if (s[l] != s[r]) return false;
    return true;
}

string shortestPalindrome(const string& s) {
    int r = s.size() - 1;
    while (r > 0 && !isPal(s, r)) r--;
    string rest = s.substr(r + 1);
    reverse(rest.begin(), rest.end());
    return rest + s;
}

int main() {

    cout << shortestPalindrome("aacecaaa") << " " << shortestPalindrome("abcd")
         << endl;                           // aaacecaaa dcbabcd

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  KMP (BEST) ->  lps of s + "#" + reverse(s)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;

string shortestPalindrome(const string& s) {
    string rev = s;
    reverse(rev.begin(), rev.end());
    string t = s + "#" + rev;
    vector<int> lps(t.size(), 0);
    for (int i = 1, len = 0; i < (int)t.size(); i++) {
        while (len > 0 && t[i] != t[len]) len = lps[len - 1];
        if (t[i] == t[len]) len++;
        lps[i] = len;
    }
    int keep = lps.back();                  // longest palindromic prefix
    return rev.substr(0, s.size() - keep) + s;
}

int main() {

    cout << shortestPalindrome("aacecaaa") << " " << shortestPalindrome("abcd")
         << " [" << shortestPalindrome("") << "]" << endl;
    // aaacecaaa dcbabcd []

    return 0;
}
