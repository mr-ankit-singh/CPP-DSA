/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                             10.  POWER OF TWO                             ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : n & (n - 1)   Source : LeetCode 231
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Return true if n is a power of two (n = 2ˣ for some x >= 0)
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        n = 1    → true  (2⁰)        n = 16  → true  (2⁴)
 *        n = 12   → false             n = 0   → false
 *        n = -16  → false
 *
 *  How to identify  (WHY BITS?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "power of 2"
 *  ✔ Reason  : in binary a power of 2 has EXACTLY ONE set bit
 *
 *        1 = 0 0 0 0 1      12 = 0 1 1 0 0   ← two 1s → not a power
 *        2 = 0 0 0 1 0
 *        4 = 0 0 1 0 0
 *        8 = 0 1 0 0 0
 *       16 = 1 0 0 0 0
 *
 *    n & (n - 1) removes the lowest 1 (file 05). If nothing is left,
 *    there was only one 1.
 *
 *  Line by line for n = 16 and n = 12
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        n        = 1 0 0 0 0         n        = 0 1 1 0 0
 *        n - 1    = 0 1 1 1 1         n - 1    = 0 1 0 1 1
 *        ─────────────────── &        ─────────────────── &
 *                   0 0 0 0 0  ✔                 0 1 0 0 0  ✘
 *
 *  ⚠ Check n > 0 first: 0 has no 1 bit, and negatives have the sign
 *    bit set (INT_MIN = 1000...0 would look like "one 1 bit").
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME       SPACE
 *   ───────────────────────────────  ─────────  ──────
 *   1. keep dividing by 2            O(log n)   O(1)
 *   2. popcount == 1                 O(1)       O(1)
 *   3. n & (n - 1) == 0  (best)      O(1)       O(1)
 *   4. 2³⁰ % n == 0                  O(1)       O(1)
 *      (2³⁰ is divisible only by powers of 2)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Divide by 2 while even ->  must end at exactly 1
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
using namespace std;

bool isPowerOfTwo(int n) {
    if (n <= 0) return false;
    while (n % 2 == 0) n /= 2;
    return n == 1;
}

int main() {

    for (int n : {1, 16, 12, 0, -16}) cout << isPowerOfTwo(n) << " ";
    cout << endl;                           // 1 1 0 0 0

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Count the set bits ->  exactly one?
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
using namespace std;

bool isPowerOfTwo(int n) {
    return n > 0 && __builtin_popcount(n) == 1;
}

int main() {

    for (int n : {1, 16, 12, 0, -16}) cout << isPowerOfTwo(n) << " ";
    cout << endl;                           // 1 1 0 0 0

    return 0;
}


/*
┌── Approach 3 ─────────────────────────────────────────────────────────────┐
│  n & (n - 1) (BEST) ->  remove the only 1, nothing should be left
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <climits>
using namespace std;

bool isPowerOfTwo(int n) {
    return n > 0 && (n & (n - 1)) == 0;
}

int main() {

    for (int n : {1, 16, 12, 0, -16, INT_MIN, 1 << 30})
        cout << isPowerOfTwo(n) << " ";
    cout << endl;                           // 1 1 0 0 0 0 1

    return 0;
}


/*
┌── Approach 4 ─────────────────────────────────────────────────────────────┐
│  Divisor trick ->  the biggest int power of 2 is 2³⁰
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
using namespace std;

bool isPowerOfTwo(int n) {
    return n > 0 && (1 << 30) % n == 0;
}

int main() {

    for (int n : {1, 16, 12, 0, 6}) cout << isPowerOfTwo(n) << " ";
    cout << endl;                           // 1 1 0 0 0

    return 0;
}
