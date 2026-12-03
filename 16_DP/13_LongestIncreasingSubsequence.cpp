/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                 13.  LONGEST INCREASING SUBSEQUENCE (LIS)                 ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : 1D DP, look at every j < i  Source : LeetCode 300
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Return the length of the longest STRICTLY increasing subsequence
 *    (elements in order, gaps allowed)
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        nums = [10, 9, 2, 5, 3, 7, 101, 18]
 *                       ▲     ▲  ▲   ▲
 *        LIS: 2, 3, 7, 101  (or 2, 5, 7, 18 ...)   → length 4
 *
 *  How to identify  (WHY DP?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "longest subsequence" (not contiguous) with an order
 *    rule
 *  ✔ Think about the subsequence that ENDS at index i. Its previous
 *    element is some j < i with nums[j] < nums[i]. So the best ending
 *    at i = 1 + best ending at the best such j. Each "best ending at j"
 *    is used by many later i → overlapping → DP.
 *
 *  STATE + RECURRENCE
 *  ────────────────────────────────────────────────────────────────────────────
 *        dp[i]  = length of the LIS that ENDS exactly at index i
 *        dp[i]  = 1 + max( dp[j] )  over j < i with nums[j] < nums[i]
 *                 (1 if there is no such j)
 *        answer = max of all dp[i]   (the LIS can end anywhere)
 *
 *  Table filled step by step
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        i      :   0    1    2    3    4    5    6    7
 *        nums   :  10    9    2    5    3    7  101   18
 *        ───────────────────────────────────────────────────
 *        dp[0] = 1
 *        dp[1] = 1          (10 > 9, nothing smaller before)
 *        dp[2] = 1
 *        dp[3] = dp[2]+1 = 2           (2 < 5)
 *        dp[4] = dp[2]+1 = 2           (2 < 3)
 *        dp[5] = max(dp3, dp4)+1 = 3   (5 < 7, 3 < 7)
 *        dp[6] = dp[5]+1 = 4           (7 < 101)
 *        dp[7] = dp[5]+1 = 4           (7 < 18)
 *        dp     :   1    1    1    2    2    3    4    4     max = 4 ✔
 *
 *  O(n log n) idea: "tails" array + binary search
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        tails[k] = smallest possible LAST value of an increasing
 *                   subsequence of length k + 1
 *
 *        x     tails after               action
 *        ───   ───────────────────────   ─────────────────────
 *        10    [10]                      append
 *        9     [9]                       replace 10 (smaller end)
 *        2     [2]                       replace 9
 *        5     [2, 5]                    append
 *        3     [2, 3]                    replace 5
 *        7     [2, 3, 7]                 append
 *        101   [2, 3, 7, 101]            append
 *        18    [2, 3, 7, 18]             replace 101
 *        length = 4 ✔  (tails is NOT the LIS itself, only its length)
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME          SPACE
 *   ───────────────────────────────  ────────────  ──────
 *   1. recursion (index, prev)       O(2^n)        O(n)
 *   2. memoization (index, prev)     O(n²)         O(n²)
 *   3. tabulation dp[i]              O(n²)         O(n)
 *   4. tails + binary search (best)  O(n log n)    O(n)
 */


/*
┌── Version 1 ──────────────────────────────────────────────────────────────┐
│  Recursion ->  f(i, prev): take nums[i] if bigger than prev, or skip
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

vector<int> a = {10, 9, 2, 5, 3, 7, 101, 18};

int f(int i, int prev) {                    // prev = index of last taken
    if (i == (int)a.size()) return 0;
    int skip = f(i + 1, prev);
    int take = 0;
    if (prev == -1 || a[i] > a[prev]) take = 1 + f(i + 1, i);
    return max(skip, take);
}

int main() {

    cout << f(0, -1) << endl;               // 4

    return 0;
}


/*
┌── Version 2 ──────────────────────────────────────────────────────────────┐
│  Memoization ->  memo[i][prev + 1]  (prev = -1 shifted to 0)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

vector<int> a = {0, 1, 0, 3, 2, 3};
vector<vector<int>> memo;

int f(int i, int prev) {
    if (i == (int)a.size()) return 0;
    int& m = memo[i][prev + 1];
    if (m != -1) return m;
    int best = f(i + 1, prev);
    if (prev == -1 || a[i] > a[prev]) best = max(best, 1 + f(i + 1, i));
    return m = best;
}

int main() {

    int n = a.size();
    memo.assign(n, vector<int>(n + 1, -1));
    cout << f(0, -1) << endl;               // 4

    return 0;
}


/*
┌── Version 3 ──────────────────────────────────────────────────────────────┐
│  Tabulation ->  dp[i] = 1 + max dp[j] (j < i, a[j] < a[i])
│  ✔ Also rebuild one LIS using a parent[] array
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {

    vector<int> a = {10, 9, 2, 5, 3, 7, 101, 18};
    int n = a.size();
    vector<int> dp(n, 1), parent(n, -1);
    for (int i = 0; i < n; i++)
        for (int j = 0; j < i; j++)
            if (a[j] < a[i] && dp[j] + 1 > dp[i]) {
                dp[i] = dp[j] + 1;
                parent[i] = j;
            }
    int end = max_element(dp.begin(), dp.end()) - dp.begin();
    cout << "length " << dp[end] << endl;   // length 4

    vector<int> lis;
    for (int i = end; i != -1; i = parent[i]) lis.push_back(a[i]);
    reverse(lis.begin(), lis.end());
    for (int x : lis) cout << x << " ";     // 2 5 7 101
    cout << endl;

    return 0;
}


/*
┌── Version 4 ──────────────────────────────────────────────────────────────┐
│  Tails + binary search (BEST) ->  lower_bound, replace or append
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int lengthOfLIS(const vector<int>& a) {
    vector<int> tails;
    for (int x : a) {
        auto it = lower_bound(tails.begin(), tails.end(), x);
        if (it == tails.end()) tails.push_back(x);  // longer than all
        else *it = x;                               // better (smaller) end
    }
    return tails.size();
}

int main() {

    cout << lengthOfLIS({10, 9, 2, 5, 3, 7, 101, 18}) << endl;  // 4
    cout << lengthOfLIS({0, 1, 0, 3, 2, 3}) << endl;            // 4
    cout << lengthOfLIS({7, 7, 7, 7}) << endl;                  // 1

    return 0;
}
