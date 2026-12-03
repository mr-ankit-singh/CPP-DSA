/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                          08.  ★ BITMASK = SUBSET                          ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  The idea
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ n items → n bits. Bit i = 1 means "item i is IN the set".
 *  ✔ So ONE integer describes ONE subset, and the numbers
 *    0 .. 2ⁿ - 1 describe ALL 2ⁿ subsets.
 *
 *        items = {a, b, c}       bit 0 = a, bit 1 = b, bit 2 = c
 *
 *        mask   bits (c b a)   subset
 *        ────   ────────────   ─────────
 *        0        0 0 0        { }
 *        1        0 0 1        {a}
 *        2        0 1 0        {b}
 *        3        0 1 1        {a, b}
 *        4        1 0 0        {c}
 *        5        1 0 1        {a, c}
 *        6        1 1 0        {b, c}
 *        7        1 1 1        {a, b, c}
 *
 *  ✔ Why it works: counting 0, 1, 2 ... in binary goes through EVERY
 *    combination of bits exactly once (like an odometer).
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  SET OPERATIONS  =  BIT OPERATIONS                                   ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   SET OPERATION            BITMASK                 A=0b0110 B=0b0011
 *   ───────────────────────  ──────────────────────  ─────────────────
 *   union A ∪ B              A | B                   0111
 *   intersection A ∩ B       A & B                   0010
 *   difference A \ B         A & ~B                  0100
 *   symmetric difference     A ^ B                   0101
 *   add item i               A | (1 << i)
 *   remove item i            A & ~(1 << i)
 *   contains item i?         (A >> i) & 1
 *   size |A|                 popcount(A)             2
 *   A is a subset of B?      (A & B) == A
 *   full set of n items      (1 << n) - 1            1111 (n=4)
 *   complement in n items    full ^ A                1001
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  ALL SUBSETS  —  two nested loops                                    ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        for (mask = 0; mask < (1 << n); mask++)      2ⁿ subsets
 *            for (i = 0; i < n; i++)                  n items
 *                if (mask >> i & 1) → item i is in this subset
 *
 *        time O(n × 2ⁿ)  → fine for n <= 20 (about 2 × 10⁷)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  ALL SUBMASKS OF A MASK  —  sub = (sub - 1) & mask                   ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        mask = 1011  (items 0, 1, 3).  Submasks in decreasing order:
 *
 *          sub     sub - 1   & mask   next sub
 *          ────    ───────   ──────   ────────
 *          1011    1010      1010     1010
 *          1010    1001      1001     1001
 *          1001    1000      1000     1000
 *          1000    0111      0011     0011
 *          0011    0010      0010     0010
 *          0010    0001      0001     0001
 *          0001    0000      0000     0000  → stop after processing 0
 *
 *        WHY: "- 1" counts down; "& mask" throws away bits that are NOT
 *        in mask → like counting down using only mask's bit positions.
 *        Over ALL masks this costs O(3ⁿ) in total (each item: not in
 *        mask / in mask but not in sub / in both).
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   4)  WHERE BITMASKS ARE USED                                             ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Generate subsets / combinations (n <= 20)
 *  ✔ Bitmask DP: dp[mask] or dp[mask][i] (TSP, assignment), n <= 20
 *  ✔ A set of letters a..z in ONE int (26 bits) → compare words fast
 *  ✔ Visited set in BFS over states ("visit all nodes")
 *  ✔ Flags / permissions:  READ = 1, WRITE = 2, EXEC = 4
 */


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Print every subset of {a, b, c} with its mask
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <bitset>
#include <vector>
using namespace std;

int main() {

    vector<char> items = {'a', 'b', 'c'};
    int n = items.size();
    for (int mask = 0; mask < (1 << n); mask++) {
        cout << mask << " " << bitset<3>(mask) << " { ";
        for (int i = 0; i < n; i++)
            if ((mask >> i) & 1) cout << items[i] << " ";
        cout << "}" << endl;
    }
    // 0 000 { }
    // 1 001 { a }
    // 2 010 { b }
    // 3 011 { a b }
    // 4 100 { c }
    // 5 101 { a c }
    // 6 110 { b c }
    // 7 111 { a b c }

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Set operations on masks
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <bitset>
using namespace std;

int main() {

    int A = 0b0110, B = 0b0011, full = (1 << 4) - 1;
    cout << bitset<4>(A | B) << " " << bitset<4>(A & B) << " "
         << bitset<4>(A & ~B) << " " << bitset<4>(A ^ B) << endl;
    // 0111 0010 0100 0101
    cout << bitset<4>(full ^ A) << " " << __builtin_popcount(A) << endl;
    // 1001 2
    cout << ((0b0010 & A) == 0b0010) << endl;       // 1  ({1} ⊆ A)

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  All submasks ->  sub = (sub - 1) & mask, stop after 0
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <bitset>
using namespace std;

int main() {

    int mask = 0b1011;
    for (int sub = mask; ; sub = (sub - 1) & mask) {
        cout << bitset<4>(sub) << " ";
        if (sub == 0) break;
    }
    cout << endl;   // 1011 1010 1001 1000 0011 0010 0001 0000

    return 0;
}
