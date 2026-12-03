/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                            11.  POWER OF FOUR                             ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : power of 2 + bit at an EVEN position  Source : LC 342
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Return true if n = 4ˣ for some x >= 0
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        16 → true    1 → true    8 → false    5 → false
 *
 *  How to identify  (WHY BITS?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Every power of 4 is a power of 2 → exactly one set bit
 *  ✔ But WHERE is that bit? 4ˣ = 2²ˣ → bit index is EVEN
 *
 *        n     binary       bit index   power of 4?
 *        ──    ──────────   ─────────   ───────────
 *         1    0000001          0          yes
 *         2    0000010          1          no
 *         4    0000100          2          yes
 *         8    0001000          3          no
 *        16    0010000          4          yes
 *        32    0100000          5          no
 *        64    1000000          6          yes
 *
 *  ✔ Mask with 1s at every EVEN position:
 *
 *        0x55555555 = 0101 0101 0101 ... 0101   (5 = 0101 in hex)
 *                      ▲ ▲  ▲ ▲   positions 30, 28, ..., 2, 0
 *
 *        n = 16 = ...0001 0000           n = 8 = ...0000 1000
 *        mask   = ...0101 0101           mask  = ...0101 0101
 *        ─────────────────── &           ─────────────────── &
 *                 ...0001 0000 ≠ 0 ✔             ...0000 0000 = 0 ✘
 *
 *  ✔ Math check instead: 4ˣ % 3 == 1 always (4 ≡ 1 mod 3),
 *    while 2 × 4ˣ % 3 == 2.
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME       SPACE
 *   ───────────────────────────────  ─────────  ──────
 *   1. divide by 4 while possible    O(log n)   O(1)
 *   2. pow2 && (n & 0x55555555)      O(1)       O(1)
 *   3. pow2 && n % 3 == 1            O(1)       O(1)
 *   4. pow2 && ctz(n) is even        O(1)       O(1)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Keep dividing by 4 ->  must reach 1
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
using namespace std;

bool isPowerOfFour(int n) {
    if (n <= 0) return false;
    while (n % 4 == 0) n /= 4;
    return n == 1;
}

int main() {

    for (int n : {16, 1, 8, 5, 64}) cout << isPowerOfFour(n) << " ";
    cout << endl;                           // 1 1 0 0 1

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Power of 2 + the bit sits on an even position (BEST)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
using namespace std;

bool isPowerOfFour(int n) {
    return n > 0 && (n & (n - 1)) == 0      // exactly one bit
                 && (n & 0x55555555) != 0;  // at an even index
}

int main() {

    for (int n : {16, 1, 8, 5, 64, 2}) cout << isPowerOfFour(n) << " ";
    cout << endl;                           // 1 1 0 0 1 0

    return 0;
}


/*
┌── Approach 3 + 4 ─────────────────────────────────────────────────────────┐
│  Same check with % 3 or with the bit index
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
using namespace std;

bool byMod(int n) { return n > 0 && (n & (n - 1)) == 0 && n % 3 == 1; }

bool byIndex(int n) {
    return n > 0 && (n & (n - 1)) == 0 && __builtin_ctz(n) % 2 == 0;
}

int main() {

    for (int n : {16, 1, 8, 5, 64, 2}) cout << byMod(n) << byIndex(n) << " ";
    cout << endl;                           // 11 11 00 00 11 00

    return 0;
}
