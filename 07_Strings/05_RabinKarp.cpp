/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                    05.  ★ RABIN-KARP  —  ROLLING HASH                     ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  The idea
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Turn a string into a NUMBER (its hash). Two equal strings have
 *    equal hashes → compare windows by comparing numbers in O(1).
 *  ✔ The trick: the hash of the NEXT window can be computed from the
 *    previous one in O(1) ("rolling") → O(n + m) on average.
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  POLYNOMIAL HASH  —  the string as a number in base B                ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        value(c) = c - 'a' + 1        (a=1, b=2, ... never 0)
 *        hash("abc") = 1·B² + 2·B¹ + 3·B⁰    (mod M)
 *
 *        just like decimal "123" = 1·10² + 2·10 + 3
 *        B = 31 (or any number > alphabet size), M = 1e9+7 (big prime)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  ROLLING THE WINDOW  (window size m = 3, B = 10 to keep it easy)     ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        text digits:   1 2 3 4
 *
 *        window "1 2 3" → 123
 *        slide right:
 *          step 1: remove the left digit     123 - 1·10²  =  23
 *          step 2: shift (multiply by B)      23 × 10     = 230
 *          step 3: add the new digit         230 + 4      = 234 ✔
 *
 *        new = (old - left · B^(m-1)) · B + right        (all mod M)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  COLLISIONS  —  same hash, different strings                         ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Hashes are taken mod M, so two different strings CAN share a
 *    hash (rare, ~1/M per comparison)
 *  ✔ Safe search: when hashes match, verify with a real comparison
 *  ✔ Or use TWO different (B, M) pairs ("double hashing") → the
 *    chance of a false match becomes ~1/M²
 *
 *        hash equal  → maybe equal → check characters
 *        hash differ → DEFINITELY different (no check needed)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   4)  PREFIX HASHES  —  hash of ANY substring in O(1)                     ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        H[i] = hash of s[0..i-1],  P[i] = Bⁱ
 *        hash(s[l..r]) = H[r+1] - H[l] · P[r-l+1]      (mod M)
 *
 *        (like prefix sums, but the left part must be "shifted" by
 *         B^len before subtracting)
 *
 *        used for: longest duplicate substring, comparing many
 *        substrings, palindrome checks with a reversed hash
 *
 *   SEARCH METHOD        TIME           NOTES
 *   ───────────────────  ─────────────  ────────────────────────────
 *   naive                O(n × m)       simple
 *   KMP                  O(n + m)       exact, no hashing
 *   Rabin-Karp           O(n + m) avg   easy to extend (many patterns,
 *                                       2D, substring compare)
 */


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Rolling hash search ->  verify on a hash match
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
using namespace std;

vector<int> rabinKarp(const string& t, const string& p) {
    const long long B = 31, M = 1e9 + 7;
    int n = t.size(), m = p.size();
    vector<int> res;
    if (m > n) return res;
    long long hp = 0, ht = 0, power = 1;    // power = B^(m-1)
    for (int i = 0; i < m; i++) {
        hp = (hp * B + (p[i] - 'a' + 1)) % M;
        ht = (ht * B + (t[i] - 'a' + 1)) % M;
        if (i > 0) power = power * B % M;
    }
    for (int s = 0; ; s++) {
        if (hp == ht && t.compare(s, m, p) == 0) res.push_back(s);
        if (s + m == n) break;
        ht = (ht - (t[s] - 'a' + 1) * power % M + M) % M;   // remove left
        ht = (ht * B + (t[s + m] - 'a' + 1)) % M;           // add right
    }
    return res;
}

int main() {

    for (int x : rabinKarp("ababababaca", "ababaca")) cout << x << " ";
    cout << endl;                           // 4
    for (int x : rabinKarp("abracadabra", "abra")) cout << x << " ";
    cout << endl;                           // 0 7

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Prefix hashes ->  compare any two substrings in O(1)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
using namespace std;

struct Hasher {
    const long long B = 31, M = 1e9 + 7;
    vector<long long> H, P;
    Hasher(const string& s) : H(s.size() + 1, 0), P(s.size() + 1, 1) {
        for (int i = 0; i < (int)s.size(); i++) {
            H[i + 1] = (H[i] * B + (s[i] - 'a' + 1)) % M;
            P[i + 1] = P[i] * B % M;
        }
    }
    long long get(int l, int r) {           // hash of s[l..r]
        return ((H[r + 1] - H[l] * P[r - l + 1]) % M + M) % M;
    }
};

int main() {

    string s = "abcxabcy";
    Hasher h(s);
    cout << (h.get(0, 2) == h.get(4, 6)) << endl;   // 1  ("abc" == "abc")
    cout << (h.get(0, 3) == h.get(4, 7)) << endl;   // 0  ("abcx" vs "abcy")

    return 0;
}
