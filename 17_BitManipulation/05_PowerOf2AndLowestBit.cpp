/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║        05.  ★ x & (x - 1)   AND   x & -x   —  THE TWO SUPER TRICKS        ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Summary
 *  ────────────────────────────────────────────────────────────────────────────
 *   EXPRESSION      WHAT IT DOES                       EXAMPLE (x = 104)
 *   ──────────────  ─────────────────────────────────  ─────────────────
 *   x & (x - 1)     REMOVES the lowest set bit         01101000 → 01100000
 *   x & -x          KEEPS ONLY the lowest set bit      01101000 → 00001000
 *
 *   Uses: power of 2 check, count set bits fast, iterate over set
 *         bits, Fenwick tree (BIT), Single Number III
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  WHAT DOES  x - 1  DO TO THE BITS?                                   ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        Subtracting 1 = BORROW from the lowest 1:
 *        - the lowest 1 becomes 0
 *        - all the 0s to its RIGHT become 1
 *        - everything to its LEFT stays the same
 *
 *          x      = 0 1 1 0 1 0 0 0      (104)
 *                           ▲ lowest 1 (bit 3)
 *          x - 1  = 0 1 1 0 0 1 1 1      (103)
 *                   └─same──┘ ▲ └─┘
 *                         1→0  0s → 1s
 *
 *        Same in decimal: 5000 - 1 = 4999 (the lowest non-zero digit
 *        goes down, the zeros after it become the biggest digit 9).
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  x & (x - 1)  —  REMOVE THE LOWEST SET BIT                           ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *          x        = 0 1 1 0 1 0 0 0
 *          x - 1    = 0 1 1 0 0 1 1 1
 *          ───────────────────────── &
 *                     0 1 1 0 0 0 0 0      (96)
 *
 *        line by line:
 *        - left part : same bits in both → AND keeps them
 *        - lowest 1  : 1 & 0 = 0          → removed
 *        - right part: 0 & 1 = 0          → stay 0
 *        → exactly ONE bit (the lowest 1) disappears ✔
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  USE 1:  IS x A POWER OF 2?   x > 0 && (x & (x - 1)) == 0            ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        power of 2 = exactly ONE set bit. Remove it → nothing left.
 *
 *          x = 16   = 0 0 0 1 0 0 0 0
 *          x - 1    = 0 0 0 0 1 1 1 1
 *          ───────────────────────── &
 *                     0 0 0 0 0 0 0 0   → 0 → power of 2 ✔
 *
 *          x = 12   = 0 0 0 0 1 1 0 0
 *          x - 1    = 0 0 0 0 1 0 1 1
 *          ───────────────────────── &
 *                     0 0 0 0 1 0 0 0   → not 0 → NOT a power of 2
 *
 *        ⚠ x > 0 is needed: 0 & (-1) = 0 but 0 is not a power of 2
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   4)  USE 2:  COUNT SET BITS  (Brian Kernighan)                           ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        keep removing the lowest 1 until x = 0, count the steps
 *
 *          step   x (binary)       count
 *          ────   ──────────────   ─────
 *          0      0 1 1 0 1 0 0 0    0
 *          1      0 1 1 0 0 0 0 0    1
 *          2      0 1 0 0 0 0 0 0    2
 *          3      0 0 0 0 0 0 0 0    3   → 104 has 3 set bits
 *
 *        loops = number of 1s (not 32) → faster for sparse numbers
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   5)  x & -x  —  KEEP ONLY THE LOWEST SET BIT                             ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        -x = ~x + 1   (file 03). Look at what that does:
 *
 *          x      = 0 1 1 0 1 0 0 0
 *          ~x     = 1 0 0 1 0 1 1 1      flip everything
 *          ~x + 1 = 1 0 0 1 1 0 0 0      +1 carries through the 1s
 *                   └─flipped─┘▲└─┘      on the right, stops at the
 *                       left  same       lowest 1 position
 *
 *          x      = 0 1 1 0 1 0 0 0
 *          -x     = 1 0 0 1 1 0 0 0
 *          ───────────────────────── &
 *                   0 0 0 0 1 0 0 0      (8)
 *
 *        line by line:
 *        - left part : x and its FLIPPED copy → AND = 0
 *        - lowest 1  : 1 in both              → stays 1
 *        - right part: 0 in both              → 0
 *        → only the lowest set bit survives ✔
 *
 *        x & -x = the VALUE 2ᵏ (not the index k).  x ^ (x & -x) also
 *        removes the lowest bit, same as x & (x - 1).
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   6)  MORE RELATED ONE-LINERS                                             ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   EXPRESSION        EFFECT                          104 → result
 *   ────────────────  ──────────────────────────────  ──────────────────
 *   x | (x + 1)       set the lowest 0 bit            01101000 → 01101001
 *   x | (x - 1)       fill the trailing 0s with 1s    01101000 → 01101111
 *   x & (x + 1)       clear the trailing 1s           (try with 0111 → 0)
 *   ~x & (x + 1)      keep only the lowest 0 bit      01101000 → 00000001
 */


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  x & (x-1) and x & -x ->  printed bit by bit
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <bitset>
using namespace std;

int main() {

    int x = 104;
    cout << "x          " << bitset<8>(x) << endl;              // 01101000
    cout << "x - 1      " << bitset<8>(x - 1) << endl;          // 01100111
    cout << "x & (x-1)  " << bitset<8>(x & (x - 1)) << endl;    // 01100000
    cout << "-x         " << bitset<8>(-x) << endl;             // 10011000
    cout << "x & -x     " << bitset<8>(x & -x) << " = "
         << (x & -x) << endl;                                   // 00001000 = 8

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Power of 2 check + Kernighan count
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
using namespace std;

bool isPow2(int x) { return x > 0 && (x & (x - 1)) == 0; }

int countBits(int x) {
    int c = 0;
    while (x) {
        x &= x - 1;                         // drop the lowest 1
        c++;
    }
    return c;
}

int main() {

    for (int x : {0, 1, 12, 16, 1024}) cout << isPow2(x) << " ";
    cout << endl;                           // 0 1 0 1 1
    cout << countBits(104) << " " << countBits(255) << endl;    // 3 8

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Visit only the SET bits ->  take x & -x, then remove it
│  ✔ Loops = number of set bits (great for sparse masks)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
using namespace std;

int main() {

    unsigned x = 104;                       // bits 3, 5, 6
    while (x) {
        unsigned low = x & -x;              // lowest set bit value
        cout << low << " (bit " << __builtin_ctz(low) << ")  ";
        x ^= low;                           // remove it
    }
    cout << endl;                           // 8 (bit 3)  32 (bit 5)  64 (bit 6)

    return 0;
}
