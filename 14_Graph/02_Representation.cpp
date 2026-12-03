/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                           GRAPH REPRESENTATION                            ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  How do we store a graph in memory?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ 3 common ways:
 *        1) adjacency MATRIX   → V × V table of 0/1 (or weights)
 *        2) adjacency LIST     → for each vertex, a list of neighbours
 *        3) EDGE LIST          → just a list of (u, v, w)
 *  ✔ Plus a 4th "hidden" one: a GRID, where neighbours are computed
 *
 *  The graph we store in every example
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *              0 ─────── 1
 *              │ \       │
 *              │   \     │          undirected, 4 vertices, 5 edges
 *              │     \   │
 *              3 ─────── 2
 *
 *        edges: 0-1, 0-2, 0-3, 1-2, 2-3
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  ADJACENCY MATRIX                                                    ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ mat[u][v] = 1 if there is an edge u-v (or the weight)
 *
 *              0   1   2   3
 *            ┌───┬───┬───┬───┐
 *          0 │ 0 │ 1 │ 1 │ 1 │
 *            ├───┼───┼───┼───┤
 *          1 │ 1 │ 0 │ 1 │ 0 │        undirected → symmetric
 *            ├───┼───┼───┼───┤        (mat[u][v] == mat[v][u])
 *          2 │ 1 │ 1 │ 0 │ 1 │
 *            ├───┼───┼───┼───┤
 *          3 │ 1 │ 0 │ 1 │ 0 │
 *            └───┴───┴───┴───┘
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  ADJACENCY LIST  (used 95% of the time)                              ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ adj[u] = vector of neighbours of u
 *
 *        adj[0] → [ 1, 2, 3 ]
 *        adj[1] → [ 0, 2 ]
 *        adj[2] → [ 0, 1, 3 ]
 *        adj[3] → [ 0, 2 ]
 *
 *  ✔ Weighted: adj[u] = vector of {neighbour, weight}
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  EDGE LIST                                                           ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        [ {0,1}, {0,2}, {0,3}, {1,2}, {2,3} ]
 *
 *  ✔ Used by Kruskal (sort edges) and Bellman-Ford (relax all edges)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   4)  GRID AS A GRAPH                                                     ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Each cell (r, c) is a node. Neighbours = up, down, left, right.
 *    No need to build adj: compute neighbours with direction arrays.
 *
 *              c-1   c   c+1
 *                  ┌───┐
 *          r-1     │ ↑ │
 *              ┌───┼───┼───┐
 *          r   │ ← │ X │ → │       dr = {-1, 1, 0, 0}
 *              └───┼───┼───┘       dc = { 0, 0,-1, 1}
 *          r+1     │ ↓ │
 *                  └───┘
 *
 *  ✔ Always check bounds: 0 <= nr < rows, 0 <= nc < cols
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   5)  WHICH ONE TO USE?                                                   ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   FEATURE               MATRIX       LIST            EDGE LIST
 *   ────────────────────  ───────────  ──────────────  ─────────────
 *   memory                O(V²)        O(V + E)        O(E)
 *   is u-v an edge?       O(1)         O(deg u)        O(E)
 *   all neighbours of u   O(V)         O(deg u)        O(E)
 *   add an edge           O(1)         O(1)            O(1)
 *   best for              dense,       sparse, BFS,    Kruskal,
 *                         Floyd        DFS, Dijkstra   Bellman-Ford
 *
 *  ✔ Default choice: adjacency LIST
 *  ⚠ Matrix with V = 10^5 needs 10^10 cells → impossible
 */


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Adjacency matrix ->  vector<vector<int>> mat(V, vector<int>(V, 0));
│  ✔ O(1) edge check, O(V²) memory
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {

    int V = 4;
    vector<vector<int>> mat(V, vector<int>(V, 0));
    vector<pair<int, int>> edges = {{0, 1}, {0, 2}, {0, 3}, {1, 2}, {2, 3}};
    for (auto [u, v] : edges) mat[u][v] = mat[v][u] = 1;

    for (int i = 0; i < V; i++) {
        for (int j = 0; j < V; j++) cout << mat[i][j] << " ";
        cout << endl;
    }
    // 0 1 1 1
    // 1 0 1 0
    // 1 1 0 1
    // 1 0 1 0
    cout << "1-3 edge? " << mat[1][3] << endl;  // 1-3 edge? 0

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Adjacency list ->  vector<vector<int>> adj(V);
│  ✔ Undirected: add BOTH directions.  Directed: only u → v
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {

    int V = 4;
    vector<vector<int>> adj(V);
    vector<pair<int, int>> edges = {{0, 1}, {0, 2}, {0, 3}, {1, 2}, {2, 3}};
    for (auto [u, v] : edges) {
        adj[u].push_back(v);
        adj[v].push_back(u);                // remove for directed
    }

    for (int u = 0; u < V; u++) {
        cout << u << " -> ";
        for (int v : adj[u]) cout << v << " ";
        cout << endl;
    }
    // 0 -> 1 2 3
    // 1 -> 0 2
    // 2 -> 0 1 3
    // 3 -> 0 2

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Weighted adjacency list ->  vector<vector<pair<int,int>>> adj(V);
│  ✔ adj[u] holds {neighbour, weight}
│  ✔ Real-world: cities with road lengths in km
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
using namespace std;

int main() {

    vector<string> city = {"Delhi", "Jaipur", "Agra"};
    vector<vector<pair<int, int>>> adj(3);
    auto road = [&](int u, int v, int km) {
        adj[u].push_back({v, km});
        adj[v].push_back({u, km});
    };
    road(0, 1, 280);
    road(0, 2, 230);
    road(1, 2, 240);

    for (int u = 0; u < 3; u++) {
        cout << city[u] << ": ";
        for (auto [v, km] : adj[u]) cout << city[v] << "(" << km << ") ";
        cout << endl;
    }
    // Delhi: Jaipur(280) Agra(230)
    // Jaipur: Delhi(280) Agra(240)
    // Agra: Delhi(230) Jaipur(240)

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Edge list ->  vector<array<int,3>> edges;  // {u, v, w}
│  ✔ Easy to sort by weight (Kruskal)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <array>
#include <algorithm>
using namespace std;

int main() {

    vector<array<int, 3>> edges = {{0, 1, 4}, {0, 2, 1}, {1, 2, 2},
                                   {2, 3, 5}, {0, 3, 7}};
    sort(edges.begin(), edges.end(),
         [](auto& a, auto& b) { return a[2] < b[2]; });

    for (auto& e : edges) cout << e[0] << "-" << e[1] << "(" << e[2] << ") ";
    cout << endl;                   // 0-2(1) 1-2(2) 0-1(4) 2-3(5) 0-3(7)

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Map-based graph ->  unordered_map<string, vector<string>>
│  ✔ When nodes are NAMES, not numbers 0..V-1
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <map>
#include <vector>
#include <string>
using namespace std;

int main() {

    map<string, vector<string>> follows;    // map → sorted printing
    follows["aman"] = {"riya", "neha"};
    follows["riya"] = {"neha"};
    follows["neha"] = {"aman"};

    for (auto& [user, list] : follows) {
        cout << user << " follows: ";
        for (auto& f : list) cout << f << " ";
        cout << endl;
    }
    // aman follows: riya neha
    // neha follows: aman
    // riya follows: neha

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Grid as a graph ->  dr / dc direction arrays + bounds check
│  ✔ Print the open neighbours of a cell
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {

    vector<string> grid = {
        "..#",
        ".#.",
        "...",
    };
    int R = grid.size(), C = grid[0].size();
    int dr[] = {-1, 1, 0, 0}, dc[] = {0, 0, -1, 1};

    int r = 1, c = 0;                       // cell (1, 0)
    cout << "open neighbours of (1,0): ";
    for (int d = 0; d < 4; d++) {
        int nr = r + dr[d], nc = c + dc[d];
        if (nr < 0 || nr >= R || nc < 0 || nc >= C) continue;  // outside
        if (grid[nr][nc] == '#') continue;                     // wall
        cout << "(" << nr << "," << nc << ") ";
    }
    cout << endl;   // open neighbours of (1,0): (0,0) (2,0)

    return 0;
}
