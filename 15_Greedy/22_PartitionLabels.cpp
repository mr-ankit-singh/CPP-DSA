/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                          22.  ★ PARTITION LABELS                          ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : last occurrence = interval end, extend greedily  LC 763
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Split s into as MANY parts as possible so each letter appears in
 *    at most one part. Return the part sizes.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        s = "ababcbacadefegdehijhklij"   → [9, 7, 8]
 *             "ababcbaca" "defegde" "hijhklij"
 *
 *  How to identify  (WHY INTERVALS?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "each letter in one part", maximise parts
 *  ✔ Reason  : each letter covers the interval [first, last] of its
 *    positions. A part must contain whole intervals → merge
 *    overlapping intervals; each merged block is one part.
 *    Simple form: walk i, end = max(end, last[s[i]]); when i == end,
 *    the part is closed (nothing inside reaches further).
 *
 *        index: 0 1 2 3 4 5 6 7 8 9 ...
 *        s    : a b a b c b a c a d ...
 *        last : a=8  b=5  c=7  d=14 e=15 ...
 *
 *        i   char  last[char]  end   i == end?
 *        ─   ────  ──────────  ───   ─────────
 *        0    a        8         8
 *        1    b        5         8
 *        4    c        7         8
 *        8    a        8         8   ✔ cut → size 9
 *        9    d       14        14
 *       10    e       15        15   ...
 *       15    e       15        15   ✔ cut → size 7
 *
 *        a: [0 ─────────────── 8]
 *        b:   [1 ───── 5]
 *        c:         [4 ──── 7]           → merged block [0, 8]
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME      SPACE
 *   ───────────────────────────────  ────────  ──────
 *   1. build intervals, merge        O(n)      O(26)
 *   2. last index + running end      O(n)      O(26)
 */


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Last index + running end (BEST) ->  cut when i == end
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

vector<int> partitionLabels(const string& s) {
    int last[26];
    for (int i = 0; i < (int)s.size(); i++) last[s[i] - 'a'] = i;
    vector<int> res;
    int start = 0, end = 0;
    for (int i = 0; i < (int)s.size(); i++) {
        end = max(end, last[s[i] - 'a']);
        if (i == end) {                     // the part can close here
            res.push_back(end - start + 1);
            start = i + 1;
        }
    }
    return res;
}

int main() {

    for (int x : partitionLabels("ababcbacadefegdehijhklij")) cout << x << " ";
    cout << endl;                           // 9 7 8
    for (int x : partitionLabels("eccbbbbdec")) cout << x << " ";
    cout << endl;                           // 10

    return 0;
}
