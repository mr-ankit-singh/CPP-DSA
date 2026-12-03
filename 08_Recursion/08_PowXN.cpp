/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                       08.  POW(X, N)  —  FAST POWER                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Halve the problem           Source : LeetCode 50
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Compute x^n (n can be NEGATIVE, up to ±2^31). Faster than n
 *    multiplications.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        2^10 = 1024        2^-2 = 0.25        2.1^3 = 9.261
 *
 *  How to identify  (WHY RECURSION?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : power with a huge exponent, "faster than O(n)"
 *  ✔ Reason  : x^n is defined by a SMALLER power of itself:
 *        n even:  x^n = (x^(n/2))²
 *        n odd :  x^n = x × (x^(n/2))²
 *    Each call HALVES n → only log2(n) calls.
 *  ⚠ Compute half = pow(x, n/2) ONCE. Writing pow(x,n/2)*pow(x,n/2)
 *    makes 2 calls per level → back to O(n)!
 *  ⚠ n = INT_MIN: -n overflows int → use long long
 *
 *  Recursion tree / chain for 2^10
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        pow(2,10) = half² ............................ 32² = 1024
 *          └ pow(2,5) = 2 × half² ...................... 2 × 4² = 32
 *              └ pow(2,2) = half² ...................... 2² = 4
 *                  └ pow(2,1) = 2 × half² ............... 2 × 1² = 2
 *                      └ pow(2,0) = 1   (base)
 *
 *        ▼ n halves going down     ▲ results squared coming up
 *        5 calls instead of 10 multiplications (log2(10) ≈ 3.3)
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME        SPACE
 *   ───────────────────────────────  ──────────  ──────────
 *   1. multiply n times              O(n)        O(1)
 *   2. recursive fast power          O(log n)    O(log n)
 *   3. iterative (binary of n)       O(log n)    O(1)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Brute force ->  multiply x, |n| times
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
using namespace std;

double powSlow(double x, long long n) {
    if (n < 0) { x = 1 / x; n = -n; }
    double r = 1;
    for (long long i = 0; i < n; i++) r *= x;
    return r;
}

int main() {

    cout << powSlow(2, 10) << " " << powSlow(2, -2) << endl;   // 1024 0.25

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Recursive fast power (BEST idea) ->  half once, square it
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <climits>
using namespace std;

double fastPow(double x, long long n) {
    if (n == 0) return 1;                   // base
    double half = fastPow(x, n / 2);        // ONE call
    if (n % 2 == 0) return half * half;
    return half * half * x;
}

double myPow(double x, int n) {
    long long N = n;                        // avoid -INT_MIN overflow
    if (N < 0) { x = 1 / x; N = -N; }
    return fastPow(x, N);
}

int main() {

    cout << myPow(2, 10) << endl;           // 1024
    cout << myPow(2.1, 3) << endl;          // 9.261
    cout << myPow(2, -2) << endl;           // 0.25
    cout << myPow(1, INT_MIN) << endl;      // 1

    return 0;
}


/*
┌── Approach 3 ─────────────────────────────────────────────────────────────┐
│  Iterative ->  read n in binary: 10 = 1010₂ → x^8 × x^2
│  ✔ Square x every step; multiply into the answer when the bit is 1
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
using namespace std;

int main() {

    double x = 2, result = 1;
    long long n = 10;
    //   n (binary)   bit   x now    result
    //   1010         0     2        1
    //   101          1     4        4
    //   10           0     16       4
    //   1            1     256      1024
    while (n > 0) {
        if (n & 1) result *= x;
        x *= x;
        n >>= 1;
    }
    cout << result << endl;                 // 1024

    return 0;
}
