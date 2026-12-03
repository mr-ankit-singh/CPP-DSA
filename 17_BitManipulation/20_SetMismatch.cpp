/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║             20.  SET MISMATCH  (one duplicate + one missing)              ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : XOR → split by a differing bit  Source : LeetCode 645
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ nums should contain 1..n, but one number got DUPLICATED and so
 *    another number is MISSING. Return [duplicate, missing].
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        nums = [1, 2, 2, 4]     → [2, 3]
 *        nums = [3, 1, 3]        → [3, 2]
 *
 *  How to identify  (WHY XOR?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "range 1..n, one repeated, one missing", O(1) space
 *  ✔ Step 1  : XOR all nums AND all of 1..n
 *        present-once numbers appear twice → cancel
 *        duplicate d appears 3 times → stays once
 *        missing m appears once      → stays
 *        → x = d ^ m        (not 0, because d != m)
 *
 *  ✔ Step 2  : d and m differ in at least one bit — pick the lowest
 *    set bit of x:  bit = x & -x. Split EVERY number (nums and 1..n)
 *    into two groups by that bit. d and m land in DIFFERENT groups,
 *    and everything else still cancels inside its group.
 *
 *  ✔ Step 3  : the two group XORs are d and m (we don't know which is
 *    which) → check which one appears in nums
 *
 *  Trace  ([1, 2, 2, 4], n = 4)
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        XOR all:   1^2^2^4  ^  1^2^3^4  =  2 ^ 3  =  010 ^ 011 = 001
 *        bit = 001 (bit 0)
 *
 *        group (bit 0 = 1):  nums 1        range 1, 3   → 1^1^3 = 3
 *        group (bit 0 = 0):  nums 2, 2, 4  range 2, 4   → 2^2^4^2^4 = 2
 *
 *        candidates 3 and 2. Is 3 in nums? no → missing = 3, dup = 2
 *        answer [2, 3] ✔
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME      SPACE
 *   ───────────────────────────────  ────────  ──────
 *   1. count array                   O(n)      O(n)
 *   2. sum + sum of squares (math)   O(n)      O(1)
 *   3. XOR + split by bit            O(n)      O(1)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Count array ->  count 2 = duplicate, count 0 = missing
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

vector<int> findErrorNums(const vector<int>& a) {
    int n = a.size();
    vector<int> cnt(n + 1, 0);
    for (int x : a) cnt[x]++;
    int dup = 0, miss = 0;
    for (int v = 1; v <= n; v++) {
        if (cnt[v] == 2) dup = v;
        if (cnt[v] == 0) miss = v;
    }
    return {dup, miss};
}

int main() {

    auto r = findErrorNums({1, 2, 2, 4});
    cout << r[0] << " " << r[1] << endl;    // 2 3

    return 0;
}


/*
┌── Approach 3 ─────────────────────────────────────────────────────────────┐
│  XOR + split by the lowest differing bit (O(1) space)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

vector<int> findErrorNums(const vector<int>& a) {
    int n = a.size(), x = 0;
    for (int i = 0; i < n; i++) x ^= a[i] ^ (i + 1);   // x = dup ^ miss
    int bit = x & -x;                                   // lowest set bit
    int g1 = 0, g0 = 0;
    for (int i = 0; i < n; i++) {
        if (a[i] & bit) g1 ^= a[i]; else g0 ^= a[i];
        if ((i + 1) & bit) g1 ^= i + 1; else g0 ^= i + 1;
    }
    for (int v : a)
        if (v == g1) return {g1, g0};       // g1 is in nums → duplicate
    return {g0, g1};
}

int main() {

    auto r = findErrorNums({1, 2, 2, 4});
    cout << r[0] << " " << r[1] << endl;    // 2 3
    r = findErrorNums({3, 1, 3});
    cout << r[0] << " " << r[1] << endl;    // 3 2
    r = findErrorNums({1, 1});
    cout << r[0] << " " << r[1] << endl;    // 1 2

    return 0;
}
