/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║            12.  NUMBER OF 1 BITS  (popcount / Hamming weight)             ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : check every bit  /  Kernighan  Source : LeetCode 191
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Count the number of set bits (1s) in an unsigned 32-bit integer
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        n = 11  = 1011       → 3
 *        n = 128 = 10000000   → 1
 *
 *  How to identify  (WHY BITS?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "number of 1 bits", "Hamming weight", "popcount"
 *  ✔ Way 1   : look at the last bit (n & 1), then shift (n >> 1),
 *    32 times
 *  ✔ Way 2   : n & (n - 1) deletes ONE set bit per step → loop runs
 *    only as many times as there are 1s
 *
 *  Way 1 trace  (n = 11)
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        step  n (binary)   n & 1   count
 *        ────  ──────────   ─────   ─────
 *        1     1 0 1 1        1       1
 *        2     0 1 0 1        1       2      n >>= 1 each step
 *        3     0 0 1 0        0       2
 *        4     0 0 0 1        1       3
 *        5     0 0 0 0        stop
 *
 *  Way 2 trace  (n = 11)
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        n       n - 1    n & (n-1)   count
 *        ────    ────     ─────────   ─────
 *        1011    1010     1010          1     lowest 1 (bit 0) gone
 *        1010    1001     1000          2     bit 1 gone
 *        1000    0111     0000          3     bit 3 gone → stop
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME              SPACE
 *   ───────────────────────────────  ────────────────  ──────
 *   1. check 32 bits (n & 1, >>)     O(32)             O(1)
 *   2. Kernighan n &= n - 1          O(number of 1s)   O(1)
 *   3. __builtin_popcount            O(1) (1 instr.)   O(1)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Check the last bit, shift right ->  stops when n becomes 0
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <cstdint>
using namespace std;

int hammingWeight(uint32_t n) {
    int count = 0;
    while (n) {
        count += n & 1;                     // last bit
        n >>= 1;                            // drop it
    }
    return count;
}

int main() {

    cout << hammingWeight(11) << " " << hammingWeight(128) << " "
         << hammingWeight(4294967293u) << endl;     // 3 1 31

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Kernighan (BEST by hand) ->  each loop removes one set bit
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <cstdint>
using namespace std;

int hammingWeight(uint32_t n) {
    int count = 0;
    while (n) {
        n &= n - 1;
        count++;
    }
    return count;
}

int main() {

    cout << hammingWeight(11) << " " << hammingWeight(128) << " "
         << hammingWeight(4294967293u) << endl;     // 3 1 31

    return 0;
}


/*
┌── Approach 3 ─────────────────────────────────────────────────────────────┐
│  Built-in ->  one CPU instruction (POPCNT)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <bitset>
using namespace std;

int main() {

    unsigned n = 11;
    cout << __builtin_popcount(n) << " " << bitset<32>(n).count() << endl;
    // 3 3

    return 0;
}
