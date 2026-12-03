/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                       02.  THE 6 BITWISE OPERATORS                        ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  The idea
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ A bitwise operator works on EVERY bit position SEPARATELY
 *    (bit 0 with bit 0, bit 1 with bit 1, ...). No carries, no borrows
 *    → that's why they are so fast.
 *
 *   OPERATOR  NAME          RULE (per bit)                  USE
 *   ────────  ────────────  ──────────────────────────────  ─────────────
 *   a & b     AND           1 only if BOTH are 1            check / clear
 *   a | b     OR            1 if ANY is 1                   set
 *   a ^ b     XOR           1 if they are DIFFERENT         toggle / find
 *   ~a        NOT           flip every bit                  make masks
 *   a << k    left shift    move bits k places left         × 2ᵏ
 *   a >> k    right shift   move bits k places right        ÷ 2ᵏ
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  AND  &   — "both must be 1"                                         ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        a  b  a&b              12 = 1 1 0 0
 *        0  0   0               10 = 1 0 1 0
 *        0  1   0                    ─────── &
 *        1  0   0                     1 0 0 0  = 8
 *        1  1   1
 *
 *  ✔ x & 0 = 0 (kills the bit),  x & 1 = x (keeps the bit)
 *    → AND with a MASK = "keep only these bits"
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  OR  |   — "at least one is 1"                                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        a  b  a|b              12 = 1 1 0 0
 *        0  0   0               10 = 1 0 1 0
 *        0  1   1                    ─────── |
 *        1  0   1                     1 1 1 0  = 14
 *        1  1   1
 *
 *  ✔ x | 1 = 1 (forces the bit ON),  x | 0 = x (no change)
 *    → OR with a mask = "turn these bits on"
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  XOR  ^   — "different → 1, same → 0"                                ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        a  b  a^b              12 = 1 1 0 0
 *        0  0   0               10 = 1 0 1 0
 *        0  1   1                    ─────── ^
 *        1  0   1                     0 1 1 0  = 6
 *        1  1   0
 *
 *  ✔ x ^ 1 = flipped x,  x ^ 0 = x
 *    → XOR with a mask = "flip these bits"
 *  ✔ XOR = addition WITHOUT carry (1 + 1 = 10, XOR keeps the 0)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   4)  NOT  ~   — "flip every bit"                                         ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        x  = 00001100  (12)
 *        ~x = 11110011
 *
 *  ✔ For a signed int, ~x = -x - 1   (why → file 03)
 *        ~12 = -13,   ~0 = -1,   ~(-1) = 0
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   5)  LEFT SHIFT  <<   — "move left, fill 0s on the right"                ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        5      = 0 0 0 0 0 1 0 1
 *        5 << 1 = 0 0 0 0 1 0 1 0  = 10     every bit's place value
 *        5 << 3 = 0 0 1 0 1 0 0 0  = 40     doubles at each step
 *
 *  ✔ x << k  ==  x × 2ᵏ        (if it doesn't overflow)
 *  ✔ 1 << k  ==  2ᵏ  = a number with ONLY bit k set  ← the key mask
 *
 *        1 << 0 = 00000001
 *        1 << 3 = 00001000
 *        1 << 7 = 10000000
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   6)  RIGHT SHIFT  >>   — "move right, drop bits on the right"            ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        40      = 0 0 1 0 1 0 0 0
 *        40 >> 1 = 0 0 0 1 0 1 0 0  = 20
 *        40 >> 3 = 0 0 0 0 0 1 0 1  = 5
 *        45 >> 1 = 22                       (the dropped bit is lost)
 *
 *  ✔ x >> k  ==  x / 2ᵏ  (rounded DOWN, for x >= 0)
 *  ✔ (x >> k) & 1  ==  the value of bit k   ← used everywhere
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   7)  ⚠ PRECEDENCE TRAP  —  ALWAYS USE BRACKETS                           ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        & | ^ have LOWER priority than == and !=
 *
 *        if (x & 1 == 0)      means   x & (1 == 0)  =  x & 0  = 0  ✘
 *        if ((x & 1) == 0)    correct ✔
 *
 *        1 << n - 1           means   1 << (n - 1)    (- before <<)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   8)  COMPOUND FORMS                                                      ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        x &= m;   x |= m;   x ^= m;   x <<= k;   x >>= k;
 */


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  All 6 operators on 12 and 10 ->  print with bitset<8>
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <bitset>
using namespace std;

int main() {

    int a = 12, b = 10;
    cout << "a     " << bitset<8>(a) << " " << a << endl;     // 00001100 12
    cout << "b     " << bitset<8>(b) << " " << b << endl;     // 00001010 10
    cout << "a & b " << bitset<8>(a & b) << " " << (a & b) << endl;
    cout << "a | b " << bitset<8>(a | b) << " " << (a | b) << endl;
    cout << "a ^ b " << bitset<8>(a ^ b) << " " << (a ^ b) << endl;
    cout << "~a    " << bitset<8>(~a) << " " << (~a) << endl;
    cout << "a << 2 " << bitset<8>(a << 2) << " " << (a << 2) << endl;
    cout << "a >> 2 " << bitset<8>(a >> 2) << " " << (a >> 2) << endl;
    // a & b 00001000 8
    // a | b 00001110 14
    // a ^ b 00000110 6
    // ~a    11110011 -13
    // a << 2 00110000 48
    // a >> 2 00000011 3

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Shift = multiply / divide by powers of 2
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
using namespace std;

int main() {

    int x = 7;
    cout << (x << 1) << " " << (x << 4) << endl;    // 14 112   (7×2, 7×16)
    cout << (100 >> 1) << " " << (100 >> 3) << endl; // 50 12   (100/2, 100/8)
    cout << (1 << 10) << endl;                      // 1024

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Precedence trap ->  x & 1 == 0 is WRONG, (x & 1) == 0 is right
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
using namespace std;

int main() {

    int x = 4;                              // even
    bool wrong = x & (1 == 0);              // what "x & 1 == 0" means
    bool right = (x & 1) == 0;
    cout << wrong << " " << right << endl;  // 0 1

    return 0;
}
