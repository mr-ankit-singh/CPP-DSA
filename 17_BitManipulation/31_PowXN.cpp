/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                31.  ★ POW(x, n)  —  BINARY EXPONENTIATION                 ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : use the bits of n  Source : LeetCode 50
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Compute xⁿ (n can be negative, |n| up to 2³¹)
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        x = 2, n = 10    → 1024
 *        x = 2.1, n = 3   → 9.261
 *        x = 2, n = -2    → 0.25
 *
 *  How to identify  (WHY BITS OF n?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : power with a HUGE exponent (also "a^b mod m" in
 *    number theory, matrix power for Fibonacci)
 *  ✔ Reason  : write n in binary. Each 1 bit at position k means
 *    "multiply by x^(2ᵏ)". And x^(2ᵏ) is easy: square the previous one.
 *
 *        n = 10 = 1 0 1 0₂ = 8 + 2
 *
 *        x¹⁰ = x⁸ × x²
 *
 *        bit k   bit of n   x^(2ᵏ)      take it?
 *        ─────   ────────   ─────────   ────────
 *          0        0       x¹  = 2       no
 *          1        1       x²  = 4       yes   ans = 4
 *          2        0       x⁴  = 16      no
 *          3        1       x⁸  = 256     yes   ans = 4 × 256 = 1024 ✔
 *
 *  ✔ Only log₂(n) squarings instead of n multiplications
 *        n = 2³¹ → 31 steps instead of 2 billion
 *
 *  Loop form (line by line)
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        while (n > 0) {
 *            if (n & 1) ans *= x;     current lowest bit is 1 → take
 *            x *= x;                  x becomes x², x⁴, x⁸, ...
 *            n >>= 1;                 move to the next bit
 *        }
 *
 *  ✔ Negative n: xⁿ = (1/x)^(-n). Use long long for -n because
 *    -(INT_MIN) overflows int.
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME       SPACE
 *   ───────────────────────────────  ─────────  ──────────
 *   1. multiply n times              O(n)       O(1)
 *   2. recursive halving             O(log n)   O(log n)
 *   3. iterative on bits  (best)     O(log n)   O(1)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Multiply n times ->  too slow for n = 2³¹
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
using namespace std;

double myPow(double x, int n) {
    long long N = n;
    if (N < 0) { x = 1 / x; N = -N; }
    double ans = 1;
    for (long long i = 0; i < N; i++) ans *= x;
    return ans;
}

int main() {

    cout << myPow(2, 10) << " " << myPow(2.1, 3) << " " << myPow(2, -2)
         << endl;                           // 1024 9.261 0.25

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Recursive halving ->  xⁿ = (x^(n/2))², times x if n is odd
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
using namespace std;

double power(double x, long long n) {
    if (n == 0) return 1;
    double half = power(x, n / 2);
    return (n % 2) ? half * half * x : half * half;
}

double myPow(double x, int n) {
    long long N = n;
    return N < 0 ? 1 / power(x, -N) : power(x, N);
}

int main() {

    cout << myPow(2, 10) << " " << myPow(2.1, 3) << " " << myPow(2, -2)
         << endl;                           // 1024 9.261 0.25

    return 0;
}


/*
┌── Approach 3 ─────────────────────────────────────────────────────────────┐
│  Iterative on bits (BEST) ->  take x^(2ᵏ) where bit k of n is 1
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <climits>
using namespace std;

double myPow(double x, int n) {
    long long N = n;
    if (N < 0) { x = 1 / x; N = -N; }
    double ans = 1;
    while (N > 0) {
        if (N & 1) ans *= x;
        x *= x;
        N >>= 1;
    }
    return ans;
}

int main() {

    cout << myPow(2, 10) << " " << myPow(2.1, 3) << " " << myPow(2, -2)
         << endl;                           // 1024 9.261 0.25
    cout << myPow(1.0, INT_MIN) << " " << myPow(-1.0, INT_MAX) << endl;
    // 1 -1

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Same idea with modulo ->  (a^b) % m, classic in number theory
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
using namespace std;

long long modPow(long long a, long long b, long long m) {
    long long ans = 1;
    a %= m;
    while (b > 0) {
        if (b & 1) ans = ans * a % m;
        a = a * a % m;
        b >>= 1;
    }
    return ans;
}

int main() {

    cout << modPow(2, 10, 1000) << endl;                // 24
    cout << modPow(3, 1000000000, 1000000007) << endl;  // 235939645

    return 0;
}
