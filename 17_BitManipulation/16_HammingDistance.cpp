/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║              16.  HAMMING DISTANCE  (and minimum bit flips)               ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : popcount(x ^ y)  Source : LC 461, LC 2220
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Hamming distance = number of positions where the bits of x and y
 *    are DIFFERENT. (LC 2220 "minimum bit flips to turn start into
 *    goal" is the exact same question.)
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        x = 1 = 0 0 0 1
 *        y = 4 = 0 1 0 0
 *                  ↑   ↑     2 positions differ → 2
 *
 *  How to identify  (WHY XOR?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "how many bits differ", "flips to convert a into b"
 *  ✔ Reason  : XOR gives 1 EXACTLY where the bits differ
 *        → answer = number of 1s in x ^ y
 *
 *        x       = 0 0 0 1
 *        y       = 0 1 0 0
 *        ─────────────── ^
 *        x ^ y   = 0 1 0 1     → popcount = 2 ✔
 *
 *        start = 10 = 1 0 1 0
 *        goal  =  7 = 0 1 1 1
 *        ─────────────────── ^
 *                     1 1 0 1  → 3 flips
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME      SPACE
 *   ───────────────────────────────  ────────  ──────
 *   1. compare bit i of both, 32x    O(32)     O(1)
 *   2. popcount(x ^ y)  (best)       O(1)      O(1)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Compare bit by bit ->  (x >> i & 1) != (y >> i & 1)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
using namespace std;

int hammingDistance(int x, int y) {
    int d = 0;
    for (int i = 0; i < 32; i++)
        if (((x >> i) & 1) != ((y >> i) & 1)) d++;
    return d;
}

int main() {

    cout << hammingDistance(1, 4) << " " << hammingDistance(10, 7) << " "
         << hammingDistance(3, 1) << endl;  // 2 3 1

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  XOR + count (BEST) ->  1s in x ^ y are exactly the differences
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
using namespace std;

int hammingDistance(int x, int y) {
    int z = x ^ y, d = 0;
    while (z) {
        z &= z - 1;                         // Kernighan
        d++;
    }
    return d;                               // or __builtin_popcount(x ^ y)
}

int main() {

    cout << hammingDistance(1, 4) << " " << hammingDistance(10, 7) << " "
         << hammingDistance(3, 1) << endl;  // 2 3 1

    return 0;
}
