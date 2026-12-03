/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                             TOPOLOGICAL SORT                              ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  What is it?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ A linear order of the nodes of a DIRECTED ACYCLIC GRAPH (DAG)
 *    such that for every edge u → v, u comes BEFORE v
 *  ✔ "Do the prerequisites first"
 *  ✔ Only possible if there is NO cycle
 *  ✔ There can be MANY valid orders
 *
 *  Real-life picture: getting dressed
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        undershirt ──► shirt ──► tie ──► jacket
 *                         │                 ▲
 *        pants ──► belt ──┴─────────────────┘
 *          │
 *          └──► shoes ◄── socks
 *
 *        one valid order:
 *        socks, undershirt, pants, shoes, shirt, belt, tie, jacket
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  KAHN'S ALGORITHM  (BFS + in-degree)                                 ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ in-degree = number of arrows coming INTO a node
 *  ✔ A node with in-degree 0 has no prerequisites → can go first
 *
 *        1) count in-degree of every node
 *        2) push all nodes with in-degree 0 into a queue
 *        3) pop u, add to the answer, and for every u → v:
 *               in-degree[v]--,  if it becomes 0 → push v
 *        4) if answer has fewer than V nodes → there is a CYCLE
 *
 *        graph:     5 ──► 0 ◄── 4
 *                   │           │
 *                   ▼           ▼
 *                   2 ──► 3 ──► 1
 *
 *   step  queue      pop   in-degree changes            answer
 *   ────  ─────────  ───   ──────────────────────────   ─────────────
 *    0    [4, 5]           (in: 0:2 1:2 2:1 3:1)
 *    1    [5]        4     0:1, 1:1                     4
 *    2    []         5     0:0 → push, 2:0 → push       4 5
 *    3    [0, 2]     0     -                            4 5 0
 *    4    [2]        2     3:0 → push                   4 5 0 2
 *    5    [3]        3     1:0 → push                   4 5 0 2 3
 *    6    [1]        1     -                            4 5 0 2 3 1
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  DFS METHOD  (finish time + stack)                                   ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Do DFS. When a node FINISHES (all its children done), push it
 *    on a stack. Reverse finish order = topological order.
 *  ✔ Why? a node finishes only after everything that depends on it
 *    (its descendants) has finished → it ends up above them.
 *
 *        DFS started from 0, 1, 2, ... (same graph as above):
 *
 *        dfs(0): no out-edges            → finish 0
 *        dfs(1): no out-edges            → finish 1
 *        dfs(2): → 3 → (1 done)          → finish 3, finish 2
 *        dfs(4): (0, 1 done)             → finish 4
 *        dfs(5): (0, 2 done)             → finish 5
 *
 *        finish order : 0  1  3  2  4  5
 *        reversed     : 5  4  2  3  1  0   ← topological order ✔
 *        check: 5→2 ✔ (5 before 2), 2→3 ✔, 3→1 ✔, 4→0 ✔
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  KAHN vs DFS                                                         ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   FEATURE                     KAHN (BFS)            DFS
 *   ──────────────────────────  ────────────────────  ───────────────
 *   detects cycle               yes (count < V)       needs 3 colours
 *   smallest-first order        use a min-heap        hard
 *   natural "levels / rounds"   yes (BFS layers)      no
 *   code                        loop + queue          recursion
 *
 *  ✔ Time O(V + E) for both
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   4)  WHERE IT IS USED                                                    ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Course schedule (prerequisites)     ✔ Build systems (make, npm)
 *  ✔ Task scheduling with dependencies   ✔ Spreadsheet cell formulas
 *  ✔ Package installation order          ✔ Alien dictionary order
 */


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  Kahn's algorithm ->  in-degree + queue of in-degree-0 nodes
│  ✔ Returns an empty vector if there is a cycle
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <queue>
using namespace std;

vector<int> topoKahn(int V, const vector<vector<int>>& adj) {
    vector<int> indeg(V, 0), order;
    for (int u = 0; u < V; u++)
        for (int v : adj[u]) indeg[v]++;
    queue<int> q;
    for (int u = 0; u < V; u++) if (indeg[u] == 0) q.push(u);
    while (!q.empty()) {
        int u = q.front(); q.pop();
        order.push_back(u);
        for (int v : adj[u])
            if (--indeg[v] == 0) q.push(v);
    }
    if ((int)order.size() < V) return {};   // cycle
    return order;
}

int main() {

    vector<vector<int>> adj(6);
    adj[5] = {0, 2};
    adj[4] = {0, 1};
    adj[2] = {3};
    adj[3] = {1};

    for (int x : topoKahn(6, adj)) cout << x << " ";    // 4 5 0 2 3 1
    cout << endl;

    vector<vector<int>> cyc = {{1}, {2}, {0}};
    cout << topoKahn(3, cyc).size() << endl;            // 0 (cycle)

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  DFS topological sort ->  push node on a stack AFTER its children
│  ✔ Pop the stack to read the order
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <stack>
using namespace std;

vector<vector<int>> adj;
vector<bool> vis;
stack<int> st;

void dfs(int u) {
    vis[u] = true;
    for (int v : adj[u])
        if (!vis[v]) dfs(v);
    st.push(u);                             // finished → push
}

int main() {

    int V = 6;
    adj.assign(V, {});
    adj[5] = {0, 2};
    adj[4] = {0, 1};
    adj[2] = {3};
    adj[3] = {1};

    vis.assign(V, false);
    for (int u = 0; u < V; u++)
        if (!vis[u]) dfs(u);

    while (!st.empty()) { cout << st.top() << " "; st.pop(); }
    cout << endl;                           // 5 4 2 3 1 0

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Smallest-first topological order ->  Kahn with a MIN-HEAP
│  ✔ When many nodes are ready, take the smallest (unique answer)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <queue>
#include <functional>
using namespace std;

int main() {

    int V = 6;
    vector<vector<int>> adj(V);
    adj[5] = {0, 2};
    adj[4] = {0, 1};
    adj[2] = {3};
    adj[3] = {1};

    vector<int> indeg(V, 0);
    for (int u = 0; u < V; u++) for (int v : adj[u]) indeg[v]++;
    priority_queue<int, vector<int>, greater<int>> pq;
    for (int u = 0; u < V; u++) if (indeg[u] == 0) pq.push(u);
    while (!pq.empty()) {
        int u = pq.top(); pq.pop();
        cout << u << " ";
        for (int v : adj[u]) if (--indeg[v] == 0) pq.push(v);
    }
    cout << endl;                           // 4 5 0 2 3 1

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Real-world: build order ->  modules with dependencies (names)
│  ✔ "a needs b" means edge b → a (b must be built first)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <queue>
#include <string>
using namespace std;

int main() {

    vector<string> mod = {"utils", "db", "auth", "api", "app"};
    // db needs utils, auth needs db, api needs auth + db, app needs api
    vector<pair<int, int>> needs = {{1, 0}, {2, 1}, {3, 2}, {3, 1}, {4, 3}};

    int V = mod.size();
    vector<vector<int>> adj(V);
    vector<int> indeg(V, 0);
    for (auto [a, b] : needs) { adj[b].push_back(a); indeg[a]++; }

    queue<int> q;
    for (int u = 0; u < V; u++) if (indeg[u] == 0) q.push(u);
    while (!q.empty()) {
        int u = q.front(); q.pop();
        cout << mod[u] << " ";
        for (int v : adj[u]) if (--indeg[v] == 0) q.push(v);
    }
    cout << endl;                           // utils db auth api app

    return 0;
}
