/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                 25.  ALL NODES DISTANCE K IN BINARY TREE                  ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Parent map + BFS            Source : LeetCode 863
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Given a target node and k, return all nodes that are exactly k
 *    edges away from target (up, down or sideways)
 *
 *  Example   (target = 5, k = 2)
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *                    3        ◄── 1 step from 5 (going UP)
 *                 /     \
 *               [5]      1    ◄── 5 → 3 → 1   (2 steps) ✔
 *               / \     / \
 *              6   2   0   8
 *                 / \
 *                7   4        ◄── 5 → 2 → 7, 5 → 2 → 4  (2 steps) ✔
 *
 *        Output : [7, 4, 1]
 *
 *  How to identify  (WHICH TREE PATTERN?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "distance k from a node", "spread / burn from a node"
 *  ✔ Reason  : from the target we must also go UP, but tree nodes have
 *    no parent pointer. Fix: first store parent of every node (a map).
 *    Now each node has 3 neighbours: left, right, parent → the tree is
 *    an undirected GRAPH. BFS from target, stop at level k.
 *  ✔ Pattern : parent map + BFS (tree → graph trick)
 *  ✔ Same idea: "time to burn the whole tree from a node"
 *
 *        3 neighbours of every node:
 *
 *                 parent
 *                   ▲
 *                   │
 *        left ◄── node ──► right
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME      SPACE
 *   ───────────────────────────────  ────────  ──────
 *   1. parent map + BFS              O(N)      O(N)
 *   2. build adjacency list + BFS    O(N)      O(N)
 *
 *  Dry run of approach 1
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *   level   queue                visited added
 *   ─────   ──────────────────   ─────────────────
 *     0     [5]                  5
 *     1     [6, 2, 3]            6, 2, 3       (left, right, parent)
 *     2     [7, 4, 1]            7, 4, 1       ← stop: answer
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Parent map + BFS ->  map child → parent, BFS k levels from target
│  ✔ Time O(N), Space O(N)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <queue>
#include <unordered_map>
#include <unordered_set>
using namespace std;

struct Node {
    int val;
    Node *left, *right;
    Node(int v) : val(v), left(nullptr), right(nullptr) {}
};

Node* build(const vector<int>& a) {
    if (a.empty() || a[0] == -1) return nullptr;
    Node* root = new Node(a[0]);
    queue<Node*> q;
    q.push(root);
    int i = 1, n = a.size();
    while (!q.empty() && i < n) {
        Node* cur = q.front(); q.pop();
        if (i < n && a[i] != -1) q.push(cur->left = new Node(a[i]));
        i++;
        if (i < n && a[i] != -1) q.push(cur->right = new Node(a[i]));
        i++;
    }
    return root;
}

Node* find(Node* r, int x) {
    if (!r || r->val == x) return r;
    Node* L = find(r->left, x);
    return L ? L : find(r->right, x);
}

void mapParents(Node* r, Node* par, unordered_map<Node*, Node*>& parent) {
    if (!r) return;
    parent[r] = par;
    mapParents(r->left, r, parent);
    mapParents(r->right, r, parent);
}

vector<int> distanceK(Node* root, Node* target, int k) {
    unordered_map<Node*, Node*> parent;
    mapParents(root, nullptr, parent);

    unordered_set<Node*> seen = {target};
    queue<Node*> q;
    q.push(target);
    for (int d = 0; d < k && !q.empty(); d++) {
        int sz = q.size();
        while (sz--) {
            Node* c = q.front(); q.pop();
            for (Node* nb : {c->left, c->right, parent[c]}) {
                if (nb && !seen.count(nb)) {
                    seen.insert(nb);
                    q.push(nb);
                }
            }
        }
    }
    vector<int> res;
    while (!q.empty()) { res.push_back(q.front()->val); q.pop(); }
    return res;
}

int main() {

    Node* root = build({3, 5, 1, 6, 2, 0, 8, -1, -1, 7, 4});
    for (int x : distanceK(root, find(root, 5), 2)) cout << x << " ";
    cout << endl;                           // 7 4 1

    for (int x : distanceK(root, find(root, 6), 3)) cout << x << " ";
    cout << endl;                           // 7 4 1

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Adjacency list + BFS ->  turn the tree into a real graph first
│  ✔ Same idea, using graph code (see DSA/Graph folder)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <queue>
#include <unordered_map>
#include <unordered_set>
using namespace std;

struct Node {
    int val;
    Node *left, *right;
    Node(int v) : val(v), left(nullptr), right(nullptr) {}
};

Node* build(const vector<int>& a) {
    if (a.empty() || a[0] == -1) return nullptr;
    Node* root = new Node(a[0]);
    queue<Node*> q;
    q.push(root);
    int i = 1, n = a.size();
    while (!q.empty() && i < n) {
        Node* cur = q.front(); q.pop();
        if (i < n && a[i] != -1) q.push(cur->left = new Node(a[i]));
        i++;
        if (i < n && a[i] != -1) q.push(cur->right = new Node(a[i]));
        i++;
    }
    return root;
}

unordered_map<int, vector<int>> adj;        // values are unique

void toGraph(Node* r) {
    if (!r) return;
    for (Node* c : {r->left, r->right}) {
        if (!c) continue;
        adj[r->val].push_back(c->val);
        adj[c->val].push_back(r->val);
        toGraph(c);
    }
}

int main() {

    toGraph(build({3, 5, 1, 6, 2, 0, 8, -1, -1, 7, 4}));
    int target = 5, k = 2;

    queue<int> q;
    unordered_set<int> seen = {target};
    q.push(target);
    for (int d = 0; d < k; d++) {
        int sz = q.size();
        while (sz--) {
            int u = q.front(); q.pop();
            for (int v : adj[u])
                if (!seen.count(v)) { seen.insert(v); q.push(v); }
        }
    }
    while (!q.empty()) { cout << q.front() << " "; q.pop(); }
    cout << endl;                           // 1 7 4  (same set, other order)

    return 0;
}
