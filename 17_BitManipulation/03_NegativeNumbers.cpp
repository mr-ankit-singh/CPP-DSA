/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                03.  NEGATIVE NUMBERS  —  TWO'S COMPLEMENT                 ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  The question
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Bits are only 0 and 1. There is no "-" sign. So how is -5 stored?
 *  ✔ Answer: the LEFTMOST bit is the SIGN bit (0 = positive,
 *    1 = negative), and negatives use TWO'S COMPLEMENT.
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  THE RULE:   -x  =  ~x + 1      (flip all bits, add 1)               ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        5        = 0 0 0 0 0 1 0 1
 *        ~5       = 1 1 1 1 1 0 1 0      flip
 *        ~5 + 1   = 1 1 1 1 1 0 1 1      = -5  ✔
 *
 *        check: -5 + 5 should be 0
 *
 *            1 1 1 1 1 0 1 1     (-5)
 *          + 0 0 0 0 0 1 0 1     ( 5)
 *          ─────────────────
 *          1 0 0 0 0 0 0 0 0     the 9th bit falls off (only 8 bits)
 *            └── 8 zeros ──┘ = 0 ✔
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  WHY does it work?   x + ~x = all ones = -1                          ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        x   = 0 1 1 0 1 0 0 1
 *        ~x  = 1 0 0 1 0 1 1 0       every position: 0+1 or 1+0
 *        ─────────────────── +
 *              1 1 1 1 1 1 1 1       = -1 (all ones)
 *
 *        x + ~x = -1   →   ~x = -1 - x   →   ~x + 1 = -x  ✔
 *
 *  ✔ That's also why  ~x = -x - 1   (~12 = -13, ~0 = -1)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  THE 8-BIT CIRCLE  (same idea for 32 bits)                           ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        bits        value
 *        ────────    ─────
 *        01111111     127   ← biggest positive
 *        00000010       2
 *        00000001       1
 *        00000000       0
 *        11111111      -1   ← all ones is -1
 *        11111110      -2
 *        10000001    -127
 *        10000000    -128   ← smallest (has no positive partner)
 *
 *  ✔ Sign bit's place value is NEGATIVE: -2⁷ = -128
 *        11111011 = -128 + 64 + 32 + 16 + 8 + 0 + 2 + 1 = -5 ✔
 *  ✔ int (32 bits): range -2³¹ .. 2³¹ - 1
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   4)  SHIFTING NEGATIVES                                                  ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ x << k on a negative int: undefined before C++20, avoid it
 *  ✔ x >> k on a negative int: ARITHMETIC shift — copies the sign
 *    bit in from the left, so it stays negative
 *        -8 = 11111000   -8 >> 1 = 11111100 = -4
 *  ✔ For unsigned types >> always fills 0s (LOGICAL shift)
 *  ✔ Rule of thumb: when you play with bits of possibly negative
 *    numbers, cast to unsigned first.
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   5)  ⚠ OVERFLOW TRAPS                                                    ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        1 << 31          int overflow (sign bit) → use 1u << 31
 *        1 << 40          WRONG: 1 is an int (32 bits)
 *        1LL << 40        correct for long long
 *        -INT_MIN         overflows (no +2147483648 in int)
 *        abs(INT_MIN)     overflows too → use long long
 */


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  -x = ~x + 1 ->  see it with bitset
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <bitset>
using namespace std;

int main() {

    int x = 5;
    cout << bitset<8>(x) << "  " << x << endl;          // 00000101  5
    cout << bitset<8>(~x) << "  " << ~x << endl;        // 11111010  -6
    cout << bitset<8>(~x + 1) << "  " << ~x + 1 << endl;// 11111011  -5
    cout << bitset<8>(-x) << "  " << -x << endl;        // 11111011  -5
    cout << bitset<8>(-1) << "  " << -1 << endl;        // 11111111  -1

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Right shift: signed copies the sign, unsigned fills 0
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <bitset>
#include <cstdint>
using namespace std;

int main() {

    int8_t s = -8;
    uint8_t u = 248;                        // same bits: 11111000
    cout << bitset<8>(s) << " " << bitset<8>(u) << endl; // 11111000 11111000
    cout << bitset<8>(s >> 1) << " " << (s >> 1) << endl;// 11111100 -4
    cout << bitset<8>(u >> 1) << " " << (u >> 1) << endl;// 01111100 124

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Overflow traps ->  use 1LL / 1u when the shift is big
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <climits>
using namespace std;

int main() {

    long long big = 1LL << 40;
    unsigned top = 1u << 31;
    cout << big << endl;                    // 1099511627776
    cout << top << endl;                    // 2147483648
    long long m = INT_MIN;
    cout << -m << endl;                     // 2147483648 (safe in ll)

    return 0;
}
