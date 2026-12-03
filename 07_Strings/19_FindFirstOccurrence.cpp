/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║          19.  ★ FIND THE INDEX OF THE FIRST OCCURRENCE  (strStr)          ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : KMP / Rabin-Karp / Z  Source : LeetCode 28
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Return the index of the first occurrence of needle in haystack,
 *    or -1 if it is not there
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        haystack = "sadbutsad", needle = "sad"     → 0
 *        haystack = "leetcode",  needle = "leeto"   → -1
 *
 *  How to identify  (WHY KMP?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "find pattern in text" — the textbook pattern-matching
 *    question. Naive works for small inputs; interviewers then ask
 *    for O(n + m) → KMP (file 04), Rabin-Karp (05), or Z (06)
 *
 *  KMP trace  (haystack = "aabaaac", needle = "aaac")
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        lps("aaac") = [0, 1, 2, 0]
 *
 *        i  t[i]  j before  compare        j after
 *        ─  ────  ────────  ─────────────  ─────────────────────
 *        0   a       0      a == a ✔         1
 *        1   a       1      a == a ✔         2
 *        2   b       2      b vs a ✘ → j=lps[1]=1
 *                           b vs a ✘ → j=lps[0]=0
 *                           b vs a ✘         0
 *        3   a       0      ✔                1
 *        4   a       1      ✔                2
 *        5   a       2      ✔                3
 *        6   c       3      c == c ✔         4 = m → found at 6-4+1 = 3
 *
 *  Approaches  (n = text, m = pattern)
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME           SPACE
 *   ───────────────────────────────  ─────────────  ──────
 *   1. naive (every start)           O(n × m)       O(1)
 *   2. KMP                           O(n + m)       O(m)
 *   3. Z on needle + "$" + haystack  O(n + m)       O(n + m)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Naive ->  try every start, compare up to m chars
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
using namespace std;

int strStr(const string& t, const string& p) {
    int n = t.size(), m = p.size();
    for (int s = 0; s + m <= n; s++) {
        int k = 0;
        while (k < m && t[s + k] == p[k]) k++;
        if (k == m) return s;
    }
    return -1;
}

int main() {

    cout << strStr("sadbutsad", "sad") << " " << strStr("leetcode", "leeto")
         << " " << strStr("aabaaac", "aaac") << endl;  // 0 -1 3

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  KMP (BEST) ->  text pointer never moves back
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
#include <vector>
using namespace std;

int strStr(const string& t, const string& p) {
    int m = p.size();
    vector<int> lps(m, 0);
    for (int i = 1, len = 0; i < m; i++) {
        while (len > 0 && p[i] != p[len]) len = lps[len - 1];
        if (p[i] == p[len]) len++;
        lps[i] = len;
    }
    for (int i = 0, j = 0; i < (int)t.size(); i++) {
        while (j > 0 && t[i] != p[j]) j = lps[j - 1];
        if (t[i] == p[j]) j++;
        if (j == m) return i - m + 1;
    }
    return -1;
}

int main() {

    cout << strStr("sadbutsad", "sad") << " " << strStr("leetcode", "leeto")
         << " " << strStr("aabaaac", "aaac") << endl;  // 0 -1 3

    return 0;
}


/*
┌── Approach 3 ─────────────────────────────────────────────────────────────┐
│  Z-algorithm ->  first i with z[i] == m in needle + "$" + haystack
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;

int strStr(const string& t, const string& p) {
    string c = p + "$" + t;
    int n = c.size(), m = p.size();
    vector<int> z(n, 0);
    for (int i = 1, l = 0, r = 0; i < n; i++) {
        if (i <= r) z[i] = min(r - i + 1, z[i - l]);
        while (i + z[i] < n && c[z[i]] == c[i + z[i]]) z[i]++;
        if (i + z[i] - 1 > r) { l = i; r = i + z[i] - 1; }
        if (z[i] == m) return i - m - 1;
    }
    return -1;
}

int main() {

    cout << strStr("sadbutsad", "sad") << " " << strStr("leetcode", "leeto")
         << " " << strStr("aabaaac", "aaac") << endl;  // 0 -1 3

    return 0;
}
