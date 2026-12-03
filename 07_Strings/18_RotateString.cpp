/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                            18.  ROTATE STRING                             ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : s + s contains every rotation  Source : LeetCode 796
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Can s become goal after some number of left shifts (move the
 *    first char to the end)?
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        s = "abcde", goal = "cdeab"   → true
 *        s = "abcde", goal = "abced"   → false
 *
 *  How to identify  (WHY s + s?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "rotation", "circular shift", "cyclic string"
 *  ✔ Reason  : write s twice. Every rotation of s is a window of
 *    length n inside s + s.
 *
 *        s + s = a b c d e a b c d e
 *                a b c d e              shift 0
 *                  b c d e a            shift 1
 *                    c d e a b          shift 2 ← goal ✔
 *                      d e a b c        shift 3
 *                        e a b c d      shift 4
 *
 *    → goal is a rotation  ⟺  same length AND (s + s) contains goal
 *  ✔ Use KMP (file 04) for a guaranteed O(n) search
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME      SPACE
 *   ───────────────────────────────  ────────  ──────
 *   1. try all n rotations           O(n²)     O(n)
 *   2. (s + s).find(goal)            O(n²) worst, fast in practice
 *   3. KMP on s + s                  O(n)      O(n)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Try every rotation ->  compare n strings
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
using namespace std;

bool rotateString(const string& s, const string& goal) {
    if (s.size() != goal.size()) return false;
    for (int k = 0; k < (int)s.size(); k++)
        if (s.substr(k) + s.substr(0, k) == goal) return true;
    return s.empty();
}

int main() {

    cout << rotateString("abcde", "cdeab") << rotateString("abcde", "abced")
         << endl;                           // 10

    return 0;
}


/*
┌── Approach 2 + 3 ─────────────────────────────────────────────────────────┐
│  s + s contains goal ->  with find, and with KMP
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
#include <vector>
using namespace std;

bool kmpContains(const string& t, const string& p) {
    int m = p.size();
    if (m == 0) return true;
    vector<int> lps(m, 0);
    for (int i = 1, len = 0; i < m; i++) {
        while (len > 0 && p[i] != p[len]) len = lps[len - 1];
        if (p[i] == p[len]) len++;
        lps[i] = len;
    }
    for (int i = 0, j = 0; i < (int)t.size(); i++) {
        while (j > 0 && t[i] != p[j]) j = lps[j - 1];
        if (t[i] == p[j]) j++;
        if (j == m) return true;
    }
    return false;
}

int main() {

    string s = "abcde", g = "cdeab";
    cout << (s.size() == g.size() && (s + s).find(g) != string::npos);
    cout << (s.size() == g.size() && kmpContains(s + s, g)) << endl;   // 11

    return 0;
}
