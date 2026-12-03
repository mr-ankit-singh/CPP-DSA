/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║              19.  TOP VIEW  (+ BOTTOM VIEW)  OF BINARY TREE               ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : BFS + column map            Source : GFG "Top view"
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Look at the tree from ABOVE. Return the nodes you can see, from
 *    the leftmost column to the rightmost.
 *
 *  Example  (give each node a COLUMN: root 0, left -1, right +1)
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        column:   -2    -1     0    +1    +2
 *                               │
 *                               1                ◄ seen (col 0)
 *                             /   \
 *                           2       3            ◄ seen (col -1, +1)
 *                         /   \   /   \
 *                        4     5 6     7         ◄ 4, 7 seen
 *                              ▲ ▲
 *                     5 and 6 are in column 0 → hidden under 1
 *
 *        top view    : [4, 2, 1, 3, 7]
 *        bottom view : [4, 2, 6, 3, 7]   (LAST node per column;
 *                                          5 and 6 tie, later one wins)
 *
 *  How to identify  (WHICH TREE PATTERN?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "top view", "bottom view", "vertical"
 *  ✔ Reason  : each node gets a column number: left child = col - 1,
 *    right child = col + 1. From the top you see the FIRST node that
 *    appears in each column when going level by level (closest to the
 *    top) → BFS + map<column, value>, only insert if column is new.
 *  ✔ Why BFS, not DFS? DFS may reach a DEEPER node of a column first
 *    and wrongly mark it as seen.
 *  ✔ map keeps columns sorted → left to right order for free
 *  ✔ Pattern : BFS with {node, column} + map
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME          SPACE
 *   ───────────────────────────────  ────────────  ──────
 *   1. BFS + map (top view)          O(N log N)    O(N)
 *   2. BFS + map, overwrite (bottom) O(N log N)    O(N)
 *
 *  Dry run of approach 1
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *   pop {node, col}   map has col?   map after
 *   ───────────────   ────────────   ──────────────────────────────
 *   {1, 0}            no             {0:1}
 *   {2, -1}           no             {-1:2, 0:1}
 *   {3, +1}           no             {-1:2, 0:1, 1:3}
 *   {4, -2}           no             {-2:4, -1:2, 0:1, 1:3}
 *   {5, 0}            YES → skip
 *   {6, 0}            YES → skip
 *   {7, +2}           no             {-2:4, -1:2, 0:1, 1:3, 2:7}
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Top view ->  BFS with {node, col}; map[col] set only the first time
│  ✔ Time O(N log N) because of the map
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <queue>
#include <map>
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

vector<int> topView(Node* root) {
    map<int, int> seen;                     // column → value
    queue<pair<Node*, int>> q;
    if (root) q.push({root, 0});
    while (!q.empty()) {
        auto [c, col] = q.front(); q.pop();
        if (!seen.count(col)) seen[col] = c->val;   // first in column
        if (c->left) q.push({c->left, col - 1});
        if (c->right) q.push({c->right, col + 1});
    }
    vector<int> res;
    for (auto& [col, v] : seen) res.push_back(v);
    return res;
}

int main() {

    for (int x : topView(build({1, 2, 3, 4, 5, 6, 7}))) cout << x << " ";
    cout << endl;                           // 4 2 1 3 7

    for (int x : topView(build({1, 2, 3, -1, 4, -1, -1, -1, 5, -1, 6})))
        cout << x << " ";
    cout << endl;                           // 2 1 3 6

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Bottom view ->  same BFS, but ALWAYS overwrite map[col]
│  ✔ The last node seen in a column (deepest) stays
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <queue>
#include <map>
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

vector<int> bottomView(Node* root) {
    map<int, int> last;
    queue<pair<Node*, int>> q;
    if (root) q.push({root, 0});
    while (!q.empty()) {
        auto [c, col] = q.front(); q.pop();
        last[col] = c->val;                 // overwrite
        if (c->left) q.push({c->left, col - 1});
        if (c->right) q.push({c->right, col + 1});
    }
    vector<int> res;
    for (auto& [col, v] : last) res.push_back(v);
    return res;
}

int main() {

    for (int x : bottomView(build({1, 2, 3, 4, 5, 6, 7}))) cout << x << " ";
    cout << endl;                           // 4 2 6 3 7

    return 0;
}
