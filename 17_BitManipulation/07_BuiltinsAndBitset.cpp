/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                07.  BUILT-IN BIT FUNCTIONS  +  std::bitset                ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Why use them?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ The CPU has special instructions (POPCNT, TZCNT, LZCNT). These
 *    functions compile to ONE instruction → faster than any loop.
 *  ✔ In interviews: write the loop once to show you know it, then say
 *    "in real code I'd use __builtin_popcount / std::popcount".
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  GCC / CLANG BUILT-INS   (x = 104 = 01101000)                        ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   FUNCTION                    RETURNS                           104
 *   ──────────────────────────  ────────────────────────────────  ───
 *   __builtin_popcount(x)       number of 1 bits                    3
 *   __builtin_ctz(x)            trailing zeros (index of lowest 1)  3
 *   __builtin_clz(x)            leading zeros in 32 bits           25
 *   __builtin_parity(x)         1 if popcount is odd                1
 *   __builtin_ffs(x)            lowest 1 index + 1 (0 if x == 0)    4
 *
 *   for long long add "ll":  __builtin_popcountll, __builtin_ctzll ...
 *
 *        x = 0 0 0 ... 0 1 1 0 1 0 0 0
 *            └─ clz = 25 ─┘       └┬┘
 *                                 ctz = 3
 *
 *   highest set bit index = 31 - __builtin_clz(x)   (104 → 6)
 *   ⚠ ctz(0) and clz(0) are UNDEFINED → check x != 0 first
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  C++20  <bit>   (portable, works on unsigned types)                  ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   FUNCTION                 SAME AS                      104u
 *   ───────────────────────  ───────────────────────────  ────
 *   std::popcount(x)         __builtin_popcount             3
 *   std::countr_zero(x)      ctz  (but countr_zero(0)=32)   3
 *   std::countl_zero(x)      clz                           25
 *   std::bit_width(x)        bits needed = highest + 1      7
 *   std::has_single_bit(x)   power of 2?                false
 *   std::bit_floor(x)        largest power of 2 <= x       64
 *   std::bit_ceil(x)         smallest power of 2 >= x     128
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  std::bitset<N>  —  a fixed array of N bits                          ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        bitset<8> b(104);        b = 01101000
 *
 *        b[3]          read bit 3   (index from the RIGHT)
 *        b.set(0)      bit 0 → 1        b.reset(3)    bit 3 → 0
 *        b.flip(1)     toggle bit 1     b.flip()      toggle all
 *        b.count()     number of 1s     b.test(i)     same as b[i]
 *        b.any() / b.none() / b.all()
 *        b.to_ulong()  back to a number  b.to_string()  "01101000"
 *        & | ^ ~ << >> work on whole bitsets
 *
 *  ✔ Great for printing bits and for big sets (bitset<100000>):
 *    operations work 64 bits at a time → ~64x faster than bool arrays
 */


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  GCC built-ins on 104
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
using namespace std;

int main() {

    unsigned x = 104;
    cout << __builtin_popcount(x) << " "            // 3
         << __builtin_ctz(x) << " "                 // 3
         << __builtin_clz(x) << " "                 // 25
         << __builtin_parity(x) << " "              // 1
         << 31 - __builtin_clz(x) << endl;          // 6
    long long big = 1LL << 40;
    cout << __builtin_ctzll(big) << " " << __builtin_popcountll(big - 1)
         << endl;                                   // 40 40

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  C++20 <bit> ->  portable versions
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <bit>
using namespace std;

int main() {

    unsigned x = 104;
    cout << popcount(x) << " " << countr_zero(x) << " "
         << countl_zero(x) << " " << bit_width(x) << endl;   // 3 3 25 7
    cout << has_single_bit(x) << " " << has_single_bit(64u) << endl; // 0 1
    cout << bit_floor(x) << " " << bit_ceil(x) << endl;     // 64 128
    cout << countr_zero(0u) << endl;                        // 32

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  std::bitset ->  set / reset / flip / count / convert
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <bitset>
using namespace std;

int main() {

    bitset<8> b(104);
    cout << b << " count=" << b.count() << " b[3]=" << b[3] << endl;
    // 01101000 count=3 b[3]=1
    b.set(0);
    b.reset(3);
    b.flip(7);
    cout << b << " = " << b.to_ulong() << endl;     // 11100001 = 225
    bitset<8> m("00001111");
    cout << (b & m) << " " << (b | m) << " " << (b ^ m) << endl;
    // 00000001 11101111 11101110
    cout << b.any() << b.none() << b.all() << endl; // 100

    return 0;
}
