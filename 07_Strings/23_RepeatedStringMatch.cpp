/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                        23.  REPEATED STRING MATCH                         ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : repeat until long enough, then search  Source : LC 686
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Minimum number of times to repeat a so that b is a substring of
 *    the result. -1 if impossible.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        a = "abcd", b = "cdabcdab"   → 3   ("abcdabcdabcd")
 *        a = "a",    b = "aa"         → 2
 *        a = "abc",  b = "wxyz"       → -1
 *
 *  How to identify  (WHY ONLY q OR q + 1?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "repeat a string until it contains another"
 *  ✔ Reason  : b must be covered by the repeats. The smallest count
 *    that is long enough is q = ceil(|b| / |a|). b may start in the
 *    MIDDLE of a copy, so it may need ONE more copy. More than q + 1
 *    never helps (the pattern just repeats).
 *
 *        a = abcd,  b = cdabcdab (8),  q = 8 / 4 = 2
 *
 *        q = 2:  a b c d a b c d          no match
 *        q = 3:  a b c d a b c d a b c d
 *                    └── c d a b c d a b ──┘  found ✔ → 3
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME             SPACE
 *   ───────────────────────────────  ───────────────  ──────────
 *   1. repeat q, q+1 + find          O(n × m) worst   O(n + m)
 *   2. repeat q+1 + KMP              O(n + m)         O(n + m)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Build q copies, check, add one more, check
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
using namespace std;

int repeatedStringMatch(const string& a, const string& b) {
    string t;
    int q = 0;
    while (t.size() < b.size()) { t += a; q++; }
    if (t.find(b) != string::npos) return q;
    t += a;
    if (t.find(b) != string::npos) return q + 1;
    return -1;
}

int main() {

    cout << repeatedStringMatch("abcd", "cdabcdab") << " "
         << repeatedStringMatch("a", "aa") << " "
         << repeatedStringMatch("abc", "wxyz") << endl;     // 3 2 -1

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  KMP on q + 1 copies ->  the match END tells how many copies needed
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
#include <vector>
using namespace std;

int repeatedStringMatch(const string& a, const string& b) {
    int m = b.size(), n = a.size();
    vector<int> lps(m, 0);
    for (int i = 1, len = 0; i < m; i++) {
        while (len > 0 && b[i] != b[len]) len = lps[len - 1];
        if (b[i] == b[len]) len++;
        lps[i] = len;
    }
    int limit = (m + n - 1) / n + 1;        // q + 1 copies
    for (int i = 0, j = 0; i < limit * n; i++) {
        char c = a[i % n];                  // virtual repeated text
        while (j > 0 && c != b[j]) j = lps[j - 1];
        if (c == b[j]) j++;
        if (j == m) return i / n + 1;       // copies used up to index i
    }
    return -1;
}

int main() {

    cout << repeatedStringMatch("abcd", "cdabcdab") << " "
         << repeatedStringMatch("a", "aa") << " "
         << repeatedStringMatch("abc", "wxyz") << " "
         << repeatedStringMatch("abc", "cabcabca") << endl; // 3 2 -1 4

    return 0;
}
