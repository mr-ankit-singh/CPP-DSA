/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                              ADVANCED GRAPHS                              ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Topics
 *  ────────────────────────────────────────────────────────────────────────────
 *   TOPIC                  QUESTION IT ANSWERS                 TIME
 *   ─────────────────────  ──────────────────────────────────  ────────
 *   bipartite check        can we split nodes into 2 groups    O(V + E)
 *                          with edges only BETWEEN groups?
 *   bridges                which single edge, if removed,      O(V + E)
 *                          disconnects the graph?
 *   articulation points    which single NODE, if removed,      O(V + E)
 *                          disconnects the graph?
 *   SCC (Kosaraju)         groups where every node can reach   O(V + E)
 *                          every other (directed graph)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  BIPARTITE  —  2-colouring                                           ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Colour the start RED. Every neighbour must be BLUE, their
 *    neighbours RED ... If an edge joins two SAME colours → not
 *    bipartite.
 *  ✔ Fact: bipartite ⇔ no ODD-length cycle
 *
 *        even cycle → OK                odd cycle → NOT bipartite
 *
 *        R ─── B                              R
 *        │     │                             / \
 *        B ─── R                            B ─ B   ✘ same colours
 *
 *  ✔ Real-world: students ↔ courses, jobs ↔ workers, "split players
 *    into 2 teams so no two rivals are on the same team"
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  BRIDGES  (Tarjan)                                                   ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ DFS gives each node a discovery time tin[u]. low[u] = smallest
 *    tin reachable from u's subtree using ONE back edge.
 *  ✔ Edge u → v (tree edge) is a BRIDGE if  low[v] > tin[u]
 *    → v's subtree can't climb back to u or above without this edge
 *
 *        0 ─── 1                 tin:  0:0  1:1  2:2  3:3  4:4
 *        │   /                   low:  0:0  1:0  2:0  3:3  4:4
 *        │  /
 *        2 ─── 3 ─── 4           2-3: low[3]=3 > tin[2]=2 → BRIDGE
 *                                3-4: low[4]=4 > tin[3]=3 → BRIDGE
 *                                0-1-2 is a cycle → no bridges there
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  ARTICULATION POINTS                                                 ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Non-root u is a cut vertex if some child v has low[v] >= tin[u]
 *  ✔ Root is a cut vertex if it has 2 or more DFS children
 *
 *        in the graph above: 2 and 3 are articulation points
 *        (remove 2 → {0,1} and {3,4} split; remove 3 → 4 alone)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   4)  STRONGLY CONNECTED COMPONENTS  (Kosaraju)                           ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ In a DIRECTED graph, an SCC is a max group where every node can
 *    reach every other node
 *
 *        0 ──► 1 ──► 3 ──► 4
 *        ▲   ╱       ▲     │
 *        │  ╱        │     ▼
 *        2 ◄         └──── 5           SCCs: {0,1,2}  {3,4,5}
 *
 *  ✔ Kosaraju in 3 steps:
 *        1) DFS on the graph, push nodes on a stack when FINISHED
 *        2) REVERSE all edges
 *        3) pop nodes from the stack; each DFS on the reversed graph
 *           from an unvisited node = one SCC
 *
 *  ✔ Real-world: groups of web pages that all link to each other,
 *    circular dependencies in code
 */


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Bipartite check (BFS colouring) ->  color[v] = 1 - color[u]
│  ✔ Loop over all nodes: the graph may be disconnected
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <queue>
using namespace std;

bool isBipartite(const vector<vector<int>>& adj) {
    int V = adj.size();
    vector<int> color(V, -1);
    for (int s = 0; s < V; s++) {
        if (color[s] != -1) continue;
        color[s] = 0;
        queue<int> q;
        q.push(s);
        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (int v : adj[u]) {
                if (color[v] == -1) { color[v] = 1 - color[u]; q.push(v); }
                else if (color[v] == color[u]) return false;
            }
        }
    }
    return true;
}

int main() {

    vector<vector<int>> square = {{1, 3}, {0, 2}, {1, 3}, {0, 2}};  // even
    vector<vector<int>> triangle = {{1, 2}, {0, 2}, {0, 1}};        // odd
    cout << boolalpha << isBipartite(square) << " "
         << isBipartite(triangle) << endl;  // true false

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Bridges (Tarjan) ->  tree edge u-v is a bridge if low[v] > tin[u]
│  ✔ Skip the edge back to the parent when updating low
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

vector<vector<int>> adj;
vector<int> tin, low;
int timer = 0;

void dfs(int u, int parent) {
    tin[u] = low[u] = timer++;
    for (int v : adj[u]) {
        if (v == parent) continue;
        if (tin[v] != -1) {
            low[u] = min(low[u], tin[v]);           // back edge
        } else {
            dfs(v, u);
            low[u] = min(low[u], low[v]);
            if (low[v] > tin[u])
                cout << "bridge " << u << "-" << v << endl;
        }
    }
}

int main() {

    int V = 5;
    adj.assign(V, {});
    auto add = [&](int a, int b) { adj[a].push_back(b); adj[b].push_back(a); };
    add(0, 1); add(1, 2); add(2, 0); add(2, 3); add(3, 4);

    tin.assign(V, -1);
    low.assign(V, -1);
    dfs(0, -1);
    // bridge 3-4
    // bridge 2-3

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Articulation points ->  low[child] >= tin[u] (non-root),
│                          or root with 2+ DFS children
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <set>
#include <algorithm>
using namespace std;

vector<vector<int>> adj;
vector<int> tin, low;
set<int> cut;
int timer = 0;

void dfs(int u, int parent) {
    tin[u] = low[u] = timer++;
    int children = 0;
    for (int v : adj[u]) {
        if (v == parent) continue;
        if (tin[v] != -1) {
            low[u] = min(low[u], tin[v]);
        } else {
            dfs(v, u);
            low[u] = min(low[u], low[v]);
            if (parent != -1 && low[v] >= tin[u]) cut.insert(u);
            children++;
        }
    }
    if (parent == -1 && children > 1) cut.insert(u);
}

int main() {

    int V = 5;
    adj.assign(V, {});
    auto add = [&](int a, int b) { adj[a].push_back(b); adj[b].push_back(a); };
    add(0, 1); add(1, 2); add(2, 0); add(2, 3); add(3, 4);

    tin.assign(V, -1);
    low.assign(V, -1);
    dfs(0, -1);
    for (int x : cut) cout << x << " ";     // 2 3
    cout << endl;

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Kosaraju SCC ->  DFS finish order, reverse graph, DFS in stack order
│  ✔ Each DFS in step 3 prints one strongly connected component
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <stack>
using namespace std;

vector<vector<int>> adj, radj;
vector<bool> vis;
stack<int> order;

void dfs1(int u) {
    vis[u] = true;
    for (int v : adj[u]) if (!vis[v]) dfs1(v);
    order.push(u);                          // finished
}

void dfs2(int u) {
    vis[u] = true;
    cout << u << " ";
    for (int v : radj[u]) if (!vis[v]) dfs2(v);
}

int main() {

    int V = 6;
    adj = {{1}, {2, 3}, {0}, {4}, {5}, {3}};
    radj.assign(V, {});
    for (int u = 0; u < V; u++)
        for (int v : adj[u]) radj[v].push_back(u);  // reverse edges

    vis.assign(V, false);
    for (int u = 0; u < V; u++) if (!vis[u]) dfs1(u);

    vis.assign(V, false);
    int count = 0;
    while (!order.empty()) {
        int u = order.top(); order.pop();
        if (vis[u]) continue;
        cout << "SCC " << ++count << ": ";
        dfs2(u);
        cout << endl;
    }
    // SCC 1: 0 2 1
    // SCC 2: 3 5 4

    return 0;
}
