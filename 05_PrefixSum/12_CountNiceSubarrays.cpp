/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                    12.  COUNT NUMBER OF NICE SUBARRAYS                    ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : odd → 1, even → 0, count subarrays with sum k  LC 1248
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ A subarray is "nice" if it has exactly k ODD numbers. Count them.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        [1, 1, 2, 1, 1],  k = 3              → 2
 *        [2, 4, 6],        k = 1              → 0
 *        [2,2,2,1,2,2,1,2,2,2],  k = 2        → 16
 *
 *  How to identify  (WHY PREFIX COUNT?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "exactly k items with property X" in a subarray
 *  ✔ Reason  : replace each number by 1 (odd) or 0 (even). Now it is
 *    "count subarrays with sum == k" → prefix + count map (file 04).
 *    P only counts odds so far, so an array of size n + 1 works.
 *
 *        a        :   1  1  2  1  1          k = 3
 *        odd?     :   1  1  0  1  1
 *        P        : 0 1  2  2  3  4
 *
 *        j  P   need P-3   cnt[need] before   total
 *        ─  ─   ────────   ────────────────   ─────
 *        3  3      0             1              1     [1,1,2,1]
 *        4  4      1             1              2     [1,2,1,1]
 *
 *  ✔ Another way: atMost(k) - atMost(k - 1) with a sliding window
 *    (03_SlidingWindow/14 trick)
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME      SPACE
 *   ───────────────────────────────  ────────  ──────
 *   1. every subarray                O(n²)     O(1)
 *   2. prefix count of odds (best)   O(n)      O(n)
 *   3. atMost(k) - atMost(k-1)       O(n)      O(1)
 */


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Prefix count of odds (BEST)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int numberOfSubarrays(const vector<int>& a, int k) {
    int n = a.size();
    vector<int> cnt(n + 1, 0);
    cnt[0] = 1;
    int P = 0, total = 0;
    for (int x : a) {
        P += x % 2 != 0;
        if (P >= k) total += cnt[P - k];
        cnt[P]++;
    }
    return total;
}

int main() {

    cout << numberOfSubarrays({1, 1, 2, 1, 1}, 3) << " "
         << numberOfSubarrays({2, 4, 6}, 1) << " "
         << numberOfSubarrays({2, 2, 2, 1, 2, 2, 1, 2, 2, 2}, 2) << endl;
    // 2 0 16

    return 0;
}


/*
┌── Approach 3 ─────────────────────────────────────────────────────────────┐
│  atMost(k) - atMost(k - 1) ->  sliding window, O(1) space
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int atMost(const vector<int>& a, int k) {
    if (k < 0) return 0;
    int l = 0, odd = 0, total = 0;
    for (int r = 0; r < (int)a.size(); r++) {
        odd += a[r] % 2 != 0;
        while (odd > k) odd -= a[l++] % 2 != 0;
        total += r - l + 1;                 // windows ending at r
    }
    return total;
}

int main() {

    vector<int> a = {2, 2, 2, 1, 2, 2, 1, 2, 2, 2};
    cout << atMost(a, 2) - atMost(a, 1) << endl;    // 16

    return 0;
}
