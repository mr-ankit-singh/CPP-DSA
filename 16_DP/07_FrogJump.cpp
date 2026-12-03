/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                     07.  FROG JUMP  (minimum energy)                      ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : 1D DP (min cost)            Source : AtCoder DP-A / GFG
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Stones with heights h[0..n-1]. The frog starts on stone 0 and
 *    jumps to stone i+1 or i+2. A jump costs |h[i] - h[j]|. Minimum
 *    total cost to reach the LAST stone?
 *  ✔ Follow-up: jumps of up to k stones
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        h = [10, 30, 40, 20]
 *
 *        height
 *          40 │          ●
 *          30 │      ●
 *          20 │              ●
 *          10 │  ●
 *             └──────────────────
 *                0   1   2   3
 *
 *        0 → 1 → 3 :  |10-30| + |30-20| = 20 + 10 = 30   ✔ best
 *        0 → 2 → 3 :  |10-40| + |40-20| = 30 + 20 = 50
 *        0 → 1 → 2 → 3: 20 + 10 + 20 = 50
 *
 *  How to identify  (WHY DP?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "minimum cost" + a sequence of choices (1 or 2 jumps)
 *  ✔ Why not greedy (always take the cheaper next jump)? A cheap jump
 *    now can force an expensive jump later.
 *  ✔ The last jump onto stone i came from i-1 or i-2 → try both.
 *
 *  STATE + RECURRENCE
 *  ────────────────────────────────────────────────────────────────────────────
 *        dp[i] = minimum cost to reach stone i
 *        dp[i] = min( dp[i-1] + |h[i] - h[i-1]|,
 *                     dp[i-2] + |h[i] - h[i-2]| )
 *        base  : dp[0] = 0
 *        answer: dp[n-1]
 *
 *  Table filled step by step
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        i  h   from i-1               from i-2               dp[i]
 *        ─  ──  ─────────────────────  ─────────────────────  ─────
 *        0  10  -                      -                        0
 *        1  30  0 + |30-10| = 20       -                       20
 *        2  40  20 + |40-30| = 30      0 + |40-10| = 30        30
 *        3  20  30 + |20-40| = 50      20 + |20-30| = 30       30 ✔
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME        SPACE
 *   ───────────────────────────────  ──────────  ──────
 *   1. recursion                     O(2^n)      O(n)
 *   2. memoization                   O(n)        O(n)
 *   3. tabulation                    O(n)        O(n)
 *   4. two variables                 O(n)        O(1)
 *   k jumps: tabulation              O(n × k)    O(n)
 */


/*
┌── Version 1 ──────────────────────────────────────────────────────────────┐
│  Recursion ->  f(i) = min(f(i-1) + jump, f(i-2) + jump)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <cstdlib>
#include <algorithm>
using namespace std;

vector<int> h = {10, 30, 40, 20};

int f(int i) {
    if (i == 0) return 0;
    int one = f(i - 1) + abs(h[i] - h[i - 1]);
    int two = (i > 1) ? f(i - 2) + abs(h[i] - h[i - 2]) : 1e9;
    return min(one, two);
}

int main() {

    cout << f(h.size() - 1) << endl;        // 30

    return 0;
}


/*
┌── Version 2 ──────────────────────────────────────────────────────────────┐
│  Memoization ->  memo[i]
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <cstdlib>
#include <algorithm>
using namespace std;

vector<int> h = {30, 10, 60, 10, 60, 50};
vector<int> memo;

int f(int i) {
    if (i == 0) return 0;
    if (memo[i] != -1) return memo[i];
    int one = f(i - 1) + abs(h[i] - h[i - 1]);
    int two = (i > 1) ? f(i - 2) + abs(h[i] - h[i - 2]) : 1e9;
    return memo[i] = min(one, two);
}

int main() {

    memo.assign(h.size(), -1);
    cout << f(h.size() - 1) << endl;        // 40

    return 0;
}


/*
┌── Version 3 ──────────────────────────────────────────────────────────────┐
│  Tabulation ->  dp[0] = 0, fill left to right
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <cstdlib>
#include <algorithm>
using namespace std;

int main() {

    vector<int> h = {10, 30, 40, 20};
    int n = h.size();
    vector<int> dp(n, 0);
    for (int i = 1; i < n; i++) {
        dp[i] = dp[i - 1] + abs(h[i] - h[i - 1]);
        if (i > 1) dp[i] = min(dp[i], dp[i - 2] + abs(h[i] - h[i - 2]));
    }
    for (int x : dp) cout << x << " ";      // 0 20 30 30
    cout << endl;

    return 0;
}


/*
┌── Version 4 ──────────────────────────────────────────────────────────────┐
│  Space optimized ->  prev1 (dp[i-1]), prev2 (dp[i-2])
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <cstdlib>
#include <algorithm>
using namespace std;

int main() {

    vector<int> h = {30, 10, 60, 10, 60, 50};
    int prev2 = 0, prev1 = 0;
    for (int i = 1; i < (int)h.size(); i++) {
        int cur = prev1 + abs(h[i] - h[i - 1]);
        if (i > 1) cur = min(cur, prev2 + abs(h[i] - h[i - 2]));
        prev2 = prev1;
        prev1 = cur;
    }
    cout << prev1 << endl;                  // 40

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Follow-up: up to k stones per jump ->  dp[i] = min over j = 1..k
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <cstdlib>
#include <climits>
#include <algorithm>
using namespace std;

int main() {

    vector<int> h = {10, 30, 40, 50, 20};
    int k = 3, n = h.size();
    vector<int> dp(n, INT_MAX);
    dp[0] = 0;
    for (int i = 1; i < n; i++)
        for (int j = 1; j <= k && i - j >= 0; j++)
            dp[i] = min(dp[i], dp[i - j] + abs(h[i] - h[i - j]));
    cout << dp[n - 1] << endl;              // 30  (0 → 1 → 4)

    return 0;
}
