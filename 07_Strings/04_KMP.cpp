/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║             04.  ★ KMP  —  KNUTH-MORRIS-PRATT PATTERN SEARCH              ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  The problem with the naive search
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Find pattern p (length m) inside text t (length n).
 *  ✔ Naive: try every start, compare char by char. On a mismatch,
 *    move the start by 1 and compare AGAIN from the pattern's first
 *    char → O(n × m)
 *
 *        t = a a a a a a a b        p = a a a b
 *            a a a ✘                 start 0: 3 matches, then fail
 *              a a a ✘               start 1: re-checks the same a's
 *                a a a ✘             ... wasted work
 *
 *  ✔ KMP: when a mismatch happens after matching j chars, we ALREADY
 *    KNOW those j chars (they equal p[0..j-1]). Use that knowledge to
 *    jump: the text pointer NEVER moves back → O(n + m)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  THE LPS ARRAY  (Longest Proper Prefix that is also a Suffix)        ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        lps[i] = length of the longest PROPER prefix of p[0..i]
 *                 that is ALSO a suffix of p[0..i]
 *        (proper = not the whole string)
 *
 *        p = a b a b a c a
 *
 *        i  p[0..i]   longest prefix = suffix        lps[i]
 *        ─  ───────   ────────────────────────────   ──────
 *        0  a         (none, must be proper)            0
 *        1  ab        -                                 0
 *        2  aba       "a"   a·b·[a]                     1
 *        3  abab      "ab"  ab·[ab]                     2
 *        4  ababa     "aba" ab·[aba]                    3
 *        5  ababac    -    (nothing ends with c)        0
 *        6  ababaca   "a"                               1
 *
 *        lps = [0, 0, 1, 2, 3, 0, 1]
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  HOW LPS IS USED IN THE SEARCH                                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        matched j chars, then t[i] != p[j]:
 *        the last lps[j-1] chars we matched are ALSO the first
 *        lps[j-1] chars of p → they are already matched!
 *        → set j = lps[j-1] and compare t[i] again (i does NOT move)
 *
 *        t = a b a b a b a c a       p = a b a b a c a
 *            a b a b a ✘             matched "ababa" (j = 5), t[5]=b ≠ c
 *                                    lps[4] = 3 → "aba" is still matched
 *                a b a b a c a       slide p so its "aba" sits under
 *                └───┘               the text's last "aba", j = 3
 *                                    t[5]=b == p[3]=b ✔ continue → found
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  BUILDING LPS  (the pattern matched against itself)                  ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        len = length of the current prefix-suffix
 *        for i = 1..m-1:
 *            while len > 0 and p[i] != p[len]:  len = lps[len - 1]
 *            if p[i] == p[len]:  len++
 *            lps[i] = len
 *
 *        i  p[i]  compare p[i] vs p[len]       len after   lps[i]
 *        ─  ────  ──────────────────────────   ─────────   ──────
 *        1   b    b vs p[0]=a  ✘                  0           0
 *        2   a    a vs p[0]=a  ✔                  1           1
 *        3   b    b vs p[1]=b  ✔                  2           2
 *        4   a    a vs p[2]=a  ✔                  3           3
 *        5   c    c vs p[3]=b ✘ → len=lps[2]=1
 *                 c vs p[1]=b ✘ → len=lps[0]=0
 *                 c vs p[0]=a ✘                   0           0
 *        6   a    a vs p[0]=a  ✔                  1           1
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   4)  WHY O(n + m)?                                                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        i only moves forward (n steps). j goes up by at most 1 per
 *        step and every "j = lps[j-1]" makes it smaller → total
 *        decreases <= total increases <= n. Same for building lps.
 */


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Build the LPS array ->  print it
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
using namespace std;

vector<int> buildLPS(const string& p) {
    int m = p.size();
    vector<int> lps(m, 0);
    int len = 0;
    for (int i = 1; i < m; i++) {
        while (len > 0 && p[i] != p[len]) len = lps[len - 1];   // fall back
        if (p[i] == p[len]) len++;
        lps[i] = len;
    }
    return lps;
}

int main() {

    for (string p : {"ababaca", "aabaaab", "aaaa", "abcd"}) {
        cout << p << ": ";
        for (int x : buildLPS(p)) cout << x << " ";
        cout << endl;
    }
    // ababaca: 0 0 1 2 3 0 1
    // aabaaab: 0 1 0 1 2 2 3
    // aaaa: 0 1 2 3
    // abcd: 0 0 0 0

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Naive search vs KMP search ->  all match positions
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
using namespace std;

vector<int> naive(const string& t, const string& p) {
    vector<int> res;
    for (int s = 0; s + p.size() <= t.size(); s++)
        if (t.compare(s, p.size(), p) == 0) res.push_back(s);
    return res;
}

vector<int> kmp(const string& t, const string& p) {
    int m = p.size();
    vector<int> lps(m, 0), res;
    for (int i = 1, len = 0; i < m; i++) {
        while (len > 0 && p[i] != p[len]) len = lps[len - 1];
        if (p[i] == p[len]) len++;
        lps[i] = len;
    }
    for (int i = 0, j = 0; i < (int)t.size(); i++) {
        while (j > 0 && t[i] != p[j]) j = lps[j - 1];   // i never goes back
        if (t[i] == p[j]) j++;
        if (j == m) {                       // full match ends at i
            res.push_back(i - m + 1);
            j = lps[j - 1];                 // keep searching (overlaps)
        }
    }
    return res;
}

int main() {

    string t = "ababababaca", p = "ababaca";
    for (int x : naive(t, p)) cout << x << " ";
    cout << "| ";
    for (int x : kmp(t, p)) cout << x << " ";
    cout << endl;                           // 4 | 4

    for (int x : kmp("aaaaa", "aa")) cout << x << " ";
    cout << endl;                           // 0 1 2 3

    return 0;
}
