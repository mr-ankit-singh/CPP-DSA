/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                18.  COURSE SCHEDULE  (can you finish all?)                ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Directed cycle detection    Source : LeetCode 207
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ numCourses courses (0..n-1). prerequisites[i] = [a, b] means
 *    "to take a, you must first take b". Can you finish ALL courses?
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        n = 2, pre = [[1, 0]]            0 ──► 1        → true ✔
 *
 *        n = 2, pre = [[1, 0], [0, 1]]    0 ──► 1
 *                                         ▲     │        → false ✘
 *                                         └─────┘        (each needs
 *                                                         the other)
 *
 *  How to identify  (WHY GRAPH? WHICH ALGORITHM?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal    : "prerequisites", "must do b before a", "dependencies"
 *  ✔ Why graph : courses = nodes, "b before a" = directed edge b → a
 *  ✔ Algorithm : all courses can be finished ⇔ NO CYCLE in the graph
 *        → Kahn's topological sort: if it outputs all n courses ✔
 *        → or DFS with 3 colours: a GRAY node reached = cycle ✘
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME        SPACE
 *   ───────────────────────────────  ──────────  ──────────
 *   1. Kahn's BFS (in-degree)        O(V + E)    O(V + E)
 *   2. DFS 3 colours                 O(V + E)    O(V + E)
 *
 *  Dry run of approach 1   n = 4, pre = [[1,0], [2,0], [3,1], [3,2]]
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        0 ──► 1 ──► 3          in-degree: 0:0  1:1  2:1  3:2
 *        │           ▲
 *        └──► 2 ─────┘
 *
 *   queue   pop   decrease                 taken
 *   ─────   ───   ──────────────────────   ─────
 *   [0]     0     1:0 push, 2:0 push       1
 *   [1,2]   1     3:1                      2
 *   [2]     2     3:0 push                 3
 *   [3]     3     -                        4 == n → true ✔
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Kahn's BFS ->  take courses with in-degree 0; count how many
│  ✔ count == n → possible
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <queue>
using namespace std;

bool canFinish(int n, const vector<vector<int>>& pre) {
    vector<vector<int>> adj(n);
    vector<int> indeg(n, 0);
    for (auto& p : pre) { adj[p[1]].push_back(p[0]); indeg[p[0]]++; }

    queue<int> q;
    for (int u = 0; u < n; u++) if (indeg[u] == 0) q.push(u);
    int taken = 0;
    while (!q.empty()) {
        int u = q.front(); q.pop();
        taken++;
        for (int v : adj[u]) if (--indeg[v] == 0) q.push(v);
    }
    return taken == n;
}

int main() {

    cout << boolalpha;
    cout << canFinish(2, {{1, 0}}) << endl;                         // true
    cout << canFinish(2, {{1, 0}, {0, 1}}) << endl;                 // false
    cout << canFinish(4, {{1, 0}, {2, 0}, {3, 1}, {3, 2}}) << endl; // true

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  DFS 3 colours ->  0 white, 1 gray (on path), 2 black (done)
│  ✔ Reaching a gray node = cycle → impossible
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

vector<vector<int>> adj;
vector<int> state;

bool hasCycle(int u) {
    state[u] = 1;
    for (int v : adj[u]) {
        if (state[v] == 1) return true;
        if (state[v] == 0 && hasCycle(v)) return true;
    }
    state[u] = 2;
    return false;
}

bool canFinish(int n, const vector<vector<int>>& pre) {
    adj.assign(n, {});
    for (auto& p : pre) adj[p[1]].push_back(p[0]);
    state.assign(n, 0);
    for (int u = 0; u < n; u++)
        if (state[u] == 0 && hasCycle(u)) return false;
    return true;
}

int main() {

    cout << boolalpha;
    cout << canFinish(2, {{1, 0}}) << endl;                 // true
    cout << canFinish(2, {{1, 0}, {0, 1}}) << endl;         // false
    cout << canFinish(3, {{1, 0}, {2, 1}, {0, 2}}) << endl; // false

    return 0;
}
