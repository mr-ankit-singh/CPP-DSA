/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                              CYCLE DETECTION                              ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  What is a cycle?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ A path that starts and ends at the SAME node, using at least one
 *    edge, without repeating edges
 *  ✔ The method is DIFFERENT for undirected and directed graphs
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  UNDIRECTED GRAPH  —  "visited, but not my parent"                   ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ In DFS / BFS, if we reach a neighbour that is ALREADY visited and
 *    it is NOT the node we just came from (parent) → cycle
 *
 *        NO cycle (tree)                 cycle 1-2-3-1
 *
 *            1                               1
 *           / \                             / \
 *          2   3                           2 ─ 3
 *
 *        at 2: neighbour 1 is visited       at 3: neighbour 2 is visited
 *        but 1 is my parent → OK            and 2 is NOT my parent
 *                                           (parent is 1) → CYCLE ✔
 *
 *  ✔ Another way: DSU (file 08). Adding edge u-v where u and v are
 *    already in the same set → cycle.
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  DIRECTED GRAPH  —  3 colours                                        ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ "visited" is NOT enough in a directed graph:
 *
 *        0 ──► 1 ──► 2          no cycle, but DFS from 0 visits 2,
 *        │           ▲          then path 0 → 3 → 2 meets a visited
 *        └──► 3 ─────┘          node. That is NOT a cycle.
 *
 *  ✔ Use 3 states:
 *        WHITE (0) = not visited
 *        GRAY  (1) = in the CURRENT recursion path (on the stack)
 *        BLACK (2) = fully finished
 *    Reaching a GRAY node = we came back to our own path → CYCLE
 *    Reaching a BLACK node = old finished branch → fine
 *
 *        0 ──► 1 ──► 2
 *              ▲     │          dfs(0) gray, dfs(1) gray, dfs(2) gray
 *              └─────┘          2 → 1 and 1 is GRAY → CYCLE ✔
 *
 *  ✔ Another way: Kahn's algorithm (file 06). If topological sort
 *    can't include all nodes → there is a cycle.
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  WHICH METHOD?                                                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   GRAPH        METHOD                    TIME
 *   ───────────  ────────────────────────  ──────────
 *   undirected   DFS with parent           O(V + E)
 *   undirected   BFS with parent           O(V + E)
 *   undirected   DSU (edge list)           O(E α(V))
 *   directed     DFS 3 colours             O(V + E)
 *   directed     Kahn (in-degree BFS)      O(V + E)
 *
 *  ✔ Real-world: deadlock detection (process waits for a resource
 *    that waits for the first process), circular imports, wrong
 *    course prerequisites
 */


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Undirected, DFS + parent ->  visited neighbour that is not parent
│  ✔ Loop over all nodes: the graph may have many components
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

vector<vector<int>> adj;
vector<bool> vis;

bool dfs(int u, int parent) {
    vis[u] = true;
    for (int v : adj[u]) {
        if (!vis[v]) {
            if (dfs(v, u)) return true;
        } else if (v != parent) {
            return true;                    // back edge → cycle
        }
    }
    return false;
}

bool hasCycle(int V) {
    vis.assign(V, false);
    for (int u = 0; u < V; u++)
        if (!vis[u] && dfs(u, -1)) return true;
    return false;
}

int main() {

    auto build = [](int V, vector<pair<int, int>> e) {
        adj.assign(V, {});
        for (auto [u, v] : e) { adj[u].push_back(v); adj[v].push_back(u); }
    };

    build(4, {{0, 1}, {0, 2}, {2, 3}});             // tree
    cout << boolalpha << hasCycle(4) << endl;       // false

    build(4, {{0, 1}, {1, 2}, {2, 0}, {2, 3}});     // 0-1-2-0
    cout << hasCycle(4) << endl;                    // true

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Undirected, BFS + parent ->  queue of {node, parent}
│  ✔ Same rule, no recursion
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <queue>
using namespace std;

bool bfsCycle(int start, vector<vector<int>>& adj, vector<bool>& vis) {
    queue<pair<int, int>> q;
    q.push({start, -1});
    vis[start] = true;
    while (!q.empty()) {
        auto [u, par] = q.front(); q.pop();
        for (int v : adj[u]) {
            if (!vis[v]) { vis[v] = true; q.push({v, u}); }
            else if (v != par) return true;
        }
    }
    return false;
}

int main() {

    int V = 5;
    vector<vector<int>> adj(V);
    for (auto [u, v] : vector<pair<int, int>>{{0, 1}, {1, 2}, {3, 4},
                                              {2, 0}}) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    vector<bool> vis(V, false);
    bool cyc = false;
    for (int u = 0; u < V && !cyc; u++)
        if (!vis[u]) cyc = bfsCycle(u, adj, vis);
    cout << boolalpha << cyc << endl;       // true

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Directed, 3 colours ->  reaching a GRAY node = cycle
│  ✔ 0 white, 1 gray (on path), 2 black (done)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

vector<vector<int>> adj;
vector<int> color;

bool dfs(int u) {
    color[u] = 1;                           // gray: on the path
    for (int v : adj[u]) {
        if (color[v] == 1) return true;     // back to the path → cycle
        if (color[v] == 0 && dfs(v)) return true;
    }
    color[u] = 2;                           // black: finished
    return false;
}

bool hasCycle(int V) {
    color.assign(V, 0);
    for (int u = 0; u < V; u++)
        if (color[u] == 0 && dfs(u)) return true;
    return false;
}

int main() {

    adj = {{1, 3}, {2}, {}, {2}};           // 0→1→2, 0→3→2 (no cycle)
    cout << boolalpha << hasCycle(4) << endl;       // false

    adj = {{1}, {2}, {1}};                  // 0→1→2→1 (cycle 1-2)
    cout << hasCycle(3) << endl;                    // true

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Directed, Kahn's in-degree ->  cycle if processed < V
│  ✔ Nodes in a cycle never reach in-degree 0
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <queue>
using namespace std;

bool hasCycle(int V, const vector<vector<int>>& adj) {
    vector<int> indeg(V, 0);
    for (int u = 0; u < V; u++)
        for (int v : adj[u]) indeg[v]++;
    queue<int> q;
    for (int u = 0; u < V; u++) if (indeg[u] == 0) q.push(u);
    int done = 0;
    while (!q.empty()) {
        int u = q.front(); q.pop();
        done++;
        for (int v : adj[u])
            if (--indeg[v] == 0) q.push(v);
    }
    return done < V;
}

int main() {

    cout << boolalpha;
    cout << hasCycle(4, {{1, 3}, {2}, {}, {2}}) << endl;    // false
    cout << hasCycle(3, {{1}, {2}, {1}}) << endl;           // true

    return 0;
}
