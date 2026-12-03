/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║             16.  SPLIT ARRAY LARGEST SUM  (+ book allocation)             ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Minimize the maximum        Source : LeetCode 410
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Split the array into k NON-EMPTY contiguous parts so that the
 *    LARGEST part sum is as SMALL as possible. Return that value.
 *  ✔ Same problem: "allocate books (pages) to k students", "painter's
 *    partition"
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        nums = [7, 2, 5, 10, 8],  k = 2
 *
 *        [7 2 5] [10 8]   → sums 14, 18 → max 18   ✔ best
 *        [7 2 5 10] [8]   → sums 24, 8  → max 24
 *        [7] [2 5 10 8]   → max 25
 *
 *        Output : 18
 *
 *  How to identify  (WHY BINARY SEARCH?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "minimize the maximum" / "maximize the minimum"
 *    → almost always BINARY SEARCH ON THE ANSWER
 *  ✔ Reason  : guess a limit X for the largest part. Greedily fill
 *    parts while the sum stays <= X; count parts. If parts <= k, X is
 *    achievable. Bigger X → fewer parts (monotonic).
 *  ✔ Range   : lo = max element, hi = total sum
 *
 *        X = 18:  [7 2 5] (14) | next 10 → 24 > 18 → new part
 *                 [10 8] (18)                       → 2 parts ✔
 *        X = 17:  [7 2 5] | [10] | [8]              → 3 parts ✘
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME              SPACE
 *   ───────────────────────────────  ────────────────  ──────
 *   1. DP over (index, parts)        O(k × n²)         O(k × n)
 *   2. binary search on the answer   O(n log(sum))     O(1)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  DP ->  dp[j][i] = best max-sum for the first i items in j parts
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <climits>
#include <algorithm>
using namespace std;

int main() {

    vector<int> a = {7, 2, 5, 10, 8};
    int n = a.size(), k = 2;
    vector<long long> pre(n + 1, 0);
    for (int i = 0; i < n; i++) pre[i + 1] = pre[i] + a[i];
    vector<vector<long long>> dp(k + 1, vector<long long>(n + 1, LLONG_MAX));
    dp[0][0] = 0;
    for (int j = 1; j <= k; j++)
        for (int i = 1; i <= n; i++)
            for (int p = j - 1; p < i; p++)         // last part = p..i-1
                if (dp[j - 1][p] != LLONG_MAX)
                    dp[j][i] = min(dp[j][i],
                                   max(dp[j - 1][p], pre[i] - pre[p]));
    cout << dp[k][n] << endl;               // 18

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Binary search on the answer (BEST) ->  greedy count of parts
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <numeric>
#include <algorithm>
using namespace std;

int partsNeeded(const vector<int>& a, long long limit) {
    int parts = 1;
    long long sum = 0;
    for (int x : a) {
        if (sum + x > limit) { parts++; sum = 0; }
        sum += x;
    }
    return parts;
}

long long splitArray(const vector<int>& a, int k) {
    long long lo = *max_element(a.begin(), a.end());
    long long hi = accumulate(a.begin(), a.end(), 0LL);
    while (lo < hi) {
        long long mid = lo + (hi - lo) / 2;
        if (partsNeeded(a, mid) <= k) hi = mid;
        else lo = mid + 1;
    }
    return lo;
}

int main() {

    cout << splitArray({7, 2, 5, 10, 8}, 2) << endl;        // 18
    cout << splitArray({1, 2, 3, 4, 5}, 2) << endl;         // 9
    // books: pages [12, 34, 67, 90], 2 students
    cout << splitArray({12, 34, 67, 90}, 2) << endl;        // 113

    return 0;
}
