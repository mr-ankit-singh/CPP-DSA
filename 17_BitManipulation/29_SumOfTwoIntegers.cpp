/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║               29.  ★ SUM OF TWO INTEGERS  (without + and -)               ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : XOR = sum without carry, AND << 1 = carry  Source : LC 371
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Return a + b without using the operators + and -
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        a = 5, b = 7    → 12
 *        a = -1, b = 1   → 0
 *
 *  How to identify  (WHY BITS?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "without + - * /", "how does a CPU add?"
 *  ✔ Reason  : adding ONE column of bits (a half adder):
 *
 *        a  b   sum bit   carry out
 *        ─  ─   ───────   ─────────
 *        0  0      0          0
 *        0  1      1          0
 *        1  0      1          0
 *        1  1      0          1         (1 + 1 = 10 in binary)
 *               ───────   ─────────
 *               = a ^ b   = a & b
 *
 *    For whole numbers at once:
 *        sum without carries = a ^ b
 *        carries             = (a & b) << 1   (carry goes one column
 *                                              to the LEFT)
 *    Now we must add those two → repeat until there is no carry.
 *
 *  Trace  (5 + 7)
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        step   a        b (carry)   a ^ b     (a & b) << 1
 *        ────   ──────   ─────────   ───────   ────────────
 *        1      0101     0111        0010      1010
 *        2      0010     1010        1000      0100
 *        3      1000     0100        1100      0000   → stop
 *
 *        answer = 1100 = 12 ✔
 *
 *  ✔ Each round the carry moves at least one column left → at most
 *    32 rounds
 *  ✔ Negatives work because of two's complement (file 03). Shift the
 *    carry as UNSIGNED, so (a & b) << 1 never shifts into the sign
 *    bit of a signed int (undefined behaviour before C++20).
 *  ✔ Subtraction: a - b = a + (~b + 1) = a + (-b)
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME      SPACE
 *   ───────────────────────────────  ────────  ──────
 *   1. bit by bit with a carry       O(32)     O(1)
 *      (full adder, column by column)
 *   2. XOR + carry loop  (best)      O(32)     O(1)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Full adder column by column ->  like adding on paper
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
using namespace std;

int getSum(int a, int b) {
    unsigned res = 0, carry = 0;
    for (int i = 0; i < 32; i++) {
        unsigned x = (a >> i) & 1, y = (b >> i) & 1;
        unsigned s = x ^ y ^ carry;                     // sum bit
        carry = (x & y) | (x & carry) | (y & carry);    // 2 or 3 ones
        res |= s << i;
    }
    return (int)res;
}

int main() {

    cout << getSum(5, 7) << " " << getSum(-1, 1) << " "
         << getSum(-8, 3) << endl;          // 12 0 -5

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  XOR + carry loop (BEST) ->  repeat until carry is 0
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
using namespace std;

int getSum(int a, int b) {
    while (b != 0) {
        unsigned carry = (unsigned)(a & b) << 1;    // carry bits
        a = a ^ b;                                  // sum without carry
        b = (int)carry;
    }
    return a;
}

int subtract(int a, int b) { return getSum(a, getSum(~b, 1)); }

int main() {

    cout << getSum(5, 7) << " " << getSum(-1, 1) << " "
         << getSum(-8, 3) << endl;          // 12 0 -5
    cout << subtract(10, 4) << " " << subtract(3, 9) << endl;   // 6 -6

    return 0;
}
