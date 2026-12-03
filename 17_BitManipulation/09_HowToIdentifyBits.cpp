/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║              09.  HOW TO IDENTIFY A BIT MANIPULATION PROBLEM              ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Signals  →  what to try
 *  ────────────────────────────────────────────────────────────────────────────
 *   SIGNAL IN THE QUESTION                       TRY
 *   ───────────────────────────────────────────  ──────────────────────
 *   "appears twice except one"                   XOR everything
 *   "missing number" in 0..n / 1..n              XOR index ^ value
 *   "two numbers appear once"                    XOR, split by x & -x
 *   "appears 3 times except one"                 count each bit mod 3
 *   "power of 2 / 4"                             n & (n - 1)
 *   "number of 1 bits", "hamming"                popcount, n & (n - 1)
 *   "without + - * /"                            ^ and & << 1, shifts
 *   "XOR of subarray / range"                    prefix XOR
 *   "maximize XOR"                               greedy from high bit
 *                                                (set or trie)
 *   "AND / OR of all pairs / subarrays"          think per bit position
 *   "all subsets", n <= 20                       mask 0 .. 2ⁿ - 1
 *   "visit all / assign", n <= 20                bitmask DP
 *   "letters in common" (26 letters)             26-bit mask per word
 *   "O(1) extra space" + counting / duplicates   XOR or bit counting
 *   constraint n <= 20 (or 2ⁿ fits)              bitmask enumeration
 *
 *
 *  The thinking checklist
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ 1. Can I look at each BIT POSITION separately? (AND / OR / XOR
 *       questions almost always split by bit: bits don't affect each
 *       other, no carries)
 *  ✔ 2. Do PAIRS cancel? → XOR
 *  ✔ 3. Is it about the LOWEST set bit? → x & -x, x & (x - 1)
 *  ✔ 4. Is n tiny (<= 20)? → a mask can be the state
 *  ✔ 5. Greedy from the HIGHEST bit: a 1 at bit k beats all lower
 *       bits together (2ᵏ > 2ᵏ⁻¹ + ... + 1)
 *
 *        why greedy from the top works:
 *
 *          1 0 0 0 0   = 16
 *          0 1 1 1 1   = 15     ← all lower bits ON still loses
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   TEMPLATES                                                               ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   NEED                         CODE
 *   ───────────────────────────  ──────────────────────────────────
 *   bit i of x                   (x >> i) & 1
 *   set / clear / toggle bit i   x | 1<<i,  x & ~(1<<i),  x ^ 1<<i
 *   remove lowest 1              x & (x - 1)
 *   lowest 1 only                x & -x
 *   power of 2                   x > 0 && !(x & (x - 1))
 *   count ones                   __builtin_popcount(x)
 *   index of lowest 1            __builtin_ctz(x)        (x != 0)
 *   index of highest 1           31 - __builtin_clz(x)   (x != 0)
 *   all subsets                  for mask in 0 .. (1<<n) - 1
 *   submasks                     sub = (sub - 1) & mask
 *   mask of k ones               (1 << k) - 1
 *   per-bit counting             for b in 0..31: count (a[i]>>b)&1
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   COMPLEXITY CHEAT SHEET                                                  ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        per-bit loops         O(32 × n)  = O(n)
 *        all subsets           O(2ⁿ × n)  → n <= 20
 *        all submasks of all   O(3ⁿ)      → n <= 15
 *        bitmask DP [mask][i]  O(2ⁿ × n²) → n <= 16..18
 */


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Per-bit counting template ->  how many numbers have bit b set
│  ✔ The core of questions 17, 25, 26
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {

    vector<int> a = {5, 3, 6};              // 101, 011, 110
    for (int b = 2; b >= 0; b--) {
        int cnt = 0;
        for (int x : a) cnt += (x >> b) & 1;
        cout << "bit " << b << ": " << cnt << endl;
    }
    // bit 2: 2
    // bit 1: 2
    // bit 0: 2

    return 0;
}
