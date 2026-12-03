/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                    09.  ★ SUBARRAY SUMS DIVISIBLE BY K                    ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : count equal prefix remainders  Source : LeetCode 974
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Count non-empty subarrays whose sum is divisible by k
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        nums = [4, 5, 0, -2, -3, 1],  k = 5   → 7
 *        [4,5,0,-2,-3,1] [5] [5,0] [5,0,-2,-3] [0] [0,-2,-3] [-2,-3]
 *
 *  How to identify  (WHY REMAINDERS?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "sum divisible by k / multiple of k"
 *  ✔ Reason  : sum(i..j) = P[j+1] - P[i] is divisible by k
 *               ⟺ P[j+1] and P[i] have the SAME remainder mod k.
 *    Count, for each remainder, how many prefixes had it before.
 *    (Fix negative remainders: ((P % k) + k) % k)
 *
 *        j  a[j]   P   P mod 5   cnt[r] before   add   total
 *        ─  ────  ──   ───────   ─────────────   ───   ─────
 *        -    -    0      0      (start {0:1})
 *        0    4    4      4          0            0      0
 *        1    5    9      4          1            1      1
 *        2    0    9      4          2            2      3
 *        3   -2    7      2          0            0      3
 *        4   -3    4      4          3            3      6
 *        5    1    5      0          1            1      7  ✔
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME      SPACE
 *   ───────────────────────────────  ────────  ──────
 *   1. every subarray, running sum   O(n²)     O(1)
 *   2. remainder counts  (best)      O(n)      O(k)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Brute force ->  all subarrays
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int subarraysDivByK(const vector<int>& a, int k) {
    int cnt = 0;
    for (int i = 0; i < (int)a.size(); i++) {
        int s = 0;
        for (int j = i; j < (int)a.size(); j++) {
            s += a[j];
            if (s % k == 0) cnt++;
        }
    }
    return cnt;
}

int main() {

    cout << subarraysDivByK({4, 5, 0, -2, -3, 1}, 5) << " "
         << subarraysDivByK({5}, 9) << endl;           // 7 0

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Remainder counts (BEST) ->  equal remainders form valid pairs
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int subarraysDivByK(const vector<int>& a, int k) {
    vector<int> cnt(k, 0);
    cnt[0] = 1;                             // empty prefix
    int P = 0, total = 0;
    for (int x : a) {
        P = ((P + x) % k + k) % k;          // keep it in 0..k-1
        total += cnt[P];
        cnt[P]++;
    }
    return total;
}

int main() {

    cout << subarraysDivByK({4, 5, 0, -2, -3, 1}, 5) << " "
         << subarraysDivByK({5}, 9) << " "
         << subarraysDivByK({-1, 2, 9}, 2) << endl;    // 7 0 2

    return 0;
}
