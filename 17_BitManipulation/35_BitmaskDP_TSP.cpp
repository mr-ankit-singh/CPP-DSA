/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║              35.  ★ BITMASK DP  —  TRAVELLING SALESMAN (TSP)              ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : dp[mask][last]  Source : classic (CSES / GFG)
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ n cities, dist[i][j] given. Start at city 0, visit EVERY city
 *    exactly once, come back to 0. Find the minimum total distance.
 *    (n <= 16 or so)
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *              10
 *          0 ─────── 1
 *          │ ╲     ╱ │           dist   0   1   2   3
 *       20 │ 15╲ ╱35 │ 25        0  [ 0, 10, 15, 20]
 *          │   ╱ ╲   │           1  [10,  0, 35, 25]
 *          │ ╱     ╲ │           2  [15, 35,  0, 30]
 *          3 ─────── 2           3  [20, 25, 30,  0]
 *              30
 *
 *        best tour: 0 → 1 → 3 → 2 → 0 = 10 + 25 + 30 + 15 = 80
 *
 *  How to identify  (WHY BITMASK DP?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "visit ALL items / assign ALL tasks" + n <= 20
 *    → the state must remember WHICH items are done → a set → mask
 *  ✔ Brute   : try every order = (n-1)! → 15! ≈ 10¹² ✘
 *  ✔ Key     : the future only depends on (set visited, current city),
 *    NOT on the order we visited them in → 2ⁿ × n states
 *
 *        dp[mask][i] = shortest path that starts at 0, visits exactly
 *                      the cities in mask, and ends at city i
 *
 *        start:      dp[0001][0] = 0
 *        transition: from (mask, i) go to a city j NOT in mask
 *                    dp[mask | 1<<j][j] = min(..., dp[mask][i] + d[i][j])
 *        answer:     min over i of  dp[1111][i] + d[i][0]
 *
 *  DP states filled  (masks written as bits 3 2 1 0)
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        mask   end   value   came from
 *        ────   ───   ─────   ───────────────────────────────
 *        0001    0      0     start
 *        0011    1     10     0→1
 *        0101    2     15     0→2
 *        1001    3     20     0→3
 *        0111    1     50     (0101, end 2) + 35
 *        0111    2     45     (0011, end 1) + 35
 *        1011    1     45     (1001, end 3) + 25
 *        1011    3     35     (0011, end 1) + 25
 *        1101    2     50     (1001, end 3) + 30
 *        1101    3     45     (0101, end 2) + 30
 *        1111    1     70     (1101, end 3) + 25
 *        1111    2     65     (1011, end 3) + 30
 *        1111    3     75     (0111, end 1 or 2) + 25 / 30
 *
 *        close the tour:  70 + 10 = 80,  65 + 15 = 80,  75 + 20 = 95
 *        answer = 80 ✔
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME           SPACE
 *   ───────────────────────────────  ─────────────  ──────────
 *   1. all permutations              O(n! × n)      O(n)
 *   2. bitmask DP  (best)            O(2ⁿ × n²)     O(2ⁿ × n)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  All permutations of cities 1..n-1 ->  next_permutation
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>
using namespace std;

int tsp(const vector<vector<int>>& d) {
    int n = d.size(), best = INT_MAX;
    vector<int> order;
    for (int i = 1; i < n; i++) order.push_back(i);
    do {
        int cost = 0, cur = 0;
        for (int c : order) { cost += d[cur][c]; cur = c; }
        cost += d[cur][0];
        best = min(best, cost);
    } while (next_permutation(order.begin(), order.end()));
    return best;
}

int main() {

    vector<vector<int>> d = {{0, 10, 15, 20}, {10, 0, 35, 25},
                             {15, 35, 0, 30}, {20, 25, 30, 0}};
    cout << tsp(d) << endl;                 // 80

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Bitmask DP (BEST) ->  dp[mask][i], push to every unvisited j
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int tsp(const vector<vector<int>>& d) {
    int n = d.size(), FULL = (1 << n) - 1;
    const int INF = 1e9;
    vector<vector<int>> dp(1 << n, vector<int>(n, INF));
    dp[1][0] = 0;                           // at city 0, visited {0}
    for (int mask = 1; mask <= FULL; mask++)
        for (int i = 0; i < n; i++) {
            if (dp[mask][i] == INF) continue;
            for (int j = 0; j < n; j++) {
                if ((mask >> j) & 1) continue;          // already visited
                int nm = mask | (1 << j);
                dp[nm][j] = min(dp[nm][j], dp[mask][i] + d[i][j]);
            }
        }
    int best = INF;
    for (int i = 1; i < n; i++) best = min(best, dp[FULL][i] + d[i][0]);
    return best;
}

int main() {

    vector<vector<int>> d = {{0, 10, 15, 20}, {10, 0, 35, 25},
                             {15, 35, 0, 30}, {20, 25, 30, 0}};
    cout << tsp(d) << endl;                 // 80

    vector<vector<int>> e = {{0, 1, 15, 6}, {2, 0, 7, 3},
                             {9, 6, 0, 12}, {10, 4, 8, 0}};
    cout << tsp(e) << endl;                 // 21

    return 0;
}
