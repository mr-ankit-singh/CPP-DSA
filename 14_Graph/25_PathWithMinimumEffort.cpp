/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                       25.  PATH WITH MINIMUM EFFORT                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Dijkstra on a grid          Source : LeetCode 1631
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ heights[r][c] grid. Go from top-left to bottom-right (4 moves).
 *    Effort of a path = the BIGGEST absolute height difference between
 *    two consecutive cells on it. Return the MINIMUM effort.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        1 2 2               path 1 → 3 → 5 → 3 → 5
 *        3 8 2               steps:  2,   2,   2,   2
 *        5 3 5               effort = max = 2   → Output : 2
 *
 *        (going through 8 would need a step of 6)
 *
 *  How to identify  (WHY GRAPH? WHICH ALGORITHM?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal    : "minimum cost path" on a grid, moves have DIFFERENT
 *    costs (the height difference)
 *  ✔ Why graph : cells = nodes, moves = weighted edges (|h1 - h2|)
 *  ✔ Algorithm : weights are not all equal → BFS is wrong. Weights are
 *    >= 0 → DIJKSTRA. Only change: path cost = MAX of edges instead of
 *    SUM:   newCost = max(cost[u], |h[u] - h[v]|)
 *  ✔ Other way: binary search the answer k + BFS "can I reach the end
 *    using only steps <= k?"
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME                    SPACE
 *   ───────────────────────────────  ──────────────────────  ────────
 *   1. binary search k + BFS check   O(R C log(maxH))        O(R × C)
 *   2. Dijkstra with max-cost        O(R C log(R C))         O(R × C)
 *
 *  Dry run of approach 2  (pop the cell with the smallest effort so far)
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *   pop {effort, cell}   push neighbours with max(effort, step)
 *   ──────────────────   ────────────────────────────────────────
 *   {0, (0,0)=1}         (0,1): max(0,1)=1   (1,0): max(0,2)=2
 *   {1, (0,1)=2}         (0,2): 1            (1,1): 6
 *   {1, (0,2)=2}         (1,2): 1
 *   {1, (1,2)=2}         (2,2): max(1,3)=3   (1,1): 6
 *   {2, (1,0)=3}         (2,0): 2            (1,1): 5
 *   {2, (2,0)=5}         (2,1): 2
 *   {2, (2,1)=3}         (2,2): max(2,2)=2 < 3 ✔ update
 *   {2, (2,2)}           end reached → answer 2 ✔
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Binary search + BFS ->  smallest k such that the end is reachable
│                          using only steps <= k
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <queue>
#include <cstdlib>
using namespace std;

bool canReach(const vector<vector<int>>& h, int k) {
    int R = h.size(), C = h[0].size();
    vector<vector<bool>> seen(R, vector<bool>(C, false));
    queue<pair<int, int>> q;
    q.push({0, 0});
    seen[0][0] = true;
    int dr[] = {-1, 1, 0, 0}, dc[] = {0, 0, -1, 1};
    while (!q.empty()) {
        auto [r, c] = q.front(); q.pop();
        if (r == R - 1 && c == C - 1) return true;
        for (int d = 0; d < 4; d++) {
            int nr = r + dr[d], nc = c + dc[d];
            if (nr < 0 || nr >= R || nc < 0 || nc >= C) continue;
            if (seen[nr][nc]) continue;
            if (abs(h[nr][nc] - h[r][c]) > k) continue;
            seen[nr][nc] = true;
            q.push({nr, nc});
        }
    }
    return false;
}

int minimumEffort(const vector<vector<int>>& h) {
    int lo = 0, hi = 1000000;
    while (lo < hi) {
        int mid = (lo + hi) / 2;
        if (canReach(h, mid)) hi = mid;
        else lo = mid + 1;
    }
    return lo;
}

int main() {

    cout << minimumEffort({{1, 2, 2}, {3, 8, 2}, {5, 3, 5}}) << endl;  // 2
    cout << minimumEffort({{1, 2, 3}, {3, 8, 4}, {5, 3, 5}}) << endl;  // 1

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Dijkstra (max instead of sum) ->  min-heap {effort, r, c}
│  ✔ The first time the end is popped, its effort is the answer
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <queue>
#include <tuple>
#include <climits>
#include <cstdlib>
#include <algorithm>
#include <functional>
using namespace std;

int minimumEffort(const vector<vector<int>>& h) {
    int R = h.size(), C = h[0].size();
    vector<vector<int>> eff(R, vector<int>(C, INT_MAX));
    using T = tuple<int, int, int>;
    priority_queue<T, vector<T>, greater<T>> pq;
    eff[0][0] = 0;
    pq.push({0, 0, 0});
    int dr[] = {-1, 1, 0, 0}, dc[] = {0, 0, -1, 1};
    while (!pq.empty()) {
        auto [e, r, c] = pq.top(); pq.pop();
        if (r == R - 1 && c == C - 1) return e;
        if (e > eff[r][c]) continue;        // stale
        for (int d = 0; d < 4; d++) {
            int nr = r + dr[d], nc = c + dc[d];
            if (nr < 0 || nr >= R || nc < 0 || nc >= C) continue;
            int ne = max(e, abs(h[nr][nc] - h[r][c]));
            if (ne < eff[nr][nc]) {
                eff[nr][nc] = ne;
                pq.push({ne, nr, nc});
            }
        }
    }
    return 0;
}

int main() {

    cout << minimumEffort({{1, 2, 2}, {3, 8, 2}, {5, 3, 5}}) << endl;  // 2
    cout << minimumEffort({{1, 2, 3}, {3, 8, 4}, {5, 3, 5}}) << endl;  // 1

    return 0;
}
