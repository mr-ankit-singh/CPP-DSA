/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                       04.  ★ PREFIX SUM + HASH MAP                        ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  The key equation
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ A subarray a[i..j] has sum k  ⟺  P[j+1] - P[i] = k
 *                                  ⟺  P[i] = P[j+1] - k
 *  ✔ So while walking left to right with the running sum P, ask:
 *    "how many EARLIER prefixes equal P - k?" → a hash map of counts
 *
 *        a = [1, 2, 1, 2, 1],  k = 3
 *
 *        j  a[j]  P (after)  need P-3   map before          found  total
 *        ─  ────  ─────────  ────────   ─────────────────   ─────  ─────
 *        0   1       1         -2       {0:1}                 0      0
 *        1   2       3          0       {0:1,1:1}             1      1
 *        2   1       4          1       {0:1,1:1,3:1}         1      2
 *        3   2       6          3       {..,4:1}              1      3
 *        4   1       7          4       {..,6:1}              1      4
 *
 *        4 subarrays: [1,2] [2,1] [1,2] [2,1] ✔
 *
 *  ✔ map starts with {0: 1}: the EMPTY prefix, so subarrays that
 *    start at index 0 are counted
 *  ✔ Works with NEGATIVE numbers (sliding window does not!)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   THE FOUR VARIANTS                                                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   QUESTION                        STORE IN THE MAP     LOOK UP
 *   ──────────────────────────────  ───────────────────  ───────────────
 *   COUNT subarrays sum == k        count of each P      cnt[P - k]
 *   LONGEST subarray sum == k       FIRST index of P     j - first[P-k]
 *   sum divisible by k              count of P mod k     cnt[P mod k]
 *   equal 0s and 1s (or ±1 tricks)  turn 0 into -1,      sum == 0 →
 *                                   then "sum == 0"      first[P]
 *
 *  Why "P mod k"?
 *  ────────────────────────────────────────────────────────────────────────────
 *        (P[j+1] - P[i]) divisible by k  ⟺  P[j+1] ≡ P[i]  (mod k)
 *        → count earlier prefixes with the SAME remainder
 *        ⚠ in C++ -7 % 5 = -2 → fix with ((P % k) + k) % k
 *
 *  Why FIRST index for "longest"?
 *  ────────────────────────────────────────────────────────────────────────────
 *        for a fixed end j, the longest subarray starts at the
 *        EARLIEST i with the needed prefix → store an index only the
 *        first time a prefix value appears, never overwrite it
 */


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Count subarrays with sum k (works with negatives)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <unordered_map>
using namespace std;

int countSumK(const vector<int>& a, int k) {
    unordered_map<long long, int> cnt;
    cnt[0] = 1;                             // empty prefix
    long long P = 0;
    int total = 0;
    for (int x : a) {
        P += x;
        if (cnt.count(P - k)) total += cnt[P - k];
        cnt[P]++;
    }
    return total;
}

int main() {

    cout << countSumK({1, 2, 1, 2, 1}, 3) << " " << countSumK({1, -1, 0}, 0)
         << endl;                           // 4 3

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Longest subarray with sum k ->  remember FIRST index of each prefix
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <unordered_map>
#include <algorithm>
using namespace std;

int longestSumK(const vector<int>& a, int k) {
    unordered_map<long long, int> first;
    first[0] = -1;                          // prefix before index 0
    long long P = 0;
    int best = 0;
    for (int j = 0; j < (int)a.size(); j++) {
        P += a[j];
        if (first.count(P - k)) best = max(best, j - first[P - k]);
        if (!first.count(P)) first[P] = j;  // keep the earliest only
    }
    return best;
}

int main() {

    cout << longestSumK({1, -1, 5, -2, 3}, 3) << " "
         << longestSumK({-2, -1, 2, 1}, 1) << endl;    // 4 2

    return 0;
}
