/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║             HOW TO SOLVE ANY DP PROBLEM  —  THE 5-STEP RECIPE             ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  The recipe
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *   STEP 1  STATE      What does dp[...] MEAN? Write it in one sentence.
 *                      "dp[i] = max money robbing houses 0..i"
 *   STEP 2  CHOICES    At this state, what decisions can I make?
 *                      "rob house i, or skip it"
 *   STEP 3  RECURRENCE Write dp[state] using smaller states, one term
 *                      per choice, combined with min / max / + / OR.
 *                      "dp[i] = max(dp[i-1], dp[i-2] + money[i])"
 *   STEP 4  BASE CASE  The smallest states, answered directly.
 *                      "dp[0] = money[0], dp[1] = max(m0, m1)"
 *   STEP 5  ORDER +    Fill so every state is ready before it is used.
 *           ANSWER     Where is the final answer? "dp[n-1]"
 *
 *  ✔ STEP 1 is the hard part. Good questions to find the state:
 *        "What changes between subproblems?"   → index i, capacity w,
 *                                                two indexes i and j,
 *                                                a flag (holding?)
 *        "What do I need to know to decide?"   → that is the state
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  FULL WALKTHROUGH  —  HOUSE ROBBER  [2, 7, 9, 3, 1]                  ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Can't rob two NEIGHBOURING houses. Max money?
 *
 *   STEP 1  dp[i] = best money using houses 0..i
 *   STEP 2  at house i:  ROB it  (then house i-1 is not allowed)
 *                        SKIP it (then best of 0..i-1)
 *   STEP 3  dp[i] = max( dp[i-1],            ◄ skip
 *                        dp[i-2] + a[i] )    ◄ rob
 *   STEP 4  dp[0] = 2,  dp[1] = max(2, 7) = 7
 *   STEP 5  left → right, answer dp[4]
 *
 *        house :    0     1     2     3     4
 *        money :    2     7     9     3     1
 *        ───────────────────────────────────────────────
 *        dp[0] = 2
 *        dp[1] = max(2, 7)                   = 7
 *        dp[2] = max(dp1=7,  dp0 + 9 = 11)   = 11
 *        dp[3] = max(dp2=11, dp1 + 3 = 10)   = 11
 *        dp[4] = max(dp3=11, dp2 + 1 = 12)   = 12  ✔
 *
 *        dp    :    2     7    11    11    12
 *                   ▲           ▲           ▲
 *                 robbed      robbed      robbed   → 2 + 9 + 1 = 12
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  FROM RECURSION TO TABLE  (always the same moves)                    ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   RECURSION                         TABLE
 *   ────────────────────────────────  ────────────────────────────────
 *   f(i) parameters                   dp array dimensions
 *   base case `if (i < 0) return 0`   dp[...] initial values
 *   f(i-1), f(i-2) calls              dp[i-1], dp[i-2] reads
 *   recursion goes from n DOWN        loop goes from 0 UP
 *   return f(n-1)                     answer = dp[n-1]
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  STATE SIZE → COMPLEXITY                                             ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ TIME  = (number of states) × (choices per state)
 *  ✔ SPACE = number of states (then optimize)
 *
 *   STATE                 STATES     CHOICES   TIME
 *   ────────────────────  ─────────  ────────  ───────────
 *   dp[i]                 n          2         O(n)
 *   dp[i] (LIS)           n          n         O(n²)
 *   dp[i][w] (knapsack)   n × W      2         O(n W)
 *   dp[i][j] (LCS)        n × m      3         O(n m)
 *   dp[i][j] (intervals)  n²         n         O(n³)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   4)  DEBUG TIP                                                           ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Print the dp table for a tiny input and check 2-3 cells by hand.
 *    95% of DP bugs are: wrong base case, wrong loop order, or an
 *    index off by one.
 */


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  The recipe in code ->  house robber, all 4 versions in one file
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

vector<int> a = {2, 7, 9, 3, 1};
vector<int> memo;

int rec(int i) {                            // 1) recursion
    if (i < 0) return 0;
    return max(rec(i - 1), rec(i - 2) + a[i]);
}

int mem(int i) {                            // 2) memoization
    if (i < 0) return 0;
    if (memo[i] != -1) return memo[i];
    return memo[i] = max(mem(i - 1), mem(i - 2) + a[i]);
}

int main() {

    int n = a.size();
    cout << rec(n - 1) << endl;             // 12

    memo.assign(n, -1);
    cout << mem(n - 1) << endl;             // 12

    vector<int> dp(n);                      // 3) tabulation
    dp[0] = a[0];
    dp[1] = max(a[0], a[1]);
    for (int i = 2; i < n; i++) dp[i] = max(dp[i - 1], dp[i - 2] + a[i]);
    cout << dp[n - 1] << endl;              // 12

    int p2 = 0, p1 = 0;                     // 4) space optimized
    for (int x : a) {
        int cur = max(p1, p2 + x);
        p2 = p1;
        p1 = cur;
    }
    cout << p1 << endl;                     // 12

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Print the table ->  the best debugging habit for DP
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {

    vector<int> a = {2, 7, 9, 3, 1};
    int n = a.size();
    vector<int> dp(n);
    dp[0] = a[0];
    dp[1] = max(a[0], a[1]);
    for (int i = 2; i < n; i++) dp[i] = max(dp[i - 1], dp[i - 2] + a[i]);

    cout << "i    : ";
    for (int i = 0; i < n; i++) cout << i << "\t";
    cout << endl << "a[i] : ";
    for (int x : a) cout << x << "\t";
    cout << endl << "dp[i]: ";
    for (int x : dp) cout << x << "\t";
    cout << endl;
    // i    : 0 1 2 3 4
    // a[i] : 2 7 9 3 1
    // dp[i]: 2 7 11 11 12

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Recover the choices ->  walk back through dp to see WHICH houses
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {

    vector<int> a = {2, 7, 9, 3, 1};
    int n = a.size();
    vector<int> dp(n);
    dp[0] = a[0];
    dp[1] = max(a[0], a[1]);
    for (int i = 2; i < n; i++) dp[i] = max(dp[i - 1], dp[i - 2] + a[i]);

    vector<int> picked;
    for (int i = n - 1; i >= 0; ) {
        int skip = (i >= 1) ? dp[i - 1] : 0;
        if (dp[i] == skip) i--;             // house i was skipped
        else { picked.push_back(i); i -= 2; }   // robbed → jump over
    }
    for (int i = picked.size() - 1; i >= 0; i--) cout << picked[i] << " ";
    cout << endl;                           // 0 2 4

    return 0;
}
