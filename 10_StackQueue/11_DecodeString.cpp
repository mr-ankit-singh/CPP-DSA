/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                            11.  DECODE STRING                             ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Stack for nesting           Source : LeetCode 394
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Rule k[str] means str repeated k times. Brackets can be NESTED.
 *    Decode the whole string.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        "3[a]2[bc]"     → "aaabcbc"
 *        "3[a2[c]]"      → "accaccacc"     (inner first: a2[c] = acc)
 *        "2[abc]3[cd]ef" → "abcabccdcdcdef"
 *
 *  How to identify  (WHY STACK?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : NESTED structure, inner part must be finished first
 *  ✔ Reason  : when we hit '[', we must PAUSE the current string and
 *    count and start a new inner one. When we hit ']', we RESUME the
 *    most recently paused one → stack.
 *        '[' → push (current string, k), reset both
 *        ']' → pop (prev, k): current = prev + current × k
 *
 *  Stack state step by step  ("3[a2[c]]")
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        char   action                          cur      stack
 *        ────   ──────────────────────────────  ───────  ───────────────
 *        3      k = 3                           ""       []
 *        [      push ("", 3), reset             ""       [("",3)]
 *        a      cur += a                        "a"      [("",3)]
 *        2      k = 2                           "a"      [("",3)]
 *        [      push ("a", 2), reset            ""       [("",3),("a",2)]
 *        c      cur += c                        "c"      ...
 *        ]      pop ("a",2): "a" + "c"×2        "acc"    [("",3)]
 *        ]      pop ("",3):  "" + "acc"×3       "accaccacc" []   ✔
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME            SPACE
 *   ───────────────────────────────  ──────────────  ──────────
 *   1. recursion (parse until ']')   O(output size)  O(depth)
 *   2. stack of (string, k)          O(output size)  O(depth)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Recursion ->  decode(i) reads until ']' or the end
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
using namespace std;

string s;
int pos = 0;

string decode() {
    string res;
    while (pos < (int)s.size() && s[pos] != ']') {
        if (isdigit(s[pos])) {
            int k = 0;
            while (isdigit(s[pos])) k = k * 10 + (s[pos++] - '0');
            pos++;                          // skip '['
            string inner = decode();
            pos++;                          // skip ']'
            while (k--) res += inner;
        } else res += s[pos++];
    }
    return res;
}

int main() {

    s = "3[a2[c]]"; pos = 0;
    cout << decode() << endl;               // accaccacc

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Stack of (string, count) ->  '[' pushes, ']' pops and repeats
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
#include <stack>
using namespace std;

string decodeString(const string& s) {
    stack<pair<string, int>> st;
    string cur;
    int k = 0;
    for (char c : s) {
        if (isdigit(c)) k = k * 10 + (c - '0');
        else if (c == '[') {
            st.push({cur, k});
            cur.clear();
            k = 0;
        } else if (c == ']') {
            auto [prev, times] = st.top(); st.pop();
            string rep;
            while (times--) rep += cur;
            cur = prev + rep;
        } else cur += c;
    }
    return cur;
}

int main() {

    cout << decodeString("3[a]2[bc]") << endl;          // aaabcbc
    cout << decodeString("3[a2[c]]") << endl;           // accaccacc
    cout << decodeString("2[abc]3[cd]ef") << endl;      // abcabccdcdcdef
    cout << decodeString("10[x]") << endl;              // xxxxxxxxxx

    return 0;
}
