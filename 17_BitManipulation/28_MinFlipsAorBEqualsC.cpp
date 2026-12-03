/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                 28.  MINIMUM FLIPS TO MAKE a OR b EQUAL c                 ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : decide each bit independently  Source : LeetCode 1318
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Flip bits of a and b (any number of single-bit flips) so that
 *    (a | b) == c. Return the minimum number of flips.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        a = 2, b = 6, c = 5   → 3
 *
 *  How to identify  (WHY BIT BY BIT?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : condition on a | b (or &, ^) → every bit position is
 *    a SEPARATE small problem (OR has no carry between bits)
 *  ✔ Rules for one position:
 *
 *        c bit   a bit  b bit   flips needed   why
 *        ─────   ─────  ─────   ────────────   ──────────────────────
 *          1       0      0          1         turn on one of them
 *          1      other cases        0         OR is already 1
 *          0       a      b        a + b       both must become 0
 *
 *  Trace
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *              bit 2  bit 1  bit 0
 *        a = 2   0      1      0
 *        b = 6   1      1      0
 *        c = 5   1      0      1
 *        ─────────────────────────
 *        flips   0      2      1        total = 3 ✔
 *                │      │      └ c=1, a|b=0 → 1 flip
 *                │      └ c=0, a=1 b=1 → 2 flips
 *                └ c=1, b=1 already → 0
 *
 *  ✔ One-liner: popcount((a | b) ^ c)  counts positions that are wrong,
 *    plus popcount(a & b & ~c) for positions where c=0 and BOTH are 1
 *    (those need 2 flips, the first part counted only 1)
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME      SPACE
 *   ───────────────────────────────  ────────  ──────
 *   1. check 32 bit positions        O(32)     O(1)
 *   2. two popcounts                 O(1)      O(1)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Bit by bit ->  apply the rules table
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
using namespace std;

int minFlips(int a, int b, int c) {
    int flips = 0;
    for (int i = 0; i < 31; i++) {
        int x = (a >> i) & 1, y = (b >> i) & 1, z = (c >> i) & 1;
        if (z == 1) flips += (x == 0 && y == 0);
        else flips += x + y;
    }
    return flips;
}

int main() {

    cout << minFlips(2, 6, 5) << " " << minFlips(4, 2, 7) << " "
         << minFlips(1, 2, 3) << endl;      // 3 1 0

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Two popcounts ->  wrong positions + extra flip where both are 1
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
using namespace std;

int minFlips(int a, int b, int c) {
    return __builtin_popcount((a | b) ^ c) + __builtin_popcount(a & b & ~c);
}

int main() {

    cout << minFlips(2, 6, 5) << " " << minFlips(4, 2, 7) << " "
         << minFlips(1, 2, 3) << endl;      // 3 1 0

    return 0;
}
