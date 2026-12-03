/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                     HOW TO IDENTIFY A GRAPH QUESTION                      ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Step 1: Is it secretly a graph?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Many questions never say "graph". Ask:
 *        "What are my THINGS?"            → those are the NODES
 *        "Which things are connected?"    → those are the EDGES
 *
 *   QUESTION TALKS ABOUT                 NODES          EDGES
 *   ───────────────────────────────────  ─────────────  ────────────────
 *   grid / maze / image / board          cells          up/down/left/right
 *   courses with prerequisites           courses        "a before b"
 *   words changing one letter            words          differ by 1 letter
 *   lock combinations / puzzle states    states         one move
 *   people and friendships               people         friendship
 *   cities and flights                   cities         flights (+ cost)
 *   emails shared by accounts            accounts       share an email
 *   equations a / b = 2                  variables      ratio
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  STEP 2: WHICH ALGORITHM?  (keyword table)                           ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   KEYWORD IN THE QUESTION            ALGORITHM              FILE
 *   ─────────────────────────────────  ─────────────────────  ───────
 *   count islands / regions / groups   DFS / BFS / DSU        12, 15
 *   fill / paint connected area        DFS / BFS              13
 *   spreads each minute, many starts   multi-source BFS       14, 22
 *   capture / border-connected         DFS from the border    21, 32
 *   copy / clone a graph               DFS + hash map         16
 *   2 groups / 2 colours / no conflict bipartite              17
 *   prerequisites / order / depends    topological sort       18-20
 *   "safe" nodes / no cycle reachable  reverse topo / colours 31
 *   minimum steps, all moves cost 1    BFS                    23, 24
 *   minimum cost / effort, cost >= 0   Dijkstra               25
 *   at most K stops / negative cost    Bellman-Ford           26
 *   distance between ALL pairs         Floyd-Warshall         33
 *   extra edge that forms a cycle      DSU                    27
 *   merge groups by common item        DSU                    28
 *   connect all with minimum cost      MST                    29
 *   critical connection / cut edge     bridges (Tarjan)       30
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  DECISION FLOW  (shortest path questions)                            ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *                 Need a shortest / cheapest path?
 *                            │
 *               all edges same cost (or no cost)?
 *                 ┌── YES ───┴─── NO ──┐
 *                 ▼                    ▼
 *               BFS               only 0 / 1 costs?
 *                            ┌── YES ──┴── NO ──┐
 *                            ▼                  ▼
 *                         0-1 BFS        any negative cost
 *                                        or "at most K edges"?
 *                                   ┌── YES ──┴── NO ──┐
 *                                   ▼                  ▼
 *                             Bellman-Ford          Dijkstra
 *
 *        need ALL pairs and V small (<= 400)?  → Floyd-Warshall
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  BFS vs DFS vs DSU  for "connected" questions                        ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   SITUATION                                 CHOOSE
 *   ────────────────────────────────────────  ─────────────────────────
 *   count components once                     DFS (shortest code)
 *   need distance / min steps                 BFS
 *   edges arrive one by one, ask in between   DSU
 *   huge grid (10^6 cells)                    BFS / iterative (no deep
 *                                             recursion)
 *   need the path itself                      BFS with parent[]
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   4)  COMMON MISTAKES                                                     ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ⚠ Forgetting visited[] → infinite loop on a cycle
 *  ⚠ Marking visited when POPPING in BFS → same node queued many times
 *  ⚠ Using DFS for "minimum steps" → DFS does not give shortest paths
 *  ⚠ Dijkstra with negative edges → wrong answers
 *  ⚠ Undirected graph: adding only ONE direction of the edge
 *  ⚠ Grid: forgetting the bounds check (r < 0, r >= R ...)
 *  ⚠ Disconnected graph: running BFS/DFS only from node 0
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   5)  TEMPLATES  (below, one block per pattern)                           ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   grid DFS  →  multi-source BFS  →  topological sort  →  Dijkstra  →
 *   DSU  →  state-space BFS (hidden graph)
 */


/*
┌── Template ───────────────────────────────────────────────────────────────┐
│  PATTERN 1: grid DFS ->  count connected regions of '1'
│  ✔ Why graph? each cell is a node, neighbours are the edges
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
using namespace std;

vector<string> g;

void sink(int r, int c) {
    if (r < 0 || r >= (int)g.size() || c < 0 || c >= (int)g[0].size()) return;
    if (g[r][c] != '1') return;
    g[r][c] = '0';                          // visited
    sink(r + 1, c); sink(r - 1, c); sink(r, c + 1); sink(r, c - 1);
}

int main() {

    g = {"110", "010", "001"};
    int count = 0;
    for (int r = 0; r < 3; r++)
        for (int c = 0; c < 3; c++)
            if (g[r][c] == '1') { count++; sink(r, c); }
    cout << count << endl;                  // 2

    return 0;
}


/*
┌── Template ───────────────────────────────────────────────────────────────┐
│  PATTERN 2: multi-source BFS ->  push ALL starting cells first
│  ✔ Why BFS? "spreads one step per minute" = layers of BFS
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <queue>
using namespace std;

int main() {

    // 2 = fire, 1 = tree, 0 = empty. Minutes until all trees burn?
    vector<vector<int>> g = {{2, 1, 1}, {0, 1, 1}, {1, 0, 2}};
    int R = 3, C = 3, trees = 0, minutes = 0;
    queue<pair<int, int>> q;
    for (int r = 0; r < R; r++)
        for (int c = 0; c < C; c++) {
            if (g[r][c] == 2) q.push({r, c});
            if (g[r][c] == 1) trees++;
        }
    int dr[] = {-1, 1, 0, 0}, dc[] = {0, 0, -1, 1};
    while (!q.empty() && trees > 0) {
        int sz = q.size();
        while (sz--) {
            auto [r, c] = q.front(); q.pop();
            for (int d = 0; d < 4; d++) {
                int nr = r + dr[d], nc = c + dc[d];
                if (nr < 0 || nr >= R || nc < 0 || nc >= C) continue;
                if (g[nr][nc] != 1) continue;
                g[nr][nc] = 2; trees--; q.push({nr, nc});
            }
        }
        minutes++;
    }
    cout << (trees ? -1 : minutes) << endl;     // -1 (tree at (2,0) safe)

    return 0;
}


/*
┌── Template ───────────────────────────────────────────────────────────────┐
│  PATTERN 3: topological sort ->  in-degree + queue (Kahn)
│  ✔ Why graph? "a must come before b" is a directed edge a → b
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <queue>
using namespace std;

int main() {

    int n = 4;
    vector<pair<int, int>> before = {{0, 1}, {0, 2}, {1, 3}, {2, 3}};
    vector<vector<int>> adj(n);
    vector<int> indeg(n, 0);
    for (auto [a, b] : before) { adj[a].push_back(b); indeg[b]++; }

    queue<int> q;
    for (int u = 0; u < n; u++) if (!indeg[u]) q.push(u);
    while (!q.empty()) {
        int u = q.front(); q.pop();
        cout << u << " ";
        for (int v : adj[u]) if (--indeg[v] == 0) q.push(v);
    }
    cout << endl;                           // 0 1 2 3

    return 0;
}


/*
┌── Template ───────────────────────────────────────────────────────────────┐
│  PATTERN 4: Dijkstra ->  min-heap {dist, node}, skip stale
│  ✔ Why? "minimum total cost" with non-negative costs
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <queue>
#include <climits>
#include <functional>
using namespace std;

int main() {

    int V = 4;
    vector<vector<pair<int, int>>> adj(V);
    adj[0] = {{1, 5}, {2, 1}};
    adj[2] = {{1, 2}, {3, 7}};
    adj[1] = {{3, 1}};

    vector<int> dist(V, INT_MAX);
    using P = pair<int, int>;
    priority_queue<P, vector<P>, greater<P>> pq;
    dist[0] = 0;
    pq.push({0, 0});
    while (!pq.empty()) {
        auto [d, u] = pq.top(); pq.pop();
        if (d > dist[u]) continue;
        for (auto [v, w] : adj[u])
            if (d + w < dist[v]) { dist[v] = d + w; pq.push({dist[v], v}); }
    }
    for (int d : dist) cout << d << " ";    // 0 3 1 4
    cout << endl;

    return 0;
}


/*
┌── Template ───────────────────────────────────────────────────────────────┐
│  PATTERN 5: DSU ->  find + unite, count groups or detect a cycle
│  ✔ Why? "are they connected?" while edges keep being added
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <numeric>
using namespace std;

vector<int> p;
int find(int x) { return p[x] == x ? x : p[x] = find(p[x]); }

int main() {

    int n = 5, groups = 5;
    p.resize(n);
    iota(p.begin(), p.end(), 0);
    for (auto [a, b] : vector<pair<int, int>>{{0, 1}, {1, 2}, {3, 4}}) {
        int ra = find(a), rb = find(b);
        if (ra != rb) { p[ra] = rb; groups--; }
    }
    cout << groups << endl;                 // 2

    return 0;
}


/*
┌── Template ───────────────────────────────────────────────────────────────┐
│  PATTERN 6: state-space BFS (hidden graph) ->  node = a STATE
│  ✔ Example: lock "0000" → target, each move turns one wheel ±1
│  ✔ Why graph? each state is a node, each move is an edge, min moves
│    = BFS
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
#include <queue>
#include <unordered_set>
using namespace std;

int main() {

    string start = "0000", target = "0202";
    unordered_set<string> dead = {"0201", "0101", "0102", "1212", "2002"};
    unordered_set<string> seen = {start};
    queue<string> q;
    q.push(start);
    int steps = 0, ans = -1;
    while (!q.empty() && ans == -1) {
        int sz = q.size();
        while (sz-- && ans == -1) {
            string s = q.front(); q.pop();
            if (s == target) { ans = steps; break; }
            for (int i = 0; i < 4; i++)
                for (int d : {1, 9}) {      // +1 or -1 (mod 10)
                    string t = s;
                    t[i] = '0' + (t[i] - '0' + d) % 10;
                    if (!dead.count(t) && !seen.count(t)) {
                        seen.insert(t);
                        q.push(t);
                    }
                }
        }
        steps++;
    }
    cout << ans << endl;                    // 6

    return 0;
}
