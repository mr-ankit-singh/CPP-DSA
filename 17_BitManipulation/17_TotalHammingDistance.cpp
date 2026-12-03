/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                       17.  ★ TOTAL HAMMING DISTANCE                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : count per bit position  ones × zeros  Source : LC 477
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Sum of Hamming distances between ALL PAIRS of numbers
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        nums = [4, 14, 2]
 *        H(4,14) = 2,  H(4,2) = 2,  H(14,2) = 2    → total 6
 *
 *  How to identify  (WHY PER-BIT COUNTING?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "sum over ALL PAIRS" of a bitwise thing (XOR / AND / OR)
 *  ✔ Brute   : n² pairs → too slow for n = 10⁴ ... 10⁵
 *  ✔ Flip it : bits at different positions don't affect each other.
 *    Look at ONE column (bit position) at a time:
 *        a pair differs in this column ⟺ one has 1 and the other 0
 *        number of such pairs = ones × zeros
 *    Add that up for all 32 columns.
 *
 *        nums     bit 3  bit 2  bit 1  bit 0
 *        ────     ─────  ─────  ─────  ─────
 *         4  =      0      1      0      0
 *        14  =      1      1      1      0
 *         2  =      0      0      1      0
 *        ─────────────────────────────────
 *        ones       1      2      2      0
 *        zeros      2      1      1      3
 *        pairs    1×2=2  2×1=2  2×1=2  0×3=0     total = 6 ✔
 *
 *        column "bit 2": the 1s are {4, 14}, the 0s are {2}
 *        → pairs (4,2) and (14,2) differ here = 2 × 1 ✔
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME         SPACE
 *   ───────────────────────────────  ───────────  ──────
 *   1. every pair, popcount(a ^ b)   O(n²)        O(1)
 *   2. per bit: ones × zeros (best)  O(32 × n)    O(1)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Brute force ->  all pairs
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int totalHammingDistance(const vector<int>& a) {
    int total = 0;
    for (int i = 0; i < (int)a.size(); i++)
        for (int j = i + 1; j < (int)a.size(); j++)
            total += __builtin_popcount(a[i] ^ a[j]);
    return total;
}

int main() {

    cout << totalHammingDistance({4, 14, 2}) << endl;   // 6
    cout << totalHammingDistance({4, 14, 4}) << endl;   // 4

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Per bit column (BEST) ->  ones × (n - ones)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int totalHammingDistance(const vector<int>& a) {
    int n = a.size(), total = 0;
    for (int b = 0; b < 32; b++) {
        int ones = 0;
        for (int x : a) ones += (x >> b) & 1;
        total += ones * (n - ones);         // pairs that differ at bit b
    }
    return total;
}

int main() {

    cout << totalHammingDistance({4, 14, 2}) << endl;   // 6
    cout << totalHammingDistance({4, 14, 4}) << endl;   // 4

    return 0;
}
