/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                             14.  REVERSE BITS                             ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : pop last bit of n, push into ans  Source : LeetCode 190
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Reverse the bits of a 32-bit unsigned integer
 *    (bit 0 ↔ bit 31, bit 1 ↔ bit 30, ...)
 *
 *  Example  (shown with 8 bits to keep it small)
 *  ────────────────────────────────────────────────────────────────────────────
 *        n   = 0 0 0 0 1 1 0 1      (13)
 *        ans = 1 0 1 1 0 0 0 0      (176)   read n backwards
 *
 *  How to identify  (WHY BITS?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "reverse the bits", "mirror the binary"
 *  ✔ Reason  : same as reversing a decimal number
 *        decimal: ans = ans × 10 + n % 10,   n /= 10
 *        binary : ans = (ans << 1) | (n & 1), n >>= 1
 *    The last bit of n becomes the next bit of ans. Do it EXACTLY 32
 *    times (leading zeros of n become trailing zeros of ans).
 *
 *  Trace  (8 bits, n = 00001101)
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        step  n         n & 1   ans << 1 | bit
 *        ────  ────────  ─────   ──────────────
 *        1     00001101    1     00000001
 *        2     00000110    0     00000010
 *        3     00000011    1     00000101
 *        4     00000001    1     00001011
 *        5     00000000    0     00010110
 *        6     00000000    0     00101100
 *        7     00000000    0     01011000
 *        8     00000000    0     10110000   = 176 ✔
 *
 *  Divide and conquer idea  (swap halves, then quarters, ...)
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        a b c d e f g h            8 bits
 *        e f g h a b c d            swap the two 4-bit halves
 *        g h e f c d a b            swap 2-bit pairs inside each half
 *        h g f e d c b a            swap neighbours → reversed ✔
 *
 *        each swap = ((x & maskHigh) >> k) | ((x & maskLow) << k)
 *        → 5 steps for 32 bits (16, 8, 4, 2, 1)
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME      SPACE
 *   ───────────────────────────────  ────────  ──────
 *   1. bit by bit, 32 times          O(32)     O(1)
 *   2. swap halves with masks        O(5)      O(1)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Bit by bit ->  ans = (ans << 1) | (n & 1), exactly 32 times
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <bitset>
#include <cstdint>
using namespace std;

uint32_t reverseBits(uint32_t n) {
    uint32_t ans = 0;
    for (int i = 0; i < 32; i++) {
        ans = (ans << 1) | (n & 1);         // push n's last bit into ans
        n >>= 1;                            // pop it from n
    }
    return ans;
}

int main() {

    uint32_t n = 43261596;
    cout << bitset<32>(n) << endl;
    cout << bitset<32>(reverseBits(n)) << endl;
    // 00000010100101000001111010011100
    // 00111001011110000010100101000000      (same bits, mirrored)
    cout << reverseBits(n) << endl;                 // 964176192
    cout << reverseBits(1) << endl;                 // 2147483648

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Divide and conquer ->  swap 16, 8, 4, 2, 1-bit blocks with masks
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <cstdint>
using namespace std;

uint32_t reverseBits(uint32_t n) {
    n = (n >> 16) | (n << 16);                                  // halves
    n = ((n & 0xff00ff00) >> 8) | ((n & 0x00ff00ff) << 8);      // bytes
    n = ((n & 0xf0f0f0f0) >> 4) | ((n & 0x0f0f0f0f) << 4);      // nibbles
    n = ((n & 0xcccccccc) >> 2) | ((n & 0x33333333) << 2);      // pairs
    n = ((n & 0xaaaaaaaa) >> 1) | ((n & 0x55555555) << 1);      // bits
    return n;
}

int main() {

    cout << reverseBits(43261596) << endl;  // 964176192
    cout << reverseBits(1) << endl;         // 2147483648

    return 0;
}
