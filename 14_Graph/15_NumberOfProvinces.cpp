/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                15.  NUMBER OF PROVINCES  (friend circles)                 ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Connected components        Source : LeetCode 547
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ n cities. isConnected[i][j] = 1 if city i and j are directly
 *    connected. A province = a group of directly or indirectly
 *    connected cities. Count the provinces.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        isConnected =  1 1 0          0 ─── 1        2
 *                       1 1 0    ──►
 *                       0 0 1          province 1     province 2
 *
 *        Output : 2
 *
 *  How to identify  (WHY GRAPH? WHICH ALGORITHM?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal    : "groups", "directly or indirectly connected"
 *  ✔ Why graph : cities = nodes, isConnected = an ADJACENCY MATRIX
 *  ✔ Algorithm : count connected components → DFS / BFS from every
 *    unvisited city, or DSU (unite every connected pair)
 *  ✔ "Indirectly connected" = there is a PATH → that is exactly what
 *    a component means
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME        SPACE
 *   ───────────────────────────────  ──────────  ──────
 *   1. DFS on the matrix             O(n²)       O(n)
 *   2. BFS                           O(n²)       O(n)
 *   3. DSU                           O(n² α(n))  O(n)
 *
 *  Dry run of approach 1
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *   city   visited?   action                      provinces
 *   ────   ────────   ─────────────────────────   ─────────
 *    0     no         DFS: visit 0, 1             1
 *    1     yes        skip
 *    2     no         DFS: visit 2                2  ✔
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  DFS ->  for each unvisited city: provinces++, DFS visits its group
│  ✔ The matrix row i lists the neighbours of i
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

void dfs(const vector<vector<int>>& m, int u, vector<bool>& vis) {
    vis[u] = true;
    for (int v = 0; v < (int)m.size(); v++)
        if (m[u][v] && !vis[v]) dfs(m, v, vis);
}

int findCircleNum(const vector<vector<int>>& m) {
    int n = m.size(), count = 0;
    vector<bool> vis(n, false);
    for (int u = 0; u < n; u++)
        if (!vis[u]) { count++; dfs(m, u, vis); }
    return count;
}

int main() {

    cout << findCircleNum({{1, 1, 0}, {1, 1, 0}, {0, 0, 1}}) << endl;  // 2
    cout << findCircleNum({{1, 0, 0}, {0, 1, 0}, {0, 0, 1}}) << endl;  // 3

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  BFS ->  same counting, with a queue
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <queue>
using namespace std;

int findCircleNum(const vector<vector<int>>& m) {
    int n = m.size(), count = 0;
    vector<bool> vis(n, false);
    for (int s = 0; s < n; s++) {
        if (vis[s]) continue;
        count++;
        queue<int> q;
        q.push(s);
        vis[s] = true;
        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (int v = 0; v < n; v++)
                if (m[u][v] && !vis[v]) { vis[v] = true; q.push(v); }
        }
    }
    return count;
}

int main() {

    cout << findCircleNum({{1, 1, 0}, {1, 1, 0}, {0, 0, 1}}) << endl;  // 2

    return 0;
}


/*
┌── Approach 3 ─────────────────────────────────────────────────────────────┐
│  DSU ->  start with n groups, every new union reduces by 1
│  ✔ Only look at j > i (matrix is symmetric)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <numeric>
using namespace std;

vector<int> p;
int find(int x) { return p[x] == x ? x : p[x] = find(p[x]); }

int findCircleNum(const vector<vector<int>>& m) {
    int n = m.size(), groups = n;
    p.resize(n);
    iota(p.begin(), p.end(), 0);
    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++)
            if (m[i][j]) {
                int a = find(i), b = find(j);
                if (a != b) { p[a] = b; groups--; }
            }
    return groups;
}

int main() {

    cout << findCircleNum({{1, 1, 0}, {1, 1, 0}, {0, 0, 1}}) << endl;  // 2
    cout << findCircleNum({{1, 0, 0, 1}, {0, 1, 1, 0}, {0, 1, 1, 1},
                           {1, 0, 1, 1}}) << endl;                    // 1

    return 0;
}
