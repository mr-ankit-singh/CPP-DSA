/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║          04.  BASIC BIT TRICKS  —  CHECK / SET / CLEAR / TOGGLE           ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  The one idea behind all of them
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Build a MASK with only bit i ON:   mask = 1 << i
 *  ✔ Then pick the operator by what you want:
 *
 *   WANT                 CODE                  OPERATOR ROLE
 *   ───────────────────  ────────────────────  ─────────────────────
 *   check bit i          (x >> i) & 1          read
 *                        (x & (1 << i)) != 0
 *   set bit i  (→ 1)     x | (1 << i)          OR forces 1
 *   clear bit i (→ 0)    x & ~(1 << i)         AND with 0 kills
 *   toggle bit i         x ^ (1 << i)          XOR flips
 *   odd?                 x & 1                 last bit
 *   last k bits          x & ((1 << k) - 1)    mask of k ones
 *   clear last k bits    x & ~((1 << k) - 1)   or (x >> k) << k
 *
 *  All examples:  x = 45 = 0 0 1 0 1 1 0 1,   i = 3 or 4
 *                               7 6 5 4 3 2 1 0   ← bit index
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  CHECK BIT i   —  (x >> i) & 1                                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        line 1:  x >> 3    shift bit 3 down to position 0
 *
 *          x        = 0 0 1 0 1 1 0 1
 *          x >> 3   = 0 0 0 0 0 1 0 1
 *                                   ▲ old bit 3 is now bit 0
 *
 *        line 2:  & 1       keep ONLY bit 0
 *
 *          x >> 3   = 0 0 0 0 0 1 0 1
 *          1        = 0 0 0 0 0 0 0 1
 *          ───────────────────────── &
 *                     0 0 0 0 0 0 0 1   → 1 = bit 3 is ON ✔
 *
 *        other way:  x & (1 << 4)
 *
 *          x        = 0 0 1 0 1 1 0 1
 *          1 << 4   = 0 0 0 1 0 0 0 0
 *          ───────────────────────── &
 *                     0 0 0 0 0 0 0 0   → 0 = bit 4 is OFF
 *
 *        ⚠ x & (1 << i) gives 0 or 2ⁱ (not 0 / 1) → compare with != 0
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  SET BIT i   —  x | (1 << i)                                         ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *          x        = 0 0 1 0 1 1 0 1     (45)
 *          1 << 4   = 0 0 0 1 0 0 0 0
 *          ───────────────────────── |
 *                     0 0 1 1 1 1 0 1     (61)   bit 4 forced to 1
 *
 *        WHY: OR with 0 changes nothing, OR with 1 makes 1
 *        → only the masked position can change
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  CLEAR BIT i   —  x & ~(1 << i)                                      ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        line 1:  1 << 3    = 0 0 0 0 1 0 0 0
 *        line 2:  ~         = 1 1 1 1 0 1 1 1    (all ones, hole at 3)
 *        line 3:  x & that
 *
 *          x        = 0 0 1 0 1 1 0 1     (45)
 *          ~(1<<3)  = 1 1 1 1 0 1 1 1
 *          ───────────────────────── &
 *                     0 0 1 0 0 1 0 1     (37)   bit 3 forced to 0
 *
 *        WHY: AND with 1 keeps the bit, AND with 0 kills it
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   4)  TOGGLE BIT i   —  x ^ (1 << i)                                      ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *          x        = 0 0 1 0 1 1 0 1     (45)
 *          1 << 3   = 0 0 0 0 1 0 0 0
 *          ───────────────────────── ^
 *                     0 0 1 0 0 1 0 1     (37)   bit 3: 1 → 0
 *
 *          toggle again → back to 45 (XOR twice = no change)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   5)  ODD / EVEN   —  x & 1                                               ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        every place value except bit 0 is EVEN (2, 4, 8 ...)
 *        → the number is odd exactly when bit 0 is 1
 *
 *          45 = ...1 0 1   → 45 & 1 = 1 → odd
 *          44 = ...1 0 0   → 44 & 1 = 0 → even
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   6)  MASK OF k ONES   —  (1 << k) - 1                                    ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *          1 << 4        = 0 0 0 1 0 0 0 0   (16)
 *          (1 << 4) - 1  = 0 0 0 0 1 1 1 1   (15)   borrow turns the
 *                                                   zeros into ones
 *
 *          last 4 bits of 45:   45 & 15
 *            0 0 1 0 1 1 0 1
 *            0 0 0 0 1 1 1 1
 *            ─────────────── &
 *            0 0 0 0 1 1 0 1  = 13
 *
 *        all ones of the same length as x (x = 45 uses 6 bits):
 *            (1 << 6) - 1 = 0 0 1 1 1 1 1 1
 */


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  The 4 core operations as functions ->  print bits before / after
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <bitset>
using namespace std;

bool checkBit(int x, int i)  { return (x >> i) & 1; }
int  setBit(int x, int i)    { return x | (1 << i); }
int  clearBit(int x, int i)  { return x & ~(1 << i); }
int  toggleBit(int x, int i) { return x ^ (1 << i); }

int main() {

    int x = 45;
    cout << "x          " << bitset<8>(x) << endl;              // 00101101
    cout << "bit 3? " << checkBit(x, 3) << "  bit 4? "
         << checkBit(x, 4) << endl;                             // 1 0
    cout << "set 4      " << bitset<8>(setBit(x, 4)) << " "
         << setBit(x, 4) << endl;                               // 00111101 61
    cout << "clear 3    " << bitset<8>(clearBit(x, 3)) << " "
         << clearBit(x, 3) << endl;                             // 00100101 37
    cout << "toggle 0   " << bitset<8>(toggleBit(x, 0)) << " "
         << toggleBit(x, 0) << endl;                            // 00101100 44

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Odd / even, masks, last k bits, clear last k bits
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <bitset>
using namespace std;

int main() {

    for (int x : {44, 45}) cout << x << (x & 1 ? " odd " : " even ");
    cout << endl;                           // 44 even 45 odd

    int x = 45, k = 4;
    int mask = (1 << k) - 1;
    cout << bitset<8>(mask) << endl;                // 00001111
    cout << (x & mask) << endl;                     // 13  (last 4 bits)
    cout << (x & ~mask) << " " << ((x >> k) << k) << endl;   // 32 32

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Print all bits of a number one by one ->  loop i from 31 down to 0
│  ✔ The most used "read every bit" loop
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
using namespace std;

int main() {

    int x = 45;
    for (int i = 7; i >= 0; i--) cout << ((x >> i) & 1);
    cout << endl;                           // 00101101

    int ones = 0;
    for (int i = 0; i < 32; i++)
        if (x & (1 << i)) ones++;
    cout << "set bits = " << ones << endl;  // set bits = 4

    return 0;
}
