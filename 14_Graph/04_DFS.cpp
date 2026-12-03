/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                         DEPTH FIRST SEARCH (DFS)                          ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  What is DFS?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Go as DEEP as possible along one path. When stuck, BACKTRACK to
 *    the last node that still has unvisited neighbours.
 *  ✔ Uses RECURSION (the call stack) or an explicit STACK
 *  ✔ Like exploring a maze: keep your hand on one wall, go till the
 *    dead end, come back, try the next way
 *
 *        graph:   0 ── 1 ── 3
 *                 │    │
 *                 2 ── 4 ── 5
 *
 *        DFS from 0 (smaller neighbour first):
 *
 *        0 → 1 → 3 (dead end, back to 1)
 *                → 4 → 2 (dead end: 0, 4 seen, back to 4)
 *                    → 5 (dead end) ... back to 0, done
 *
 *        order: 0 1 3 4 2 5
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  THE ALGORITHM                                                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        void dfs(u):
 *            visited[u] = true
 *            for each neighbour v of u:
 *                if (!visited[v]) dfs(v)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  DRY RUN  (call stack)                                               ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   call stack (top on right)      action                   visited
 *   ────────────────────────────   ──────────────────────   ──────────
 *   dfs(0)                         visit 0, go to 1         0
 *   dfs(0) dfs(1)                  visit 1, go to 3         0 1
 *   dfs(0) dfs(1) dfs(3)           visit 3, no new → back   0 1 3
 *   dfs(0) dfs(1) dfs(4)           visit 4, go to 2         + 4
 *   dfs(0) dfs(1) dfs(4) dfs(2)    visit 2, no new → back   + 2
 *   dfs(0) dfs(1) dfs(4) dfs(5)    visit 5, no new → back   + 5
 *   (all calls return)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  BFS vs DFS                                                          ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   FEATURE              BFS                     DFS
 *   ───────────────────  ──────────────────────  ──────────────────────
 *   data structure       queue                   stack / recursion
 *   order                layer by layer          deep first
 *   shortest path        YES (unweighted)        NO
 *   memory               O(width)                O(depth)
 *   good for             min steps, levels,      components, cycles,
 *                        multi-source spread     topo sort, paths,
 *                                                backtracking, bridges
 *   code length          a bit longer            very short
 *
 *  ✔ Both are O(V + E)
 *  ⚠ Recursive DFS on a 10^6-cell grid can overflow the stack →
 *    use BFS or an explicit stack
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   4)  CONNECTED COMPONENTS                                                ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Run DFS from every unvisited node. Each run = one component.
 *
 *        0 ── 1      3 ── 4      6
 *        │                       (alone)
 *        2           5
 *
 *        components: {0,1,2}  {3,4}  {5}  {6}   → count = 4
 */


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  Recursive DFS ->  void dfs(int u) { visited[u]=true; for v: dfs(v); }
│  ✔ Shortest code of all graph traversals
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

vector<vector<int>> adj;
vector<bool> visited;

void dfs(int u) {
    visited[u] = true;
    cout << u << " ";
    for (int v : adj[u])
        if (!visited[v]) dfs(v);
}

int main() {

    int V = 6;
    adj.assign(V, {});
    auto add = [&](int u, int v) { adj[u].push_back(v); adj[v].push_back(u); };
    add(0, 1); add(0, 2); add(1, 3); add(1, 4); add(2, 4); add(4, 5);

    visited.assign(V, false);
    dfs(0);                                 // 0 1 3 4 2 5
    cout << endl;

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Iterative DFS ->  stack; pop, skip if visited, push neighbours
│  ✔ Push neighbours in REVERSE to get the same order as recursion
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <stack>
using namespace std;

int main() {

    int V = 6;
    vector<vector<int>> adj(V);
    auto add = [&](int u, int v) { adj[u].push_back(v); adj[v].push_back(u); };
    add(0, 1); add(0, 2); add(1, 3); add(1, 4); add(2, 4); add(4, 5);

    vector<bool> visited(V, false);
    stack<int> st;
    st.push(0);
    while (!st.empty()) {
        int u = st.top(); st.pop();
        if (visited[u]) continue;           // may be pushed twice
        visited[u] = true;
        cout << u << " ";
        for (int i = adj[u].size() - 1; i >= 0; i--)
            if (!visited[adj[u][i]]) st.push(adj[u][i]);
    }
    cout << endl;                           // 0 1 3 4 2 5

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Connected components ->  DFS from each unvisited node, count runs
│  ✔ Real-world: how many separate friend groups?
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

vector<vector<int>> adj;
vector<int> comp;                           // component id per node

void dfs(int u, int id) {
    comp[u] = id;
    for (int v : adj[u])
        if (comp[v] == -1) dfs(v, id);
}

int main() {

    int V = 7;
    adj.assign(V, {});
    auto add = [&](int u, int v) { adj[u].push_back(v); adj[v].push_back(u); };
    add(0, 1); add(0, 2); add(3, 4);

    comp.assign(V, -1);
    int count = 0;
    for (int u = 0; u < V; u++)
        if (comp[u] == -1) dfs(u, count++);

    cout << "components = " << count << endl;       // components = 4
    for (int u = 0; u < V; u++) cout << comp[u] << " ";
    cout << endl;                                   // 0 0 0 1 1 2 3

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  All paths from source to target ->  DFS + backtracking (on a DAG)
│  ✔ Push node, explore, pop node (un-choose)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

vector<vector<int>> adj;
vector<int> path;

void allPaths(int u, int target) {
    path.push_back(u);
    if (u == target) {
        for (int x : path) cout << x << " ";
        cout << endl;
    } else {
        for (int v : adj[u]) allPaths(v, target);
    }
    path.pop_back();                        // backtrack
}

int main() {

    //   0 → 1 → 3
    //   ↓   ↓   ↑
    //   2 ──────┘      (directed, no cycles)
    adj = {{1, 2}, {3}, {3}, {}};
    allPaths(0, 3);
    // 0 1 3
    // 0 2 3

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  DFS on a grid ->  count cells in the region connected to (r, c)
│  ✔ Mark visited by changing the cell (no extra array)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
using namespace std;

vector<string> g;

int dfs(int r, int c) {
    if (r < 0 || r >= (int)g.size() || c < 0 || c >= (int)g[0].size())
        return 0;
    if (g[r][c] != '#') return 0;
    g[r][c] = 'x';                          // mark visited
    return 1 + dfs(r + 1, c) + dfs(r - 1, c) + dfs(r, c + 1) + dfs(r, c - 1);
}

int main() {

    g = {
        "##..",
        "#..#",
        "..##",
    };
    cout << "region at (0,0) size = " << dfs(0, 0) << endl;  // 3
    cout << "region at (1,3) size = " << dfs(1, 3) << endl;  // 3

    return 0;
}
