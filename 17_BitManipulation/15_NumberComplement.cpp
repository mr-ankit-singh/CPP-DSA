/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                          15.  NUMBER COMPLEMENT                           ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : XOR with an all-ones mask  Source : LC 476 / LC 1009
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Flip every bit of num's binary form (WITHOUT leading zeros)
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        num = 5  = 101    → 010 = 2
 *        num = 10 = 1010   → 0101 = 5
 *        num = 1  = 1      → 0
 *
 *  How to identify  (WHY A MASK?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "flip / invert / complement the bits"
 *  ✔ Trap    : ~num flips ALL 32 bits, including the leading zeros
 *
 *        num  = 00000000 ... 00000101
 *        ~num = 11111111 ... 11111010    = -6  ✘ (not 2)
 *
 *  ✔ Fix: XOR with a mask that has 1s ONLY under the used bits
 *
 *        line 1: bits used by 5 = 3        (bit_width)
 *        line 2: mask = (1 << 3) - 1 = 111
 *        line 3: num ^ mask
 *
 *            1 0 1     (5)
 *            1 1 1     (mask)
 *            ───── ^
 *            0 1 0     (2) ✔        XOR with 1 flips each bit
 *
 *  ✔ Build the mask without bit_width: start mask = 0 and shift in
 *    ones while mask < num
 *
 *        mask: 0 → 1 → 11 → 111   (stop: 111 >= 101)
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME       SPACE
 *   ───────────────────────────────  ─────────  ──────
 *   1. flip bit by bit, rebuild      O(log n)   O(1)
 *   2. grow the mask, then XOR       O(log n)   O(1)
 *   3. mask from the highest bit     O(1)       O(1)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Bit by bit ->  take each bit, flip it, put it back at position i
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
using namespace std;

int findComplement(int num) {
    int ans = 0, i = 0;
    while (num) {
        int flipped = (num & 1) ^ 1;
        ans |= flipped << i;
        num >>= 1;
        i++;
    }
    return ans;
}

int main() {

    cout << findComplement(5) << " " << findComplement(10) << " "
         << findComplement(1) << endl;      // 2 5 0

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Grow a mask of ones ->  num ^ mask
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
using namespace std;

int findComplement(int num) {
    unsigned mask = 0;
    while (mask < (unsigned)num) mask = (mask << 1) | 1;
    return num ^ mask;
}

int main() {

    cout << findComplement(5) << " " << findComplement(10) << " "
         << findComplement(1) << endl;      // 2 5 0

    return 0;
}


/*
┌── Approach 3 ─────────────────────────────────────────────────────────────┐
│  Mask from the highest bit (BEST) ->  31 - clz gives the top index
│  ✔ LC 1009 version: n = 0 must give 1 (binary "0" → "1")
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
using namespace std;

int findComplement(int num) {
    if (num == 0) return 1;                 // LC 1009 edge case
    int bits = 32 - __builtin_clz(num);     // used bits
    unsigned mask = (bits == 32) ? ~0u : (1u << bits) - 1;
    return num ^ mask;
}

int main() {

    cout << findComplement(5) << " " << findComplement(10) << " "
         << findComplement(0) << " " << findComplement(2147483647)
         << endl;                           // 2 5 1 0

    return 0;
}
