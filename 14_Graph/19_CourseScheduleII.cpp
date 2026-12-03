/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                 19.  COURSE SCHEDULE II  (give an order)                  ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Topological sort            Source : LeetCode 210
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Same input as file 18. Return ONE valid order to take all
 *    courses, or an empty list if it is impossible.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        n = 4, pre = [[1,0], [2,0], [3,1], [3,2]]
 *
 *              ┌──► 1 ──┐
 *          0 ──┤        ├──► 3          valid orders: [0,1,2,3]
 *              └──► 2 ──┘                             [0,2,1,3]
 *
 *  How to identify  (WHY GRAPH? WHICH ALGORITHM?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal    : "return the ORDER", prerequisites
 *  ✔ Why graph : "b before a" = directed edge b → a
 *  ✔ Algorithm : TOPOLOGICAL SORT. Kahn's order is the answer; if it
 *    has fewer than n courses → cycle → return [].
 *        (DFS: reverse of finish order, with cycle check)
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME        SPACE
 *   ───────────────────────────────  ──────────  ──────────
 *   1. Kahn's BFS                    O(V + E)    O(V + E)
 *   2. DFS post-order + reverse      O(V + E)    O(V + E)
 *
 *  Dry run of approach 1
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *   queue    pop   order          in-degree after
 *   ──────   ───   ────────────   ──────────────────
 *   [0]      0     [0]            1:0, 2:0
 *   [1, 2]   1     [0,1]          3:1
 *   [2]      2     [0,1,2]        3:0
 *   [3]      3     [0,1,2,3] ✔
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Kahn's BFS ->  collect the pop order; size < n → return {}
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <queue>
using namespace std;

vector<int> findOrder(int n, const vector<vector<int>>& pre) {
    vector<vector<int>> adj(n);
    vector<int> indeg(n, 0), order;
    for (auto& p : pre) { adj[p[1]].push_back(p[0]); indeg[p[0]]++; }
    queue<int> q;
    for (int u = 0; u < n; u++) if (indeg[u] == 0) q.push(u);
    while (!q.empty()) {
        int u = q.front(); q.pop();
        order.push_back(u);
        for (int v : adj[u]) if (--indeg[v] == 0) q.push(v);
    }
    if ((int)order.size() < n) return {};
    return order;
}

int main() {

    for (int x : findOrder(4, {{1, 0}, {2, 0}, {3, 1}, {3, 2}}))
        cout << x << " ";
    cout << endl;                                           // 0 1 2 3
    cout << findOrder(2, {{1, 0}, {0, 1}}).size() << endl;  // 0

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  DFS ->  push course after all its dependents finish, then reverse
│  ✔ 3 colours detect the cycle at the same time
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

vector<vector<int>> adj;
vector<int> state, post;

bool dfs(int u) {                           // false = cycle found
    state[u] = 1;
    for (int v : adj[u]) {
        if (state[v] == 1) return false;
        if (state[v] == 0 && !dfs(v)) return false;
    }
    state[u] = 2;
    post.push_back(u);                      // finished
    return true;
}

vector<int> findOrder(int n, const vector<vector<int>>& pre) {
    adj.assign(n, {});
    for (auto& p : pre) adj[p[1]].push_back(p[0]);
    state.assign(n, 0);
    post.clear();
    for (int u = 0; u < n; u++)
        if (state[u] == 0 && !dfs(u)) return {};
    reverse(post.begin(), post.end());
    return post;
}

int main() {

    for (int x : findOrder(4, {{1, 0}, {2, 0}, {3, 1}, {3, 2}}))
        cout << x << " ";
    cout << endl;                                           // 0 2 1 3
    cout << findOrder(2, {{1, 0}, {0, 1}}).size() << endl;  // 0

    return 0;
}
