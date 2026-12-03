/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                09.  HOUSE ROBBER II  (houses in a circle)                 ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : 1D DP, split into two runs  Source : LeetCode 213
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Same as file 08, but the houses are in a CIRCLE: the first and the
 *    last house are neighbours.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        money = [2, 3, 2]   → 3       (can't take 2 and 2: neighbours)
 *        money = [1, 2, 3, 1] → 4      (1 + 3)
 *
 *                 [0]
 *              ╱       ╲
 *           [3]         [1]          house 0 and house 3 touch
 *              ╲       ╱
 *                 [2]
 *
 *  How to identify  (WHY DP?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : house robber + "circle / first and last adjacent"
 *  ✔ Reason  : in any answer, house 0 and house n-1 are NOT both
 *    robbed. So the answer is the better of two straight lines:
 *        case A: houses 0 .. n-2   (last house excluded)
 *        case B: houses 1 .. n-1   (first house excluded)
 *    Each case is the normal House Robber (file 08).
 *
 *        [1, 2, 3, 1]
 *        case A: [1, 2, 3]  → 1 + 3 = 4
 *        case B: [2, 3, 1]  → 2 + 1 = 3 or 3 → 3
 *        answer = max(4, 3) = 4 ✔
 *
 *  ⚠ n == 1 → answer is money[0] (both cases would be empty)
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME        SPACE
 *   ───────────────────────────────  ──────────  ──────
 *   1. memo on both ranges           O(n)        O(n)
 *   2. two linear runs, 2 variables  O(n)        O(1)
 */


/*
┌── Version 2 (memo) ───────────────────────────────────────────────────────┐
│  Memoization ->  same f(i) as file 08, run on two ranges
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

vector<int> a;
vector<int> memo;
int lo;                                     // first index of the range

int f(int i) {
    if (i < lo) return 0;
    if (memo[i] != -1) return memo[i];
    return memo[i] = max(f(i - 1), f(i - 2) + a[i]);
}

int robCircle(const vector<int>& v) {
    a = v;
    int n = a.size();
    if (n == 1) return a[0];
    memo.assign(n, -1); lo = 0;
    int caseA = f(n - 2);                   // 0 .. n-2
    memo.assign(n, -1); lo = 1;
    int caseB = f(n - 1);                   // 1 .. n-1
    return max(caseA, caseB);
}

int main() {

    cout << robCircle({2, 3, 2}) << " " << robCircle({1, 2, 3, 1})
         << endl;                           // 3 4

    return 0;
}


/*
┌── Version 4 (space optimized) ────────────────────────────────────────────┐
│  Two linear runs (BEST) ->  robLine(l, r) with 2 variables
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int robLine(const vector<int>& a, int l, int r) {
    int prev2 = 0, prev1 = 0;
    for (int i = l; i <= r; i++) {
        int cur = max(prev1, prev2 + a[i]);
        prev2 = prev1;
        prev1 = cur;
    }
    return prev1;
}

int robCircle(const vector<int>& a) {
    int n = a.size();
    if (n == 1) return a[0];
    return max(robLine(a, 0, n - 2), robLine(a, 1, n - 1));
}

int main() {

    cout << robCircle({2, 3, 2}) << endl;           // 3
    cout << robCircle({1, 2, 3, 1}) << endl;        // 4
    cout << robCircle({1, 2, 3}) << endl;           // 3
    cout << robCircle({5}) << endl;                 // 5

    return 0;
}
