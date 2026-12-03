/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                 05.  HOW TO IDENTIFY A PREFIX SUM PROBLEM                 ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Signals  →  tool
 *  ────────────────────────────────────────────────────────────────────────────
 *   SIGNAL IN THE QUESTION                       TOOL
 *   ───────────────────────────────────────────  ──────────────────────
 *   many "sum of range l..r" queries             1D prefix
 *   many rectangle-sum queries                   2D prefix
 *   "left sum vs right sum", pivot / balance     total - prefix
 *   many "add v to range l..r", read at end      difference array
 *   "count subarrays with sum = k"               prefix + count map
 *   "longest subarray with sum = k"              prefix + first index
 *   sum divisible by k / multiple of k           prefix mod k + map
 *   equal number of 0s and 1s / a and b          map 0 → -1, sum 0
 *   "more X than Y" (longest)                    +1 / -1, prefix > 0
 *   remove from both ENDS to reach x             longest middle with
 *                                                sum = total - x
 *   count submatrices with sum target            fix 2 rows + 1D map
 *   product of last k numbers                    prefix product
 *   XOR of a range / subarrays with XOR k        prefix XOR (+ map)
 *
 *
 *  Sliding window or prefix + map?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ All numbers >= 0 and "at most / at least k" → sliding window is
 *    simpler (sum only grows when the window grows)
 *  ✔ Negatives allowed, or "exactly k", or divisibility → prefix +
 *    hash map
 *
 *        a = [1, -1, 1], k = 1:  a window can't decide when to shrink
 *        (adding -1 makes the sum SMALLER) → prefix + map
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   TEMPLATES                                                               ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   NEED                         CODE
 *   ───────────────────────────  ──────────────────────────────────
 *   build 1D                     P[i+1] = P[i] + a[i]
 *   range sum                    P[r+1] - P[l]
 *   build 2D                     P[i][j] = a + P[i-1][j] + P[i][j-1]
 *                                          - P[i-1][j-1]
 *   range add                    D[l] += v; D[r+1] -= v;
 *   count sum k                  cnt[0]=1; P+=x; ans+=cnt[P-k]; cnt[P]++
 *   longest sum k                first[0]=-1; if !seen first[P]=j
 *   mod k                        r = ((P % k) + k) % k
 */


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Sliding window fails with negatives, prefix + map works
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <unordered_map>
using namespace std;

int main() {

    vector<int> a = {1, -1, 1};
    int k = 1;
    unordered_map<int, int> cnt{{0, 1}};
    int P = 0, total = 0;
    for (int x : a) {
        P += x;
        total += cnt[P - k];
        cnt[P]++;
    }
    cout << total << endl;                  // 3   ([1], [1,-1,1], [1])

    return 0;
}
