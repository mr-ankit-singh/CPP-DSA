/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                            16.  IS SUBSEQUENCE                            ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Two strings, two pointers   Source : LeetCode 392
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Is s a SUBSEQUENCE of t? (s's letters appear in t in the same
 *    order, gaps allowed)
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        s = "abc",  t = "ahbgdc"   → true
 *
 *        t :  a  h  b  g  d  c
 *             ▲     ▲        ▲
 *        s :  a     b        c        matched in order ✔
 *
 *        s = "axc",  t = "ahbgdc"   → false  (no x)
 *
 *  How to identify  (WHY TWO POINTERS?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "subsequence", "in the same order", two strings
 *  ✔ Reason  : walk t with j; i points to the next letter of s we
 *    still need. Match → i++. Always j++. If i reaches the end of s →
 *    true. Greedy matching the EARLIEST possible letter is always safe.
 *
 *        i (s)   j (t)   s[i] == t[j]?
 *        ─────   ─────   ─────────────
 *        0 a     0 a     yes → i=1
 *        1 b     1 h     no
 *        1 b     2 b     yes → i=2
 *        2 c     3 g     no
 *        2 c     4 d     no
 *        2 c     5 c     yes → i=3 = len(s) → true ✔
 *
 *  ✔ Follow-up (many s strings, one huge t): store positions of each
 *    letter of t, then binary search the next position → block 2
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME                 SPACE
 *   ───────────────────────────────  ───────────────────  ──────
 *   1. two pointers                  O(|t|)               O(1)
 *   2. positions + binary search     O(|t| + |s| log|t|)  O(|t|)
 *      (best for MANY queries)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Two pointers (BEST for one query) ->  match greedily
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
using namespace std;

bool isSubsequence(const string& s, const string& t) {
    int i = 0;
    for (int j = 0; j < (int)t.size() && i < (int)s.size(); j++)
        if (s[i] == t[j]) i++;
    return i == (int)s.size();
}

int main() {

    cout << boolalpha << isSubsequence("abc", "ahbgdc") << " "
         << isSubsequence("axc", "ahbgdc") << endl;     // true false

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Positions + binary search ->  for many s strings against one t
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;

int main() {

    string t = "ahbgdc";
    vector<vector<int>> pos(26);
    for (int j = 0; j < (int)t.size(); j++) pos[t[j] - 'a'].push_back(j);

    auto check = [&](const string& s) {
        int cur = -1;                       // last used index in t
        for (char c : s) {
            auto& v = pos[c - 'a'];
            auto it = upper_bound(v.begin(), v.end(), cur);
            if (it == v.end()) return false;
            cur = *it;
        }
        return true;
    };
    cout << boolalpha << check("abc") << " " << check("axc") << " "
         << check("hgc") << endl;           // true false true

    return 0;
}
