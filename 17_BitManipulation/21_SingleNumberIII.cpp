/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║            21.  ★ SINGLE NUMBER III  (two numbers appear once)            ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : XOR all, split by the lowest set bit  Source : LC 260
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Every number appears twice except TWO numbers that appear once.
 *    Find both, in O(n) time and O(1) space.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        nums = [1, 2, 1, 3, 2, 5]   → [3, 5]
 *
 *  How to identify  (WHY XOR + SPLIT?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "two elements appear once, the rest twice"
 *  ✔ Step 1  : XOR everything → x = a ^ b  (pairs cancel)
 *    Problem: one number holds BOTH answers mixed together.
 *  ✔ Step 2  : a != b → x has at least one 1 bit. A 1 in x means
 *    "a and b DIFFER here". Take the lowest one:  bit = x & -x
 *  ✔ Step 3  : split all numbers into 2 groups by that bit:
 *        - a goes to one group, b to the other (they differ there)
 *        - both copies of any pair go to the SAME group (same number)
 *    → each group is now "Single Number I" → XOR each group
 *
 *  Trace
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        XOR all = 1^2^1^3^2^5 = 3 ^ 5
 *
 *              3 = 0 1 1
 *              5 = 1 0 1
 *          ───────────── ^
 *          x   = 1 1 0      (6)
 *          -x  = ...0 1 0
 *          bit = 0 1 0      (x & -x = 2)   3 and 5 differ at bit 1
 *
 *        num  binary  bit 1?   group
 *        ───  ──────  ──────   ─────
 *         1   0 0 1     0       B
 *         2   0 1 0     1       A
 *         1   0 0 1     0       B
 *         3   0 1 1     1       A
 *         2   0 1 0     1       A
 *         5   1 0 1     0       B
 *
 *        group A: 2 ^ 3 ^ 2 = 3        group B: 1 ^ 1 ^ 5 = 5
 *        answer [3, 5] ✔
 *
 *  ⚠ x & -x overflows for x = INT_MIN → do it in unsigned
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME      SPACE
 *   ───────────────────────────────  ────────  ──────
 *   1. hash map counts               O(n)      O(n)
 *   2. XOR + split by bit  (best)    O(n)      O(1)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Hash map ->  collect values with count 1
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <unordered_map>
#include <algorithm>
using namespace std;

vector<int> singleNumber(const vector<int>& a) {
    unordered_map<int, int> cnt;
    for (int x : a) cnt[x]++;
    vector<int> res;
    for (auto& [v, c] : cnt) if (c == 1) res.push_back(v);
    sort(res.begin(), res.end());
    return res;
}

int main() {

    auto r = singleNumber({1, 2, 1, 3, 2, 5});
    cout << r[0] << " " << r[1] << endl;    // 3 5

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  XOR + split (BEST) ->  lowest differing bit separates the two
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

vector<int> singleNumber(const vector<int>& a) {
    unsigned x = 0;
    for (int v : a) x ^= v;                 // x = p ^ q
    unsigned bit = x & -x;                  // a bit where p, q differ
    int p = 0, q = 0;
    for (int v : a) {
        if (v & bit) p ^= v;                // group A
        else q ^= v;                        // group B
    }
    return {p, q};
}

int main() {

    auto r = singleNumber({1, 2, 1, 3, 2, 5});
    cout << r[0] << " " << r[1] << endl;    // 3 5
    r = singleNumber({-1, 0});
    cout << r[0] << " " << r[1] << endl;    // -1 0
    r = singleNumber({-2147483648, 7, 7, 0});
    cout << r[0] << " " << r[1] << endl;    // -2147483648 0

    return 0;
}
