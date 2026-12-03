/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                             06.  Z-ALGORITHM                              ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  The Z array
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ z[i] = length of the longest substring starting at i that is
 *    ALSO a prefix of s   (z[0] is usually set to 0 or n)
 *
 *        s = a a b x a a b
 *            0 1 2 3 4 5 6
 *
 *        i  s[i..]     match with prefix "aabxaab"     z[i]
 *        ─  ───────    ─────────────────────────────   ────
 *        1  abxaab     a ✔, b vs a ✘                     1
 *        2  bxaab      b vs a ✘                          0
 *        3  xaab       ✘                                 0
 *        4  aab        a a b ✔ (end of string)           3
 *        5  ab         a ✔, b vs a ✘                     1
 *        6  b          ✘                                 0
 *
 *        z = [0, 1, 0, 0, 3, 1, 0]
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  PATTERN SEARCH WITH Z                                               ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        build  c = p + "$" + t      ($ = a char in neither string)
 *        every i with z[i] == len(p) is a match
 *        ($ stops a match from running past the pattern)
 *
 *        p = "ab", t = "xabab"  →  c = "ab$xabab"
 *        z for c:   _ 0 0 0 2 0 2 0    → z == 2 at 4 and 6
 *        match in t at 4 - 3 = 1 and 6 - 3 = 3 ✔
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  THE [l, r] BOX  —  why it is O(n)                                   ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        Keep the rightmost segment [l, r] that matches a prefix
 *        (s[l..r] == s[0..r-l]).
 *
 *        For a new i inside the box (i <= r):
 *          s[i..r] is a copy of s[i-l .. r-l]  (we already know it!)
 *          → z[i] starts at min(r - i + 1, z[i - l])
 *          → only extend by comparing chars BEYOND r
 *
 *          s:   [ prefix ......... ]          [ l ....... i ... r ]
 *                     └ i - l ┘                         └ i ┘
 *               same characters, so z[i-l] is a lower bound for z[i]
 *
 *        r only moves right → total comparisons O(n)
 *
 *   KMP vs Z
 *  ────────────────────────────────────────────────────────────────────────────
 *   ✔ Both O(n + m). Z is often easier to remember and code.
 *   ✔ KMP's lps answers "prefix = suffix" questions directly
 *     (files 20, 21, 22). Z answers "prefix starting at i".
 */


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Build the Z array with the [l, r] box
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

vector<int> zFunction(const string& s) {
    int n = s.size();
    vector<int> z(n, 0);
    for (int i = 1, l = 0, r = 0; i < n; i++) {
        if (i <= r) z[i] = min(r - i + 1, z[i - l]);            // reuse
        while (i + z[i] < n && s[z[i]] == s[i + z[i]]) z[i]++;  // extend
        if (i + z[i] - 1 > r) { l = i; r = i + z[i] - 1; }      // new box
    }
    return z;
}

int main() {

    for (int x : zFunction("aabxaab")) cout << x << " ";
    cout << endl;                           // 0 1 0 0 3 1 0
    for (int x : zFunction("aaaaa")) cout << x << " ";
    cout << endl;                           // 0 4 3 2 1

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Pattern search ->  z on p + "$" + t
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

vector<int> zFunction(const string& s) {
    int n = s.size();
    vector<int> z(n, 0);
    for (int i = 1, l = 0, r = 0; i < n; i++) {
        if (i <= r) z[i] = min(r - i + 1, z[i - l]);
        while (i + z[i] < n && s[z[i]] == s[i + z[i]]) z[i]++;
        if (i + z[i] - 1 > r) { l = i; r = i + z[i] - 1; }
    }
    return z;
}

int main() {

    string p = "ab", t = "xabab";
    string c = p + "$" + t;
    vector<int> z = zFunction(c);
    for (int i = p.size() + 1; i < (int)c.size(); i++)
        if (z[i] == (int)p.size()) cout << i - (int)p.size() - 1 << " ";
    cout << endl;                           // 1 3

    return 0;
}
