/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                       13.  MINIMUM WINDOW SUBSTRING                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Variable window (shortest)  Source : LeetCode 76
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Return the SHORTEST substring of s that contains every character
 *    of t (with duplicates). "" if none.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        s = "ADOBECODEBANC",  t = "ABC"
 *
 *        A D O B E C O D E B A N C
 *                            └─────┘   "BANC" has A, B, C → length 4
 *        Output : "BANC"
 *
 *  How to identify  (WHY SLIDING WINDOW?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "minimum window", "contains all characters of t"
 *  ✔ Reason  : a window that contains t stays valid when it grows
 *    (monotonic) → SHORTEST pattern: grow r until valid, then shrink l
 *    WHILE still valid, recording the best.
 *  ✔ State   : need[c] = how many of c we still need (start = counts
 *    of t). `missing` = total characters still needed. Window valid ⇔
 *    missing == 0.
 *
 *        grow r:   if need[s[r]] > 0 → missing--;   need[s[r]]--
 *        shrink l: need[s[l]]++;  if need[s[l]] > 0 → missing++
 *
 *        valid windows found while sliding:
 *
 *        "ADOBEC"        len 6   (first time missing hits 0)
 *        "DOBECODEBA"    len 10  (after dropping A and growing to A)
 *        "CODEBA"        len 6
 *        "BANC"          len 4   ✔ shortest
 *
 *  Approaches  (n = |s|, m = |t|)
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME          SPACE
 *   ───────────────────────────────  ────────────  ──────
 *   1. every substring + check       O(n² × 58)    O(58)
 *   2. sliding window + missing      O(n + m)      O(128)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Brute force ->  for each start, extend until it covers t
│  ✔ O(n²) checks with a 128 counter array
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
#include <climits>
using namespace std;

int main() {

    string s = "ADOBECODEBANC", t = "ABC";
    int bestLen = INT_MAX, bestStart = 0;
    for (int i = 0; i < (int)s.size(); i++) {
        int need[128] = {0}, missing = t.size();
        for (char c : t) need[(int)c]++;
        for (int j = i; j < (int)s.size(); j++) {
            if (need[(int)s[j]]-- > 0) missing--;
            if (missing == 0) {
                if (j - i + 1 < bestLen) { bestLen = j - i + 1; bestStart = i; }
                break;
            }
        }
    }
    cout << (bestLen == INT_MAX ? "" : s.substr(bestStart, bestLen)) << endl;
    // BANC

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Sliding window (BEST) ->  need[] + missing, shrink while valid
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
#include <climits>
using namespace std;

string minWindow(const string& s, const string& t) {
    int need[128] = {0};
    for (char c : t) need[(int)c]++;
    int missing = t.size(), l = 0, bestLen = INT_MAX, bestStart = 0;
    for (int r = 0; r < (int)s.size(); r++) {
        if (need[(int)s[r]]-- > 0) missing--;           // useful char
        while (missing == 0) {                          // valid
            if (r - l + 1 < bestLen) { bestLen = r - l + 1; bestStart = l; }
            if (++need[(int)s[l]] > 0) missing++;       // lost a needed
            l++;
        }
    }
    return bestLen == INT_MAX ? "" : s.substr(bestStart, bestLen);
}

int main() {

    cout << minWindow("ADOBECODEBANC", "ABC") << endl;  // BANC
    cout << minWindow("a", "a") << endl;                // a
    cout << "[" << minWindow("a", "aa") << "]" << endl; // []

    return 0;
}
