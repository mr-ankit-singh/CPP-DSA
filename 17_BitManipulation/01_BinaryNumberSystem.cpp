/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                         01.  BINARY NUMBER SYSTEM                         ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Why binary?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Inside the computer every number is stored with tiny switches
 *    (transistors). A switch is either OFF (0) or ON (1).
 *  ✔ One switch = 1 BIT.  8 bits = 1 BYTE.
 *  ✔ So every number must be written using only 0 and 1 = BASE 2.
 *
 *        decimal (base 10): digits 0..9, place values 1, 10, 100 ...
 *        binary  (base 2) : digits 0..1, place values 1, 2, 4, 8 ...
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  PLACE VALUES  —  every position is a power of 2                     ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        position (bit index) :   7    6    5    4    3    2    1    0
 *        place value          : 128   64   32   16    8    4    2    1
 *                               2⁷   2⁶   2⁵   2⁴   2³   2²   2¹   2⁰
 *
 *  ✔ Bit 0 is on the RIGHT (the "least significant bit", LSB)
 *  ✔ The leftmost used bit is the "most significant bit" (MSB)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  BINARY → DECIMAL  —  add the place values of the 1s                 ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        binary  :   1    1    0    1
 *        place   :   8    4    2    1
 *                    │    │    │    │
 *        take    :   8 +  4 +  0 +  1   =  13
 *
 *        binary  :   1    0    1    1    0    0    1    0
 *        place   : 128   64   32   16    8    4    2    1
 *        take    : 128 +  0 + 32 + 16 +  0 +  0 +  2 +  0  = 178
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  DECIMAL → BINARY  —  keep dividing by 2, read remainders UP         ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        13 ÷ 2 = 6   remainder 1   ← bit 0   ▲
 *         6 ÷ 2 = 3   remainder 0   ← bit 1   │  read from
 *         3 ÷ 2 = 1   remainder 1   ← bit 2   │  bottom to top
 *         1 ÷ 2 = 0   remainder 1   ← bit 3   │
 *
 *        13 = 1101 ✔
 *
 *  ✔ WHY it works: n % 2 tells if n is odd (last bit = 1) or even
 *    (last bit = 0). Dividing by 2 throws away the last bit and moves
 *    every other bit one place to the right. Repeat → every bit.
 *
 *  ✔ In bit language:  n % 2  ==  n & 1        (last bit)
 *                      n / 2  ==  n >> 1       (drop last bit)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   4)  SIZES IN C++                                                        ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   TYPE         BITS   RANGE
 *   ───────────  ────   ──────────────────────────────────────────
 *   char           8    -128 .. 127
 *   int           32    -2,147,483,648 .. 2,147,483,647  (≈ ±2×10⁹)
 *   unsigned      32    0 .. 4,294,967,295
 *   long long     64    ≈ ±9.2 × 10¹⁸
 *
 *        int 13 in memory (32 bits):
 *        00000000 00000000 00000000 00001101
 *        └────── 28 leading zeros ──────┘└──┘
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   5)  POWERS OF 2  —  memorise these                                      ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        2⁰ = 1      2⁵ = 32      2¹⁰ = 1024 (≈ 10³)
 *        2¹ = 2      2⁶ = 64      2²⁰ ≈ 10⁶
 *        2² = 4      2⁷ = 128     2³⁰ ≈ 10⁹
 *        2³ = 8      2⁸ = 256     2³¹ - 1 = INT_MAX
 *        2⁴ = 16     2⁹ = 512     2⁶³ - 1 = LLONG_MAX
 *
 *        a power of 2 in binary = a single 1 followed by zeros:
 *        1 = 1,  2 = 10,  4 = 100,  8 = 1000,  16 = 10000
 *
 *        2ᵏ - 1 = k ones:
 *        1 = 1,  3 = 11,  7 = 111,  15 = 1111   ← used as MASKS
 */


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Decimal → binary by hand ->  n % 2 gives the bit, n / 2 moves on
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
using namespace std;

string toBinary(int n) {
    if (n == 0) return "0";
    string s;
    while (n > 0) {
        s = char('0' + n % 2) + s;          // remainder = next bit (left)
        n /= 2;                             // drop that bit
    }
    return s;
}

int main() {

    cout << toBinary(13) << endl;           // 1101
    cout << toBinary(178) << endl;          // 10110010
    cout << toBinary(1024) << endl;         // 10000000000

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Same with bit operators ->  n & 1 = last bit,  n >> 1 = drop it
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
using namespace std;

string toBinary(unsigned n) {
    if (n == 0) return "0";
    string s;
    while (n) {
        s = char('0' + (n & 1)) + s;        // same as n % 2
        n >>= 1;                            // same as n / 2
    }
    return s;
}

int main() {

    cout << toBinary(13) << " " << toBinary(7) << " "
         << toBinary(16) << endl;           // 1101 111 10000

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Binary → decimal ->  ans = ans × 2 + bit  (left to right)
│  ✔ Same as reading decimal "345" = ((3×10)+4)×10+5
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
using namespace std;

int toDecimal(const string& s) {
    int ans = 0;
    for (char c : s) ans = ans * 2 + (c - '0');     // or (ans << 1) | bit
    return ans;
}

int main() {

    cout << toDecimal("1101") << endl;      // 13
    cout << toDecimal("10110010") << endl;  // 178

    // trace of "1101":
    // ans = 0×2 + 1 = 1
    // ans = 1×2 + 1 = 3
    // ans = 3×2 + 0 = 6
    // ans = 6×2 + 1 = 13

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Built-in helpers ->  bitset to print, 0b literals, stoi base 2
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <bitset>
#include <string>
using namespace std;

int main() {

    int a = 0b1101;                         // binary literal = 13
    cout << a << endl;                      // 13
    cout << bitset<8>(13) << endl;          // 00001101
    cout << bitset<32>(13) << endl;         // 00000000000000000000000000001101
    cout << stoi("10110010", nullptr, 2) << endl;   // 178
    cout << bitset<8>("1101").to_ulong() << endl;   // 13

    for (int k = 0; k <= 4; k++)
        cout << (1 << k) << "=" << bitset<5>(1 << k) << " ";
    cout << endl;
    // 1=00001 2=00010 4=00100 8=01000 16=10000

    return 0;
}
