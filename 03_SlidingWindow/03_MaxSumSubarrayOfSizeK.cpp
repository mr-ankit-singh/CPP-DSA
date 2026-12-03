/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                    03.  MAXIMUM SUM SUBARRAY OF SIZE K                    ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Fixed window                Source : GFG "Max sum k"
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Return the maximum sum of any contiguous subarray of size k
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        a = [100, 200, 300, 400],  k = 2      → 700  (300 + 400)
 *
 *        [100  200] 300  400       300
 *         100 [200  300] 400       500
 *         100  200 [300  400]      700  ◄ max
 *
 *  How to identify  (WHY SLIDING WINDOW?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "subarray of size k", contiguous
 *  ✔ Reason  : two neighbouring windows share k-1 elements. Recomputing
 *    them is wasted work. Slide: new sum = old sum + entering - leaving.
 *
 *        window sum moves:  300 ─(+300 -100)→ 500 ─(+400 -200)→ 700
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME        SPACE
 *   ───────────────────────────────  ──────────  ──────
 *   1. sum every window from scratch O(n × k)    O(1)
 *   2. prefix sums                   O(n)        O(n)
 *   3. sliding window  (best)        O(n)        O(1)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Brute force ->  for every start, add k elements
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {

    vector<int> a = {100, 200, 300, 400};
    int k = 2, best = 0;
    for (int i = 0; i + k <= (int)a.size(); i++) {
        int s = 0;
        for (int j = i; j < i + k; j++) s += a[j];
        best = max(best, s);
    }
    cout << best << endl;                   // 700

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Prefix sums ->  window sum = pre[i+k] - pre[i]
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {

    vector<int> a = {100, 200, 300, 400};
    int k = 2, n = a.size(), best = 0;
    vector<int> pre(n + 1, 0);
    for (int i = 0; i < n; i++) pre[i + 1] = pre[i] + a[i];
    for (int i = 0; i + k <= n; i++) best = max(best, pre[i + k] - pre[i]);
    cout << best << endl;                   // 700

    return 0;
}


/*
┌── Approach 3 ─────────────────────────────────────────────────────────────┐
│  Sliding window (BEST) ->  add a[r], remove a[r-k]
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <climits>
#include <algorithm>
using namespace std;

long long maxSumK(const vector<int>& a, int k) {
    long long sum = 0, best = LLONG_MIN;
    for (int r = 0; r < (int)a.size(); r++) {
        sum += a[r];
        if (r >= k) sum -= a[r - k];
        if (r >= k - 1) best = max(best, sum);
    }
    return best;
}

int main() {

    cout << maxSumK({100, 200, 300, 400}, 2) << endl;           // 700
    cout << maxSumK({1, 4, 2, 10, 23, 3, 1, 0, 20}, 4) << endl; // 39
    cout << maxSumK({-5, -2, -9}, 1) << endl;                   // -2

    return 0;
}
