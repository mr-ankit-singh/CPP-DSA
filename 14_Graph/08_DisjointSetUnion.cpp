/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                  DISJOINT SET UNION (DSU)  /  UNION-FIND                  ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  What is DSU?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Keeps track of GROUPS (sets) that do not overlap
 *  ✔ Two operations, both almost O(1):
 *        find(x)      → which group is x in? (returns the group leader)
 *        unite(a, b)  → merge the groups of a and b
 *  ✔ Each group is a small tree; the ROOT is the leader
 *
 *  Picture
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        start: every node is its own group
 *
 *        (0)  (1)  (2)  (3)  (4)        parent = [0, 1, 2, 3, 4]
 *
 *        unite(0, 1)    unite(2, 3)    unite(1, 3)
 *
 *          0              2                 0
 *          │              │               /   \
 *          1              3              1     2
 *                                              │
 *                                              3
 *
 *        parent = [0, 0, 0, 2, 4]   → find(3): 3 → 2 → 0 → leader 0
 *        groups : {0, 1, 2, 3}  {4}
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  TWO SPEED TRICKS                                                    ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ PATH COMPRESSION (in find): point every node on the path
 *    DIRECTLY to the root
 *
 *          0                         0
 *          │                      /  │  \
 *          1        find(3)      1   2   3
 *          │       ───────►
 *          2
 *          │
 *          3
 *
 *  ✔ UNION BY RANK / SIZE (in unite): attach the SMALLER tree under
 *    the bigger one, so trees stay flat
 *
 *  ✔ With both tricks: each operation is O(α(N)) ≈ O(1)
 *    (α = inverse Ackermann, <= 4 for any real N)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  WHERE DSU IS USED                                                   ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Are a and b connected?  (after many edge additions)
 *  ✔ Count connected components
 *  ✔ Cycle detection in an undirected graph (edge inside one group)
 *  ✔ Kruskal's MST (file 09)
 *  ✔ Merge accounts / friend circles / grouping problems
 *  ✘ DSU can NOT split groups (no "delete edge") → use other tools
 *  ✘ DSU does not give the PATH, only "connected or not"
 *
 *   DSU vs DFS for connectivity
 *   ─────────────────────────────────────────────────────────────────
 *   edges come one by one (online)    → DSU
 *   graph is fixed, one question      → DFS / BFS is fine
 */


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  Basic DSU ->  find with path compression, unite by size
│  ✔ size[] also tells how big each group is
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <numeric>
using namespace std;

class DSU {
    vector<int> parent, sz;
public:
    DSU(int n) : parent(n), sz(n, 1) {
        iota(parent.begin(), parent.end(), 0);      // parent[i] = i
    }
    int find(int x) {
        if (parent[x] != x) parent[x] = find(parent[x]);   // compress
        return parent[x];
    }
    bool unite(int a, int b) {
        a = find(a); b = find(b);
        if (a == b) return false;           // already together
        if (sz[a] < sz[b]) swap(a, b);      // small under big
        parent[b] = a;
        sz[a] += sz[b];
        return true;
    }
    int size(int x) { return sz[find(x)]; }
};

int main() {

    DSU d(5);
    d.unite(0, 1);
    d.unite(2, 3);
    cout << boolalpha << (d.find(1) == d.find(3)) << endl;  // false
    d.unite(1, 3);
    cout << (d.find(1) == d.find(3)) << endl;               // true
    cout << d.size(0) << " " << d.size(4) << endl;          // 4 1
    cout << d.unite(0, 2) << endl;          // false (same group)

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Count components ->  start with V groups, each successful unite -1
│  ✔ Real-world: number of separate computer networks
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <numeric>
using namespace std;

vector<int> parent;
int find(int x) { return parent[x] == x ? x : parent[x] = find(parent[x]); }

int main() {

    int V = 7;
    parent.resize(V);
    iota(parent.begin(), parent.end(), 0);

    int groups = V;
    vector<pair<int, int>> cables = {{0, 1}, {1, 2}, {3, 4}, {5, 6}, {2, 0}};
    for (auto [a, b] : cables) {
        int ra = find(a), rb = find(b);
        if (ra != rb) { parent[ra] = rb; groups--; }
    }
    cout << "networks = " << groups << endl;    // networks = 3

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Cycle detection with DSU ->  edge (a, b) with find(a) == find(b)
│  ✔ That edge closes a loop
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <numeric>
using namespace std;

vector<int> parent;
int find(int x) { return parent[x] == x ? x : parent[x] = find(parent[x]); }

int main() {

    parent.resize(4);
    iota(parent.begin(), parent.end(), 0);

    vector<pair<int, int>> edges = {{0, 1}, {1, 2}, {2, 3}, {3, 1}};
    for (auto [a, b] : edges) {
        int ra = find(a), rb = find(b);
        if (ra == rb) {
            cout << "edge " << a << "-" << b << " makes a cycle" << endl;
            break;
        }
        parent[ra] = rb;
    }
    // edge 3-1 makes a cycle

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Path compression effect ->  parent array before and after find()
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

vector<int> parent;
int find(int x) { return parent[x] == x ? x : parent[x] = find(parent[x]); }

int main() {

    parent = {0, 0, 1, 2, 3};               // chain 4 → 3 → 2 → 1 → 0
    for (int p : parent) cout << p << " ";  // 0 0 1 2 3
    cout << endl;

    find(4);
    for (int p : parent) cout << p << " ";  // 0 0 0 0 0  (all flat)
    cout << endl;

    return 0;
}
