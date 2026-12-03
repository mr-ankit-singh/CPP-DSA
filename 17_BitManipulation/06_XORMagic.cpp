/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                             06.  ★ XOR MAGIC                              ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  The 5 properties  (everything else follows from these)
 *  ────────────────────────────────────────────────────────────────────────────
 *   PROPERTY                    MEANING
 *   ──────────────────────────  ──────────────────────────────────────
 *   1. a ^ a = 0                same number cancels itself
 *   2. a ^ 0 = a                0 changes nothing
 *   3. a ^ b = b ^ a            order doesn't matter (commutative)
 *   4. (a^b)^c = a^(b^c)        grouping doesn't matter (associative)
 *   5. a ^ b = c  ⟺  a ^ c = b  you can "move" a term to the other side
 *
 *  WHY per bit:  XOR = "is the number of 1s ODD?"
 *        1 ^ 1 = 0  (two 1s, even)      1 ^ 0 = 1 (one 1, odd)
 *        XOR of many numbers at one bit position = 1 if that bit is
 *        ON in an ODD number of them.
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  CANCELLATION  —  pairs disappear                                    ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        4 ^ 1 ^ 2 ^ 1 ^ 2
 *        = 4 ^ (1 ^ 1) ^ (2 ^ 2)      reorder (properties 3, 4)
 *        = 4 ^ 0 ^ 0                  (property 1)
 *        = 4                          (property 2)
 *
 *        bit view (count of 1s in each column):
 *
 *                 bit 2  bit 1  bit 0
 *          4    =   1      0      0
 *          1    =   0      0      1
 *          2    =   0      1      0
 *          1    =   0      0      1
 *          2    =   0      1      0
 *          ────────────────────────
 *          ones     1      2      2
 *          odd?     1      0      0      → 100 = 4 ✔
 *
 *  → "every number appears twice except one" → XOR all → the answer
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  SWAP WITHOUT A TEMP  —  line by line                                ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        a = 5 (101),  b = 3 (011)
 *
 *        line           a              b
 *        ───────────    ────────────   ────────────
 *        start          101  (a)       011  (b)
 *        a = a ^ b      110  (a^b)     011  (b)
 *        b = a ^ b      110  (a^b)     101  (a^b^b = a)
 *        a = a ^ b      011  (a^b^a=b) 101  (a)        swapped ✔
 *
 *        ⚠ If a and b are the SAME variable (swap(x, x) via refs),
 *          the first line makes it 0. Use std::swap in real code.
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  XOR FROM 1 TO n  —  repeats every 4                                 ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        n   1^2^...^n   n % 4
 *        ─   ─────────   ─────
 *        1       1         1     → 1
 *        2       3         2     → n + 1
 *        3       0         3     → 0
 *        4       4         0     → n
 *        5       1         1     → 1
 *        6       7         2     → n + 1
 *        7       0         3     → 0
 *        8       8         0     → n
 *
 *        WHY: every block (4k, 4k+1, 4k+2, 4k+3) XORs to 0
 *             (4k ^ 4k+1 = 1,  4k+2 ^ 4k+3 = 1,  1 ^ 1 = 0)
 *
 *        XOR of L..R  =  f(R) ^ f(L - 1)      (prefix idea, file 22)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   4)  PREFIX XOR  —  same as prefix sum                                   ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        P[i] = a[0] ^ a[1] ^ ... ^ a[i-1]
 *        XOR of a[l..r] = P[r+1] ^ P[l]   (the common part cancels)
 *
 *          P[r+1] = a0 ^ a1 ^ ... ^ a(l-1) ^ al ^ ... ^ ar
 *          P[l]   = a0 ^ a1 ^ ... ^ a(l-1)
 *          ──────────────────────────────── ^
 *                                            al ^ ... ^ ar ✔
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   5)  OTHER USES                                                          ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Toggle:      x ^= (1 << i)
 *  ✔ "Are a and b different at bit i?"  ((a ^ b) >> i) & 1
 *  ✔ Same sign?   (a ^ b) >= 0     (sign bits equal → XOR sign = 0)
 *  ✔ a ^ b = number of bit differences after popcount (Hamming)
 *  ✔ Simple encryption: msg ^ key ^ key = msg
 */


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Cancellation ->  find the number that appears once
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {

    vector<int> a = {4, 1, 2, 1, 2};
    int x = 0;
    for (int v : a) {
        x ^= v;
        cout << "after " << v << ": x = " << x << endl;
    }
    // after 4: x = 4
    // after 1: x = 5
    // after 2: x = 7
    // after 1: x = 6
    // after 2: x = 4
    cout << "unique = " << x << endl;       // unique = 4

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Swap with XOR + "move to the other side" property
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
using namespace std;

int main() {

    int a = 5, b = 3;
    a = a ^ b;
    b = a ^ b;
    a = a ^ b;
    cout << a << " " << b << endl;          // 3 5

    int c = 9 ^ 12;                         // c = 5
    cout << (c ^ 12) << " " << (c ^ 9) << endl;     // 9 12

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  XOR of 1..n in O(1) ->  check against a loop
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
using namespace std;

int xorUpTo(int n) {
    switch (n % 4) {
        case 0: return n;
        case 1: return 1;
        case 2: return n + 1;
        default: return 0;
    }
}

int main() {

    int run = 0;
    for (int n = 1; n <= 8; n++) {
        run ^= n;
        cout << run << "/" << xorUpTo(n) << " ";
    }
    cout << endl;                           // 1/1 3/3 0/0 4/4 1/1 7/7 0/0 8/8
    cout << (xorUpTo(7) ^ xorUpTo(2)) << endl;      // 3^4^5^6^7 = 3

    return 0;
}
