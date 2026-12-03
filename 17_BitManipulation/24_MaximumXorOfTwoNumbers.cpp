/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                     24.  ★ MAXIMUM XOR OF TWO NUMBERS                     ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : greedy from the highest bit (set / trie)  Source : LC 421
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Return the maximum of nums[i] ^ nums[j] over all pairs
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        nums = [3, 10, 5, 25, 2, 8]   → 28   (5 ^ 25)
 *
 *              5 = 0 0 1 0 1
 *             25 = 1 1 0 0 1
 *          ───────────────── ^
 *                  1 1 1 0 0  = 28
 *
 *  How to identify  (WHY GREEDY ON BITS?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "maximize XOR"
 *  ✔ Reason  : a 1 at a HIGHER bit beats all lower bits together
 *        10000 (16) > 01111 (15)
 *    → decide the answer bit by bit from the TOP: try to make the
 *      current bit 1; keep it if SOME pair can achieve it.
 *  ✔ How to check "some pair gives prefix c"?
 *        a ^ b = c  ⟺  a ^ c = b      (XOR property)
 *    Put all prefixes (top bits) in a set; for each prefix p check if
 *    p ^ c is also in the set.
 *
 *  Greedy trace  (5 bits; "prefix" = number >> bit)
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        nums: 3=00011 10=01010 5=00101 25=11001 2=00010 8=01000
 *
 *        bit  prefixes in set     try c   p ^ c in set?         best
 *        ───  ──────────────────  ──────  ────────────────────  ─────
 *         4   {0, 1}              1       0^1=1 ✔               1
 *         3   {0, 1, 3}           11      0^3=3 ✔               11
 *         2   {0, 1, 2, 6}        111     1^7=6 ✔               111
 *         1   {1, 2, 4, 5, 12}    1111    none ✘                1110
 *         0   {3,10,5,25,2,8}     11101   none ✘                11100
 *
 *        best = 11100 = 28 ✔
 *
 *  Trie version  (same greedy, one number at a time)
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        insert every number as a 32-level path of bits (0 / 1)
 *        for each x: walk the trie, at each bit prefer the OPPOSITE
 *        bit (it gives a 1 in x ^ y); if missing, take the same bit
 *
 *        x = 5 = 0 0 1 0 1   → wants the opposite path 1 1 0 1 0
 *
 *        bit  x's bit  want  trie has it?          take  xor bit
 *        ───  ───────  ────  ────────────────────  ────  ───────
 *         4      0      1    yes (only 25 = 11001)   1      1
 *         3      0      1    yes                     1      1
 *         2      1      0    yes                     0      1
 *         1      0      1    no (25 has 0)           0      0
 *         0      1      0    no (25 has 1)           1      0
 *
 *        best partner for 5 = 11001 = 25,  5 ^ 25 = 11100 = 28 ✔
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME         SPACE
 *   ───────────────────────────────  ───────────  ──────────
 *   1. every pair                    O(n²)        O(1)
 *   2. greedy + hash set of prefixes O(32 × n)    O(n)
 *   3. greedy with a binary trie     O(32 × n)    O(32 × n)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Brute force ->  all pairs
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int findMaximumXOR(const vector<int>& a) {
    int best = 0;
    for (int i = 0; i < (int)a.size(); i++)
        for (int j = i + 1; j < (int)a.size(); j++)
            best = max(best, a[i] ^ a[j]);
    return best;
}

int main() {

    cout << findMaximumXOR({3, 10, 5, 25, 2, 8}) << endl;   // 28

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Greedy + prefix set ->  try to set each bit from the top
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <unordered_set>
using namespace std;

int findMaximumXOR(const vector<int>& a) {
    int best = 0;
    for (int bit = 30; bit >= 0; bit--) {
        unordered_set<int> prefixes;
        for (int x : a) prefixes.insert(x >> bit);
        int candidate = (best << 1) | 1;    // try a 1 at this bit
        bool ok = false;
        for (int p : prefixes)
            if (prefixes.count(p ^ candidate)) { ok = true; break; }
        best = ok ? candidate : (best << 1);
    }
    return best;
}

int main() {

    cout << findMaximumXOR({3, 10, 5, 25, 2, 8}) << endl;   // 28
    cout << findMaximumXOR({14, 70, 53, 83, 49, 91, 36, 80, 92, 51, 66, 70})
         << endl;                                           // 127

    return 0;
}


/*
┌── Approach 3 ─────────────────────────────────────────────────────────────┐
│  Binary trie ->  for each x walk towards the opposite bits
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <array>
#include <algorithm>
using namespace std;

struct Trie {
    vector<array<int, 2>> child{{0, 0}};    // node 0 = root
    void insert(int x) {
        int node = 0;
        for (int b = 30; b >= 0; b--) {
            int bit = (x >> b) & 1;
            if (!child[node][bit]) {
                child[node][bit] = child.size();
                child.push_back({0, 0});
            }
            node = child[node][bit];
        }
    }
    int bestWith(int x) {
        int node = 0, res = 0;
        for (int b = 30; b >= 0; b--) {
            int want = ((x >> b) & 1) ^ 1;  // opposite bit
            if (child[node][want]) {
                res |= 1 << b;
                node = child[node][want];
            } else {
                node = child[node][want ^ 1];
            }
        }
        return res;
    }
};

int findMaximumXOR(const vector<int>& a) {
    Trie t;
    for (int x : a) t.insert(x);
    int best = 0;
    for (int x : a) best = max(best, t.bestWith(x));
    return best;
}

int main() {

    cout << findMaximumXOR({3, 10, 5, 25, 2, 8}) << endl;   // 28
    cout << findMaximumXOR({0}) << endl;                    // 0

    return 0;
}
