/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║             25.  ★ SINGLE NUMBER II  (others appear 3 times)              ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : count every bit mod 3  Source : LeetCode 137
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Every element appears THREE times except one, which appears once.
 *    Find it in O(n) time, O(1) space.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        nums = [2, 2, 3, 2]             → 3
 *        nums = [0, 1, 0, 1, 0, 1, 99]   → 99
 *
 *  How to identify  (WHY PER-BIT COUNT?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "appears K times except one"  (K = 3 here)
 *  ✔ XOR fails: a ^ a ^ a = a, triples don't cancel
 *  ✔ Reason  : look at ONE bit position. Each tripled number adds 0 or
 *    3 to that column's count. So  count % 3  = the single number's
 *    bit at that position.
 *
 *        num    bit 1  bit 0
 *        ───    ─────  ─────
 *         2       1      0
 *         2       1      0
 *         3       1      1
 *         2       1      0
 *        ─────────────────
 *        count    4      1
 *        % 3      1      1     → 11 = 3 ✔
 *
 *  ✔ Negative numbers: do it for all 32 bits, build the answer with
 *    ans |= 1 << b  (bit 31 rebuilds the sign automatically)
 *
 *  Bonus: the ones / twos state machine  (O(1) per element)
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        Each bit has a count 0, 1, 2 (then back to 0). Store it in two
 *        masks: "ones" = bits with count 1, "twos" = bits with count 2.
 *
 *          count:   0 ──x=1──► 1 ──x=1──► 2 ──x=1──► 0
 *          (twos,ones): 00       01          10         00
 *
 *        ones = (ones ^ x) & ~twos;   add x to ones, unless it's in twos
 *        twos = (twos ^ x) & ~ones;   add x to twos, unless it's in ones
 *
 *        x    ones   twos    note
 *        ──   ────   ────    ───────────────────────
 *        2     10     00     bit 1 seen once
 *        2     00     10     bit 1 seen twice
 *        3     01     00     bit 1 third time → reset; bit 0 once
 *        2     11     00     bit 1 once again
 *                            answer = ones = 11 = 3 ✔
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME         SPACE
 *   ───────────────────────────────  ───────────  ──────
 *   1. hash map counts               O(n)         O(n)
 *   2. count each bit mod 3          O(32 × n)    O(1)
 *   3. ones / twos masks             O(n)         O(1)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Hash map ->  value with count 1
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <unordered_map>
using namespace std;

int singleNumber(const vector<int>& a) {
    unordered_map<int, int> cnt;
    for (int x : a) cnt[x]++;
    for (auto& [v, c] : cnt) if (c == 1) return v;
    return 0;
}

int main() {

    cout << singleNumber({2, 2, 3, 2}) << " "
         << singleNumber({0, 1, 0, 1, 0, 1, 99}) << endl;      // 3 99

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Count each bit mod 3 (EXPECTED) ->  rebuild the answer bit by bit
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int singleNumber(const vector<int>& a) {
    unsigned ans = 0;
    for (int b = 0; b < 32; b++) {
        int cnt = 0;
        for (int x : a) cnt += (x >> b) & 1;
        if (cnt % 3) ans |= 1u << b;        // single number has bit b
    }
    return (int)ans;
}

int main() {

    cout << singleNumber({2, 2, 3, 2}) << endl;                 // 3
    cout << singleNumber({0, 1, 0, 1, 0, 1, 99}) << endl;       // 99
    cout << singleNumber({-2, -2, 1, 1, 1, -2, -4}) << endl;    // -4

    return 0;
}


/*
┌── Approach 3 ─────────────────────────────────────────────────────────────┐
│  ones / twos masks ->  every bit counts 0 → 1 → 2 → 0
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int singleNumber(const vector<int>& a) {
    int ones = 0, twos = 0;
    for (int x : a) {
        ones = (ones ^ x) & ~twos;
        twos = (twos ^ x) & ~ones;
    }
    return ones;
}

int main() {

    cout << singleNumber({2, 2, 3, 2}) << endl;                 // 3
    cout << singleNumber({0, 1, 0, 1, 0, 1, 99}) << endl;       // 99
    cout << singleNumber({-2, -2, 1, 1, 1, -2, -4}) << endl;    // -4

    return 0;
}
