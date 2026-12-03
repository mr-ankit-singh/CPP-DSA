/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                24.  ★ PALINDROMIC SUBSTRINGS  (count all)                 ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : expand around centre  Source : LeetCode 647
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Count all substrings of s that are palindromes (same substring
 *    at different positions counts separately)
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        "abc"   → 3     a, b, c
 *        "aaa"   → 6     a, a, a, aa, aa, aaa
 *
 *  How to identify  (WHY EXPAND AROUND CENTRE?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "palindromic substrings" (count / longest)
 *  ✔ Reason  : every palindrome has a CENTRE. Start at the centre and
 *    grow outwards while both ends match — each successful step is
 *    one more palindrome. There are 2n - 1 centres:
 *        n centres ON a char        (odd length:  "aba")
 *        n - 1 centres BETWEEN chars (even length: "abba")
 *
 *        s = a a a
 *
 *        centre        expansions found              count
 *        ────────────  ────────────────────────────  ─────
 *        on 0          "a"                             1
 *        between 0,1   "aa"                            1
 *        on 1          "a", "aaa"                      2
 *        between 1,2   "aa"                            1
 *        on 2          "a"                             1
 *                                                total 6 ✔
 *
 *        expansion picture (centre on index 1):
 *
 *              a [a] a        l = r = 1        ✔ "a"
 *             [a  a  a]       l = 0, r = 2     ✔ "aaa"
 *           ✘  out of range   stop
 *
 *  ✔ DP alternative: pal[i][j] = s[i]==s[j] && pal[i+1][j-1]
 *    (16_DP/25 uses it for the longest one) — same O(n²) time, but O(n²)
 *    memory. Manacher's algorithm does it in O(n) (rarely asked).
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME      SPACE
 *   ───────────────────────────────  ────────  ──────
 *   1. every substring, check it     O(n³)     O(1)
 *   2. DP table                      O(n²)     O(n²)
 *   3. expand around centre (best)   O(n²)     O(1)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Brute force ->  check every substring with two pointers
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
using namespace std;

int countSubstrings(const string& s) {
    int n = s.size(), cnt = 0;
    for (int i = 0; i < n; i++)
        for (int j = i; j < n; j++) {
            int l = i, r = j;
            while (l < r && s[l] == s[r]) { l++; r--; }
            if (l >= r) cnt++;
        }
    return cnt;
}

int main() {

    cout << countSubstrings("abc") << " " << countSubstrings("aaa") << endl;
    // 3 6

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  DP ->  pal[i][j] from shorter to longer substrings
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
#include <vector>
using namespace std;

int countSubstrings(const string& s) {
    int n = s.size(), cnt = 0;
    vector<vector<bool>> pal(n, vector<bool>(n, false));
    for (int i = n - 1; i >= 0; i--)
        for (int j = i; j < n; j++) {
            pal[i][j] = s[i] == s[j] && (j - i < 2 || pal[i + 1][j - 1]);
            if (pal[i][j]) cnt++;
        }
    return cnt;
}

int main() {

    cout << countSubstrings("abc") << " " << countSubstrings("aaa") << endl;
    // 3 6

    return 0;
}


/*
┌── Approach 3 ─────────────────────────────────────────────────────────────┐
│  Expand around centre (BEST) ->  2n - 1 centres, grow while equal
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
using namespace std;

int expand(const string& s, int l, int r) {
    int cnt = 0;
    while (l >= 0 && r < (int)s.size() && s[l] == s[r]) {
        cnt++;                              // s[l..r] is a palindrome
        l--;
        r++;
    }
    return cnt;
}

int countSubstrings(const string& s) {
    int total = 0;
    for (int c = 0; c < (int)s.size(); c++)
        total += expand(s, c, c) + expand(s, c, c + 1);     // odd + even
    return total;
}

int main() {

    cout << countSubstrings("abc") << " " << countSubstrings("aaa") << " "
         << countSubstrings("abba") << endl;    // 3 6 6

    return 0;
}
