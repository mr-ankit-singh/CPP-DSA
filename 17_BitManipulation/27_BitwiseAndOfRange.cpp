/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                    27.  ★ BITWISE AND OF NUMBERS RANGE                    ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : common binary prefix  Source : LeetCode 201
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Return left & (left+1) & ... & right   (0 <= left <= right < 2³¹)
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        left = 5, right = 7     → 4
 *        left = 1, right = 2³¹-1 → 0
 *
 *  How to identify  (WHY COMMON PREFIX?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : AND over a huge RANGE (a loop would be 2 × 10⁹ steps)
 *  ✔ Reason  : AND keeps a bit only if EVERY number has it.
 *    Write left and right in binary. They share some top bits (the
 *    common prefix), then they differ at some bit k (left has 0,
 *    right has 1). Counting from left to right passes through
 *    ...k=0 111..1  →  ...k=1 000..0, so every bit BELOW the prefix
 *    is 0 in at least one number → AND kills it.
 *
 *        5 = 1 0 1
 *        6 = 1 1 0
 *        7 = 1 1 1
 *            ▲ └─┘
 *            │  these bits are 0 somewhere in the range
 *            common prefix "1"
 *        AND = 1 0 0 = 4 ✔
 *
 *        left  = 1 0 1 1 0 1    (45)
 *        right = 1 0 1 1 1 0    (46)        prefix 1011, rest → 0
 *        AND   = 1 0 1 1 0 0    (44)
 *
 *  Way 1: shift both right until equal, count shifts, shift back
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        left   right   shift
 *        ────   ─────   ─────
 *        101    111       0
 *         10     11       1
 *          1      1       2    equal → prefix = 1
 *        answer = 1 << 2 = 100 = 4
 *
 *  Way 2: keep removing the lowest 1 of right while right > left
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        right = 111 → 110 (still > 5) → 100 (<= 5 stop) → 4
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME      SPACE
 *   ───────────────────────────────  ────────  ──────
 *   1. AND every number              O(n)      O(1)
 *   2. shift to the common prefix    O(31)     O(1)
 *   3. right &= right - 1 (Kernighan) O(31)    O(1)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Brute force ->  AND everything (too slow for big ranges)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
using namespace std;

int rangeBitwiseAnd(int left, int right) {
    long long res = left;                   // long long: i++ can't overflow
    for (long long i = left + 1LL; i <= right && res; i++) res &= i;
    return res;
}

int main() {

    cout << rangeBitwiseAnd(5, 7) << " " << rangeBitwiseAnd(45, 46)
         << endl;                           // 4 44

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Shift to the common prefix ->  count shifts, then shift back
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
using namespace std;

int rangeBitwiseAnd(int left, int right) {
    int shift = 0;
    while (left != right) {
        left >>= 1;
        right >>= 1;
        shift++;
    }
    return left << shift;
}

int main() {

    cout << rangeBitwiseAnd(5, 7) << " " << rangeBitwiseAnd(45, 46) << " "
         << rangeBitwiseAnd(1, 2147483647) << endl;     // 4 44 0

    return 0;
}


/*
┌── Approach 3 ─────────────────────────────────────────────────────────────┐
│  Kernighan on right ->  drop lowest 1s until right <= left
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
using namespace std;

int rangeBitwiseAnd(int left, int right) {
    while (right > left) right &= right - 1;
    return right;
}

int main() {

    cout << rangeBitwiseAnd(5, 7) << " " << rangeBitwiseAnd(45, 46) << " "
         << rangeBitwiseAnd(1, 2147483647) << " "
         << rangeBitwiseAnd(12, 12) << endl;            // 4 44 0 12

    return 0;
}
