/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                30.  ★ DIVIDE TWO INTEGERS  (without * / %)                ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : subtract the biggest shifted divisor  Source : LC 29
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Return dividend / divisor (truncated towards 0) without using
 *    *, / or %. If the result overflows int, return INT_MAX.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        10 / 3   → 3        7 / -3  → -2
 *        43 / 3   → 14       INT_MIN / -1 → INT_MAX (overflow)
 *
 *  How to identify  (WHY SHIFTS?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "without * / %"
 *  ✔ Slow way: subtract divisor again and again → 2³¹ steps for
 *    INT_MAX / 1 ✘
 *  ✔ Fast way: divisor << k = divisor × 2ᵏ. Subtract the BIGGEST
 *    shifted divisor that fits, add 2ᵏ to the quotient, repeat.
 *    This is exactly long division in base 2.
 *
 *  Trace  (43 / 3)
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        k   3 << k   fits in remainder?   quotient bit   remainder
 *        ─   ──────   ──────────────────   ────────────   ─────────
 *        3     24     24 <= 43  yes          + 8 (2³)       19
 *        2     12     12 <= 19  yes          + 4 (2²)        7
 *        1      6      6 <= 7   yes          + 2 (2¹)        1
 *        0      3      3 <= 1   no             -             1
 *
 *        quotient = 8 + 4 + 2 = 14 = 1110₂ ✔      (43 = 3 × 14 + 1)
 *
 *  ✔ Signs: work with absolute values (in long long, because
 *    |INT_MIN| doesn't fit in int), fix the sign at the end:
 *        negative ⟺ exactly one of them is negative  (a < 0) ^ (b < 0)
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME       SPACE
 *   ───────────────────────────────  ─────────  ──────
 *   1. repeated subtraction          O(a / b)   O(1)
 *   2. shifted subtraction (best)    O(32)      O(1)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Repeated subtraction ->  correct but far too slow for big inputs
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <cstdlib>
using namespace std;

int divideSlow(int a, int b) {
    long long x = llabs((long long)a), y = llabs((long long)b), q = 0;
    while (x >= y) { x -= y; q++; }
    return ((a < 0) ^ (b < 0)) ? -q : q;
}

int main() {

    cout << divideSlow(10, 3) << " " << divideSlow(7, -3) << " "
         << divideSlow(43, 3) << endl;      // 3 -2 14

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Shifted subtraction (BEST) ->  try 2³¹ ... 2⁰ multiples of divisor
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <climits>
#include <cstdlib>
using namespace std;

int divide(int a, int b) {
    if (a == INT_MIN && b == -1) return INT_MAX;        // overflow
    long long x = llabs((long long)a), y = llabs((long long)b), q = 0;
    for (int k = 31; k >= 0; k--) {
        if ((x >> k) >= y) {                // y << k <= x, no overflow
            x -= y << k;
            q |= 1LL << k;
        }
    }
    return ((a < 0) ^ (b < 0)) ? -q : q;
}

int main() {

    cout << divide(10, 3) << " " << divide(7, -3) << " "
         << divide(43, 3) << endl;          // 3 -2 14
    cout << divide(INT_MIN, -1) << " " << divide(INT_MIN, 1) << " "
         << divide(INT_MAX, 2) << endl;     // 2147483647 -2147483648 1073741823

    return 0;
}
