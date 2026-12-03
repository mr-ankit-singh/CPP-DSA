/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                   07.  HOW TO IDENTIFY A STRING PATTERN                   ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Signals  →  technique
 *  ────────────────────────────────────────────────────────────────────────────
 *   SIGNAL IN THE QUESTION                       TECHNIQUE
 *   ───────────────────────────────────────────  ──────────────────────
 *   anagram, same letters, permutation           count[26]
 *   group strings that are "the same"            signature key + map
 *   one-to-one mapping (isomorphic, pattern)     two maps / first index
 *   palindrome check                             two pointers
 *   longest / count palindromic substrings       expand around centre
 *   longest substring with condition             sliding window
 *   find pattern p in text t                     KMP / Z / Rabin-Karp
 *   "prefix that is also a suffix", period       KMP lps
 *   repeated / duplicate substring               rolling hash + bin.
 *                                                search
 *   rotation of a string                         s + s
 *   parse numbers, roman, atoi, compression      simulation, careful
 *                                                index handling
 *   big numbers as strings (add, multiply)       grade-school math
 *   nested brackets / decode k[...]              stack
 *   edit / match two strings (LCS, edit)         2D DP
 *   many words, prefix queries                   Trie (Trie folder)
 *
 *
 *  Checklist before coding
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ What is the alphabet? (lower case only → cnt[26])
 *  ✔ Are substrings CONTIGUOUS (substring) or not (subsequence)?
 *  ✔ Avoid s = s + c and substr in loops → O(n²) hidden cost
 *  ✔ Edge cases: empty string, one char, all same chars, spaces,
 *    upper vs lower case, leading zeros, overflow
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   TEMPLATES                                                               ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   NEED                         CODE
 *   ───────────────────────────  ──────────────────────────────────
 *   count letters                int cnt[26]={0}; cnt[c-'a']++;
 *   split words                  stringstream ss(s); while(ss>>w)
 *   palindrome check             l=0, r=n-1, while(l<r) compare
 *   expand around centre         for c: expand(c,c), expand(c,c+1)
 *   lps (KMP)                    len=0; while(len&&p[i]!=p[len])
 *                                len=lps[len-1]; if equal len++
 *   rolling hash                 h = (h*B + v) % M
 *   remove left from window      h = (h - v*B^(m-1)%M + M) % M
 */


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Expand around centre template ->  longest palindrome length
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

int expand(const string& s, int l, int r) {
    while (l >= 0 && r < (int)s.size() && s[l] == s[r]) { l--; r++; }
    return r - l - 1;                       // length of the palindrome
}

int main() {

    string s = "forgeeksskeegfor";
    int best = 0;
    for (int c = 0; c < (int)s.size(); c++)
        best = max({best, expand(s, c, c), expand(s, c, c + 1)});
    cout << best << endl;                   // 10  ("geeksskeeg")

    return 0;
}
