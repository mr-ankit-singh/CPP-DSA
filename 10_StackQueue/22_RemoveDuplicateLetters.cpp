/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║          22.  ★ REMOVE DUPLICATE LETTERS  (smallest subsequence)          ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Increasing stack + "seen" + last index  Source : LC 316
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Remove duplicate letters so every letter appears EXACTLY once,
 *    and the result is the lexicographically SMALLEST possible
 *    (relative order of kept letters stays the same)
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        s = "bcabc"      → "abc"
 *        s = "cbacdcbc"   → "acdb"
 *
 *  How to identify  (WHY MONOTONIC STACK?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "smallest / largest result by removing characters,
 *    order preserved" → same family as Remove K Digits (file 20)
 *  ✔ Reason  : we want small letters in front. If the top of the
 *    stack is BIGGER than the new letter AND that top letter appears
 *    again LATER, pop it (we can take it later in a better position).
 *  ✔ Two extra rules:
 *        1. last[c]  = last index of c → "can I drop it safely?"
 *        2. inStack[c] → letter already used? then skip it
 *
 *  Stack state step by step  ("cbacdcbc")
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        last index:  a=2  b=6  c=7  d=4
 *
 *        i  ch  action                                       stack
 *        ─  ──  ───────────────────────────────────────────  ──────
 *        0  c   push                                         c
 *        1  b   c > b and c comes later (7) → pop c, push b  b
 *        2  a   b > a and b comes later (6) → pop b, push a  a
 *        3  c   push                                         a c
 *        4  d   push                                         a c d
 *        5  c   c already in stack → skip                    a c d
 *        6  b   d > b but d never comes again (4 < 6)        a c d b
 *               → can't pop, push b
 *        7  c   c already in stack → skip                    a c d b
 *
 *        result "acdb" ✔
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME      SPACE
 *   ───────────────────────────────  ────────  ──────────────
 *   1. greedy: pick smallest valid   O(26 × n) O(n)
 *      first letter, recurse
 *   2. monotonic stack (best)        O(n)      O(26) + result
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Greedy recursion ->  first letter = smallest c whose suffix still
│                       contains every remaining letter
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
#include <set>
using namespace std;

string smallest(const string& s) {
    if (s.empty()) return "";
    int cnt[26] = {0};
    for (char c : s) cnt[c - 'a']++;
    int pos = 0;
    for (int i = 0; i < (int)s.size(); i++) {
        if (s[i] < s[pos]) pos = i;
        if (--cnt[s[i] - 'a'] == 0) break;  // s[i] last copy: stop
    }
    string rest;                            // after pos, drop s[pos]
    for (int i = pos + 1; i < (int)s.size(); i++)
        if (s[i] != s[pos]) rest += s[i];
    return s[pos] + smallest(rest);
}

int main() {

    cout << smallest("bcabc") << " " << smallest("cbacdcbc") << endl;
    // abc acdb

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Monotonic stack (BEST) ->  pop bigger tops that appear again later
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
using namespace std;

string removeDuplicateLetters(const string& s) {
    int last[26];
    bool inStack[26] = {false};
    for (int i = 0; i < (int)s.size(); i++) last[s[i] - 'a'] = i;
    string st;
    for (int i = 0; i < (int)s.size(); i++) {
        char c = s[i];
        if (inStack[c - 'a']) continue;     // already placed
        while (!st.empty() && st.back() > c && last[st.back() - 'a'] > i) {
            inStack[st.back() - 'a'] = false;
            st.pop_back();
        }
        st.push_back(c);
        inStack[c - 'a'] = true;
    }
    return st;
}

int main() {

    cout << removeDuplicateLetters("bcabc") << endl;        // abc
    cout << removeDuplicateLetters("cbacdcbc") << endl;     // acdb
    cout << removeDuplicateLetters("leetcode") << endl;     // letcod

    return 0;
}
