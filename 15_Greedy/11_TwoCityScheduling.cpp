/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                         11.  TWO CITY SCHEDULING                          ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : sort by the cost DIFFERENCE  Source : LeetCode 1029
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ 2n people. costs[i] = [cost to fly to A, cost to fly to B].
 *    Send exactly n to A and n to B. Minimum total cost?
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        [[10,20], [30,200], [400,50], [30,20]]   → 110
 *        A: person 0 (10), person 1 (30)    B: person 2 (50), person 3 (20)
 *
 *  How to identify  (WHY SORT BY DIFFERENCE?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "split into two groups of fixed size", each item has a
 *    cost for each group
 *  ✔ Reason  : imagine everyone goes to B first. Moving person i to A
 *    changes the cost by (a - b). We must move exactly n people →
 *    move the n with the SMALLEST (a - b) (biggest savings).
 *
 *        person   a     b     a - b    sorted order
 *        ──────   ───   ───   ─────    ────────────
 *          0       10    20    -10        2nd  → A
 *          1       30   200   -170        1st  → A
 *          2      400    50    350        4th  → B
 *          3       30    20     10        3rd  → B
 *
 *        total = 30 + 10 + 20 + 50 = 110 ✔
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME         SPACE
 *   ───────────────────────────────  ───────────  ──────────
 *   1. DP over people and #sent to A O(n²)        O(n²)
 *   2. sort by a - b  (best)         O(n log n)   O(1)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  DP ->  dp[i][j] = min cost for first i people, j of them in A
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int twoCitySchedCost(const vector<vector<int>>& c) {
    int N = c.size(), n = N / 2;
    vector<vector<int>> dp(N + 1, vector<int>(n + 1, 1e9));
    dp[0][0] = 0;
    for (int i = 1; i <= N; i++)
        for (int j = 0; j <= min(i, n); j++) {
            int toB = (i - j <= n) ? dp[i - 1][j] + c[i - 1][1] : 1e9;
            int toA = (j > 0) ? dp[i - 1][j - 1] + c[i - 1][0] : 1e9;
            dp[i][j] = min(toA, toB);
        }
    return dp[N][n];
}

int main() {

    cout << twoCitySchedCost({{10, 20}, {30, 200}, {400, 50}, {30, 20}})
         << endl;                           // 110

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Sort by a - b (BEST) ->  first half to A, second half to B
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int twoCitySchedCost(vector<vector<int>> c) {
    sort(c.begin(), c.end(), [](auto& x, auto& y) {
        return x[0] - x[1] < y[0] - y[1];
    });
    int n = c.size() / 2, total = 0;
    for (int i = 0; i < n; i++) total += c[i][0] + c[i + n][1];
    return total;
}

int main() {

    cout << twoCitySchedCost({{10, 20}, {30, 200}, {400, 50}, {30, 20}})
         << endl;                           // 110
    cout << twoCitySchedCost({{259, 770}, {448, 54}, {926, 667}, {184, 139},
                              {840, 118}, {577, 469}}) << endl;     // 1859

    return 0;
}
