/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                22.  XOR OF 1..N  AND  XOR OF A RANGE L..R                 ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : repeating pattern of 4 + prefix idea  Source : GFG classic
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ (a) Find 1 ^ 2 ^ 3 ^ ... ^ n in O(1)
 *  ✔ (b) Find L ^ (L+1) ^ ... ^ R in O(1)
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        n = 5          → 1^2^3^4^5 = 1
 *        L = 3, R = 7   → 3^4^5^6^7 = 3
 *
 *  How to identify  (WHY A PATTERN?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : XOR of a long run of consecutive numbers, n up to 10⁹
 *    (a loop would be too slow, or it's asked as a subproblem)
 *  ✔ Reason  : look at 4 numbers starting at a multiple of 4:
 *
 *        4k     = ...x x 0 0
 *        4k + 1 = ...x x 0 1      the high part "x x" is the SAME
 *        4k + 2 = ...x x 1 0      in all four → appears 4 times
 *        4k + 3 = ...x x 1 1      → cancels
 *        ─────────────────── ^
 *                 ...0 0 0 0      low bits: 00^01^10^11 = 00
 *
 *    → every complete block of 4 XORs to 0. Only the "leftover" at
 *      the end matters, so the answer depends only on n % 4:
 *
 *        n % 4    leftover after the last full block    result
 *        ─────    ──────────────────────────────────    ──────
 *          0      (block 0..n-1 done) ^ n                 n
 *          1      n-1 ^ n  (= 4k ^ 4k+1 = 1)              1
 *          2      1 ^ n                                   n + 1
 *          3      a full block                            0
 *
 *  ✔ Range: like prefix sums,  XOR(L..R) = f(R) ^ f(L - 1)
 *        f(7) = 1^2^3^4^5^6^7,  f(2) = 1^2
 *        f(7) ^ f(2) = 3^4^5^6^7    (1 and 2 cancel)
 *        = 0 ^ 3 = 3 ✔
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME      SPACE
 *   ───────────────────────────────  ────────  ──────
 *   1. loop                          O(n)      O(1)
 *   2. n % 4 formula  (best)         O(1)      O(1)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Loop ->  simple but O(n)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
using namespace std;

int main() {

    int x = 0;
    for (int i = 1; i <= 5; i++) x ^= i;
    int y = 0;
    for (int i = 3; i <= 7; i++) y ^= i;
    cout << x << " " << y << endl;          // 1 3

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Pattern of 4 (BEST) ->  f(n) by n % 4,  range = f(R) ^ f(L-1)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
using namespace std;

long long f(long long n) {                  // 1 ^ 2 ^ ... ^ n
    switch (n % 4) {
        case 0: return n;
        case 1: return 1;
        case 2: return n + 1;
        default: return 0;
    }
}

long long rangeXor(long long L, long long R) { return f(R) ^ f(L - 1); }

int main() {

    for (int n = 1; n <= 8; n++) cout << f(n) << " ";
    cout << endl;                           // 1 3 0 4 1 7 0 8
    cout << f(5) << " " << rangeXor(3, 7) << endl;  // 1 3
    cout << f(1000000000) << endl;          // 1000000000

    return 0;
}
