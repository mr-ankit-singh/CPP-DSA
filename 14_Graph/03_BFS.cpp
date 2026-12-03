/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                        BREADTH FIRST SEARCH (BFS)                         ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  What is BFS?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Visit the start node, then ALL its neighbours, then all THEIR
 *    neighbours ... layer by layer, like a ripple in water
 *  ✔ Uses a QUEUE (first in, first out)
 *  ✔ KEY POWER: in an UNWEIGHTED graph, BFS finds the SHORTEST path
 *    (fewest edges) from the start to every node
 *
 *        ripple picture (start = 0):
 *
 *                 layer 0        layer 1        layer 2
 *
 *                              ┌── 1 ──────────── 3
 *                   (0) ───────┤        \
 *                              └── 2 ──────────── 4
 *
 *        dist:      0              1              2
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  THE ALGORITHM                                                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        visited[start] = true;  q.push(start);
 *        while (!q.empty()):
 *            u = q.front(); q.pop();
 *            for each neighbour v of u:
 *                if (!visited[v]):
 *                    visited[v] = true;      ◄── mark when PUSHING
 *                    q.push(v);
 *
 *  ⚠ Mark visited when you PUSH, not when you pop. Otherwise the same
 *    node can be pushed many times.
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  DRY RUN                                                             ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        graph:   0 ── 1 ── 3
 *                 │    │
 *                 2 ── 4 ── 5
 *
 *   step   queue (front left)   pop   push (new neighbours)   dist
 *   ────   ──────────────────   ───   ─────────────────────   ──────────
 *    1     [0]                  0     1, 2                    1:1  2:1
 *    2     [1, 2]               1     3, 4                    3:2  4:2
 *    3     [2, 3, 4]            2     - (0, 4 seen)
 *    4     [3, 4]               3     -
 *    5     [4]                  4     5                       5:3
 *    6     [5]                  5     -
 *
 *        BFS order: 0 1 2 3 4 5
 *        dist     : 0 1 1 2 2 3
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  BFS FACTS                                                           ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   PROPERTY                         VALUE
 *   ───────────────────────────────  ─────────────────────────────
 *   time                             O(V + E)
 *   space                            O(V) (queue + visited)
 *   shortest path?                   YES, if all edges cost the same
 *   weighted graph?                  NO → use Dijkstra (file 07)
 *   order                            by distance from the start
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   4)  WHEN TO USE BFS                                                     ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ "minimum number of steps / moves / jumps"
 *  ✔ shortest path in a maze / grid / unweighted graph
 *  ✔ level by level processing ("all friends at distance 2")
 *  ✔ MULTI-SOURCE: start from many nodes at once (rotting oranges,
 *    nearest exit, nearest 0) → push ALL sources first
 *  ✘ Don't use for weighted shortest path → Dijkstra
 *  ✘ Don't need shortest? DFS is often shorter to write
 */


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  BFS ->  queue<int> q; visited[s] = true; q.push(s); while(...) ...
│  ✔ Prints the BFS order of the graph from the dry run
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <queue>
using namespace std;

int main() {

    int V = 6;
    vector<vector<int>> adj(V);
    auto add = [&](int u, int v) { adj[u].push_back(v); adj[v].push_back(u); };
    add(0, 1); add(0, 2); add(1, 3); add(1, 4); add(2, 4); add(4, 5);

    vector<bool> visited(V, false);
    queue<int> q;
    visited[0] = true;
    q.push(0);
    while (!q.empty()) {
        int u = q.front(); q.pop();
        cout << u << " ";
        for (int v : adj[u]) {
            if (!visited[v]) {
                visited[v] = true;          // mark on push
                q.push(v);
            }
        }
    }
    cout << endl;                           // 0 1 2 3 4 5

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  BFS shortest distance ->  dist[v] = dist[u] + 1
│  ✔ dist = -1 means "not reached yet" (no visited array needed)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <queue>
using namespace std;

int main() {

    int V = 6;
    vector<vector<int>> adj(V);
    auto add = [&](int u, int v) { adj[u].push_back(v); adj[v].push_back(u); };
    add(0, 1); add(0, 2); add(1, 3); add(1, 4); add(2, 4); add(4, 5);

    vector<int> dist(V, -1);
    queue<int> q;
    dist[0] = 0;
    q.push(0);
    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (int v : adj[u])
            if (dist[v] == -1) {
                dist[v] = dist[u] + 1;
                q.push(v);
            }
    }
    for (int d : dist) cout << d << " ";    // 0 1 1 2 2 3
    cout << endl;

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  BFS path ->  parent[v] = u, then walk back from the target
│  ✔ Real-world: fewest flights from city A to city B
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
using namespace std;

int main() {

    int V = 6;
    vector<vector<int>> adj(V);
    auto add = [&](int u, int v) { adj[u].push_back(v); adj[v].push_back(u); };
    add(0, 1); add(0, 2); add(1, 3); add(1, 4); add(2, 4); add(4, 5);

    vector<int> parent(V, -1);
    vector<bool> seen(V, false);
    queue<int> q;
    seen[0] = true;
    q.push(0);
    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (int v : adj[u])
            if (!seen[v]) { seen[v] = true; parent[v] = u; q.push(v); }
    }

    vector<int> path;
    for (int v = 5; v != -1; v = parent[v]) path.push_back(v);
    reverse(path.begin(), path.end());
    for (int x : path) cout << x << " ";    // 0 1 4 5
    cout << endl;

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  BFS by levels ->  process q.size() nodes at a time
│  ✔ Real-world: friends (level 1), friends of friends (level 2)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <queue>
#include <string>
using namespace std;

int main() {

    vector<string> name = {"You", "Aman", "Riya", "Neha", "Karan", "Zoya"};
    vector<vector<int>> adj = {{1, 2}, {0, 3, 4}, {0, 4}, {1}, {1, 2, 5},
                               {4}};

    vector<bool> seen(6, false);
    queue<int> q;
    seen[0] = true;
    q.push(0);
    int level = 0;
    while (!q.empty()) {
        int cnt = q.size();
        cout << "level " << level++ << ": ";
        while (cnt--) {
            int u = q.front(); q.pop();
            cout << name[u] << " ";
            for (int v : adj[u])
                if (!seen[v]) { seen[v] = true; q.push(v); }
        }
        cout << endl;
    }
    // level 0: You
    // level 1: Aman Riya
    // level 2: Neha Karan
    // level 3: Zoya

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  BFS on a grid ->  shortest steps from S to E, '#' = wall
│  ✔ Each cell is a node, 4 directions are the edges
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <queue>
#include <string>
using namespace std;

int main() {

    vector<string> g = {
        "S.#.",
        ".##.",
        "...E",
    };
    int R = g.size(), C = g[0].size();
    vector<vector<int>> dist(R, vector<int>(C, -1));
    int dr[] = {-1, 1, 0, 0}, dc[] = {0, 0, -1, 1};

    queue<pair<int, int>> q;
    q.push({0, 0});
    dist[0][0] = 0;
    while (!q.empty()) {
        auto [r, c] = q.front(); q.pop();
        for (int d = 0; d < 4; d++) {
            int nr = r + dr[d], nc = c + dc[d];
            if (nr < 0 || nr >= R || nc < 0 || nc >= C) continue;
            if (g[nr][nc] == '#' || dist[nr][nc] != -1) continue;
            dist[nr][nc] = dist[r][c] + 1;
            q.push({nr, nc});
        }
    }
    cout << "steps to E = " << dist[2][3] << endl;  // steps to E = 5

    //  distance map:
    //    S . # .        0  1  #  7
    //    . # # .   →    1  #  #  6
    //    . . . E        2  3  4  5

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Multi-source BFS ->  push ALL sources first with dist 0
│  ✔ Real-world: distance of every house to the NEAREST hospital
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <queue>
using namespace std;

int main() {

    // road line of 7 houses, hospitals at 0 and 5
    int V = 7;
    vector<vector<int>> adj(V);
    for (int i = 0; i + 1 < V; i++) {
        adj[i].push_back(i + 1);
        adj[i + 1].push_back(i);
    }

    vector<int> dist(V, -1);
    queue<int> q;
    for (int h : {0, 5}) { dist[h] = 0; q.push(h); }    // all sources
    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (int v : adj[u])
            if (dist[v] == -1) { dist[v] = dist[u] + 1; q.push(v); }
    }
    for (int d : dist) cout << d << " ";    // 0 1 2 2 1 0 1
    cout << endl;

    return 0;
}
