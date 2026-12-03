/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                          10.  ISOMORPHIC STRINGS                          ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : two-way character mapping  Source : LeetCode 205
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ s and t are isomorphic if the letters of s can be REPLACED to get
 *    t: same letter → always the same letter, and no two different
 *    letters → the same letter (a one-to-one mapping)
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        "egg",   "add"    → true     e→a, g→d
 *        "foo",   "bar"    → false    o→a and o→r ✘
 *        "badc",  "baba"   → false    b→b and d→b ✘ (two map to b)
 *        "paper", "title"  → true
 *
 *  How to identify  (WHY TWO MAPS?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "same structure / pattern", "one-to-one replacement"
 *  ✔ A single map s→t catches "o→a then o→r", but NOT "b→b and d→b".
 *    So check BOTH directions: s→t and t→s.
 *
 *        s = b a d c,  t = b a b a
 *
 *        i  s[i] t[i]  s→t map           t→s map           ok?
 *        ─  ──── ────  ────────────────  ────────────────  ─────
 *        0   b    b    b→b               b→b               ✔
 *        1   a    a    a→a               a→a               ✔
 *        2   d    b    d→b               b already → b ≠ d ✘ false
 *
 *  ✔ Signature way: replace each char by the index where it FIRST
 *    appeared; isomorphic ⟺ equal signatures
 *        "paper" → 0 1 0 3 4      "title" → 0 1 0 3 4  ✔
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME      SPACE
 *   ───────────────────────────────  ────────  ──────
 *   1. two maps (s→t and t→s)        O(n)      O(1) (256 chars)
 *   2. last-seen index arrays        O(n)      O(1)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Two maps ->  every pair must agree with both directions
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
using namespace std;

bool isIsomorphic(const string& s, const string& t) {
    char st[128] = {0}, ts[128] = {0};      // 0 = not mapped yet
    for (int i = 0; i < (int)s.size(); i++) {
        int a = s[i], b = t[i];
        if (st[a] == 0 && ts[b] == 0) {     // both new → link them
            st[a] = b;
            ts[b] = a;
        } else if (st[a] != b || ts[b] != a) {
            return false;                   // breaks a mapping
        }
    }
    return true;
}

int main() {

    cout << isIsomorphic("egg", "add") << isIsomorphic("foo", "bar")
         << isIsomorphic("badc", "baba") << isIsomorphic("paper", "title")
         << endl;                           // 1001

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Last-seen positions ->  s[i] and t[i] must have been seen at the
│                          same place last time
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
using namespace std;

bool isIsomorphic(const string& s, const string& t) {
    int ls[128] = {0}, lt[128] = {0};       // position + 1, 0 = unseen
    for (int i = 0; i < (int)s.size(); i++) {
        if (ls[(int)s[i]] != lt[(int)t[i]]) return false;
        ls[(int)s[i]] = lt[(int)t[i]] = i + 1;
    }
    return true;
}

int main() {

    cout << isIsomorphic("egg", "add") << isIsomorphic("foo", "bar")
         << isIsomorphic("badc", "baba") << isIsomorphic("paper", "title")
         << endl;                           // 1001

    return 0;
}
