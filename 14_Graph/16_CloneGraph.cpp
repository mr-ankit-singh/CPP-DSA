/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                             16.  CLONE GRAPH                              ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : DFS / BFS + hash map        Source : LeetCode 133
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Given one node of a connected undirected graph, return a DEEP
 *    COPY: brand-new nodes with the same values and the same links
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        original               copy (new memory)
 *
 *        1 ─── 2                1' ─── 2'
 *        │     │       ──►      │      │
 *        4 ─── 3                4' ─── 3'
 *
 *  How to identify  (WHY GRAPH? WHICH ALGORITHM?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal    : "deep copy", "clone" a structure with links
 *  ✔ Why graph : nodes link to neighbours, and there are CYCLES
 *    (1 → 2 → 3 → 4 → 1). A naive copy would loop forever and also
 *    make duplicate copies of the same node.
 *  ✔ Algorithm : DFS / BFS + map<original, copy>. The map is BOTH the
 *    visited set AND the way to find a node's copy again.
 *
 *        map while cloning (DFS from 1):
 *
 *        clone(1): map {1→1'}         → neighbours 2, 4
 *        clone(2): map {.., 2→2'}     → neighbours 1 (in map: reuse 1'), 3
 *        clone(3): map {.., 3→3'}     → neighbours 2 (reuse), 4
 *        clone(4): map {.., 4→4'}     → neighbours 1 (reuse), 3 (reuse)
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME        SPACE
 *   ───────────────────────────────  ──────────  ──────
 *   1. DFS + unordered_map           O(V + E)    O(V)
 *   2. BFS + unordered_map           O(V + E)    O(V)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  DFS + map ->  if node already cloned return its copy, else create,
│                store in map, clone all neighbours
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <unordered_map>
using namespace std;

struct GNode {
    int val;
    vector<GNode*> nb;
    GNode(int v) : val(v) {}
};

unordered_map<GNode*, GNode*> copyOf;

GNode* clone(GNode* node) {
    if (!node) return nullptr;
    if (copyOf.count(node)) return copyOf[node];    // already cloned
    GNode* c = new GNode(node->val);
    copyOf[node] = c;                       // store BEFORE recursing
    for (GNode* n : node->nb) c->nb.push_back(clone(n));
    return c;
}

int main() {

    vector<GNode*> g;
    for (int i = 1; i <= 4; i++) g.push_back(new GNode(i));
    g[0]->nb = {g[1], g[3]};
    g[1]->nb = {g[0], g[2]};
    g[2]->nb = {g[1], g[3]};
    g[3]->nb = {g[0], g[2]};

    GNode* c = clone(g[0]);
    cout << c->val << " -> ";
    for (GNode* n : c->nb) cout << n->val << " ";   // 1 -> 2 4
    cout << endl;
    cout << boolalpha << (c != g[0]) << endl;       // true (new node)
    cout << (c->nb[0]->nb[0] == c) << endl;         // true (cycle kept)

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  BFS + map ->  clone the start, then for each popped node link the
│                copies of its neighbours
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <queue>
#include <unordered_map>
using namespace std;

struct GNode {
    int val;
    vector<GNode*> nb;
    GNode(int v) : val(v) {}
};

GNode* clone(GNode* start) {
    if (!start) return nullptr;
    unordered_map<GNode*, GNode*> mp;
    mp[start] = new GNode(start->val);
    queue<GNode*> q;
    q.push(start);
    while (!q.empty()) {
        GNode* u = q.front(); q.pop();
        for (GNode* v : u->nb) {
            if (!mp.count(v)) {
                mp[v] = new GNode(v->val);
                q.push(v);
            }
            mp[u]->nb.push_back(mp[v]);
        }
    }
    return mp[start];
}

int main() {

    vector<GNode*> g;
    for (int i = 1; i <= 4; i++) g.push_back(new GNode(i));
    g[0]->nb = {g[1], g[3]};
    g[1]->nb = {g[0], g[2]};
    g[2]->nb = {g[1], g[3]};
    g[3]->nb = {g[0], g[2]};

    GNode* c = clone(g[0]);
    GNode* three = c->nb[0]->nb[1];         // 1' → 2' → 3'
    cout << three->val << " -> ";
    for (GNode* n : three->nb) cout << n->val << " ";   // 3 -> 2 4
    cout << endl;

    return 0;
}
