/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                          14.  STRING COMPRESSION                          ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : read pointer + write pointer (in place)  Source : LC 443
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Compress groups of repeated chars IN PLACE: a group of length 1
 *    stays "c", a longer group becomes "c" + its count (digits as
 *    separate chars). Return the new length.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        [a a b b c c c]           → 6   "a2b2c3"
 *        [a]                       → 1   "a"
 *        [a b b b b b b b b b b b b] → 4 "ab12"
 *
 *  How to identify  (WHY TWO POINTERS?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "in place", output is never LONGER than the input
 *    → a WRITE pointer w can never overtake the READ pointer r
 *  ✔ r finds the end of a group, w writes char + count digits
 *
 *        index :  0  1  2  3  4  5  6
 *        chars :  a  a  b  b  c  c  c
 *
 *        group   r range   write                      w after
 *        ─────   ───────   ────────────────────────   ───────
 *        a×2     0..1      chars[0]='a', chars[1]='2'    2
 *        b×2     2..3      chars[2]='b', chars[3]='2'    4
 *        c×3     4..6      chars[4]='c', chars[5]='3'    6
 *
 *        result: a 2 b 2 c 3 | c   → length 6 ✔
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME      SPACE
 *   ───────────────────────────────  ────────  ──────
 *   1. build a new string, copy back O(n)      O(n)
 *   2. read / write pointers         O(n)      O(1)
 */


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Read / write pointers (BEST) ->  w never passes r
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
using namespace std;

int compress(vector<char>& c) {
    int n = c.size(), w = 0, r = 0;
    while (r < n) {
        char ch = c[r];
        int start = r;
        while (r < n && c[r] == ch) r++;    // end of the group
        c[w++] = ch;
        int len = r - start;
        if (len > 1)
            for (char d : to_string(len)) c[w++] = d;   // "12" → '1','2'
    }
    return w;
}

int main() {

    for (string s : {"aabbccc", "a", "abbbbbbbbbbbb"}) {
        vector<char> v(s.begin(), s.end());
        int len = compress(v);
        cout << len << " " << string(v.begin(), v.begin() + len) << endl;
    }
    // 6 a2b2c3
    // 1 a
    // 4 ab12

    return 0;
}
