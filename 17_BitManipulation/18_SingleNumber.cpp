/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                           18.  ★ SINGLE NUMBER                            ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : XOR cancels pairs  Source : LeetCode 136
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Every element appears TWICE except one. Find it.
 *    Must be O(n) time and O(1) extra space.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        nums = [4, 1, 2, 1, 2]   → 4
 *        nums = [2, 2, 1]         → 1
 *
 *  How to identify  (WHY XOR?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "appears twice except one" + "O(1) space"
 *  ✔ Reason  : a ^ a = 0 and a ^ 0 = a, order doesn't matter
 *        → XOR of everything = pairs vanish, the single one stays
 *
 *        4 ^ 1 ^ 2 ^ 1 ^ 2  =  4 ^ (1 ^ 1) ^ (2 ^ 2)  =  4 ^ 0 ^ 0  =  4
 *
 *  Bit view  (each column: odd number of 1s → 1)
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        num    bit 2  bit 1  bit 0
 *        ───    ─────  ─────  ─────
 *         4       1      0      0
 *         1       0      0      1
 *         2       0      1      0
 *         1       0      0      1
 *         2       0      1      0
 *        ──────────────────────────
 *        count    1      2      2
 *        odd?     1      0      0     → 100 = 4 ✔
 *
 *  Running XOR
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        step   num   x (binary)   x
 *        ────   ───   ──────────   ─
 *        start   -    000          0
 *        1       4    100          4
 *        2       1    101          5
 *        3       2    111          7
 *        4       1    110          6     the 1 cancelled
 *        5       2    100          4     the 2 cancelled ✔
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME         SPACE
 *   ───────────────────────────────  ───────────  ──────
 *   1. hash map counts               O(n)         O(n)
 *   2. sort, check neighbours        O(n log n)   O(1)
 *   3. XOR everything  (best)        O(n)         O(1)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Hash map ->  count, return the one with count 1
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
    return -1;
}

int main() {

    cout << singleNumber({4, 1, 2, 1, 2}) << " " << singleNumber({2, 2, 1})
         << endl;                           // 4 1

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Sort ->  pairs sit side by side, the single breaks the pattern
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int singleNumber(vector<int> a) {
    sort(a.begin(), a.end());               // [1 1 2 2 4]
    for (int i = 0; i + 1 < (int)a.size(); i += 2)
        if (a[i] != a[i + 1]) return a[i];
    return a.back();
}

int main() {

    cout << singleNumber({4, 1, 2, 1, 2}) << " " << singleNumber({2, 2, 1})
         << endl;                           // 4 1

    return 0;
}


/*
┌── Approach 3 ─────────────────────────────────────────────────────────────┐
│  XOR (BEST) ->  O(n) time, O(1) space
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int singleNumber(const vector<int>& a) {
    int x = 0;
    for (int v : a) x ^= v;
    return x;
}

int main() {

    cout << singleNumber({4, 1, 2, 1, 2}) << endl;      // 4
    cout << singleNumber({2, 2, 1}) << endl;            // 1
    cout << singleNumber({-3, 7, 7}) << endl;           // -3

    return 0;
}
