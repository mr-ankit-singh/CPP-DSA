/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                              32.  GRAY CODE                               ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : gray(i) = i ^ (i >> 1)  /  reflect  Source : LeetCode 89
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Return a sequence of all 2ⁿ n-bit numbers, starting at 0, where
 *    every two NEIGHBOURS differ in EXACTLY ONE bit (also the last
 *    and the first).
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        n = 2  → [0, 1, 3, 2]       00 01 11 10
 *        n = 3  → [0, 1, 3, 2, 6, 7, 5, 4]
 *
 *  How to identify  (WHY BITS?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "consecutive values differ by one bit"
 *  ✔ Way 1 — REFLECT: take the list for n-1, write it again in
 *    REVERSE order, and put a 1 in front of the reversed copy
 *
 *        n=1      n=2              n=3
 *        ───      ───              ───
 *        0        0 0              0 00
 *        1        0 1              0 01
 *                 ─── mirror       0 11
 *                 1 1              0 10
 *                 1 0              ──── mirror
 *                                  1 10
 *                                  1 11
 *                                  1 01
 *                                  1 00
 *
 *    WHY it works: inside each half neighbours already differ by one
 *    bit; at the mirror line the two numbers are the SAME except the
 *    new front bit; and the last (1 00) differs from the first (0 00)
 *    only in the front bit.
 *
 *  ✔ Way 2 — FORMULA: gray(i) = i ^ (i >> 1)
 *        (each gray bit = "does bit k differ from bit k+1 in i?")
 *
 *        i   binary   i >> 1   i ^ (i>>1)
 *        ─   ──────   ──────   ──────────
 *        0    000      000       000 = 0
 *        1    001      000       001 = 1
 *        2    010      001       011 = 3
 *        3    011      001       010 = 2
 *        4    100      010       110 = 6
 *        5    101      010       111 = 7
 *        6    110      011       101 = 5
 *        7    111      011       100 = 4
 *
 *    WHY one bit changes: i → i+1 flips a block "0 1 1 ... 1" into
 *    "1 0 0 ... 0". Inside the block neighbouring bits stay EQUAL to
 *    each other (all 1s → all 0s), so their XOR pairs don't change.
 *    Only the pair at the block's top edge changes → one gray bit.
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME      SPACE
 *   ───────────────────────────────  ────────  ──────
 *   1. reflect and prefix            O(2ⁿ)     O(2ⁿ)
 *   2. i ^ (i >> 1)  (best)          O(2ⁿ)     O(2ⁿ) output only
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Reflect ->  append the reversed list with the new top bit set
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

vector<int> grayCode(int n) {
    vector<int> res = {0};
    for (int b = 0; b < n; b++)
        for (int i = res.size() - 1; i >= 0; i--)
            res.push_back(res[i] | (1 << b));       // mirror + front bit
    return res;
}

int main() {

    for (int v : grayCode(3)) cout << v << " ";
    cout << endl;                           // 0 1 3 2 6 7 5 4

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Formula (BEST) ->  gray(i) = i ^ (i >> 1)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <bitset>
using namespace std;

vector<int> grayCode(int n) {
    vector<int> res;
    for (int i = 0; i < (1 << n); i++) res.push_back(i ^ (i >> 1));
    return res;
}

int main() {

    for (int v : grayCode(2)) cout << v << " ";
    cout << endl;                           // 0 1 3 2
    for (int v : grayCode(3)) cout << bitset<3>(v) << " ";
    cout << endl;                           // 000 001 011 010 110 111 101 100

    return 0;
}
