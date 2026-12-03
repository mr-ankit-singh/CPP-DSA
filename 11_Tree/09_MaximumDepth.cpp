/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                     09.  MAXIMUM DEPTH OF BINARY TREE                     ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Bottom-up recursion         Source : LeetCode 104
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Return the number of NODES on the longest path from the root
 *    down to the farthest leaf
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        Input  : [3, 9, 20, -1, -1, 15, 7]        Output : 3
 *
 *                 3          ◄── depth 1
 *               /   \
 *              9     20      ◄── depth 2
 *                   /  \
 *                 15    7    ◄── depth 3
 *
 *  How to identify  (WHICH TREE PATTERN?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "depth / height" of the whole tree
 *  ✔ Reason  : depth of a tree = 1 + the deeper of its two subtrees.
 *    A node can't know its depth until BOTH children answer
 *    → children first → POSTORDER, bottom-up.
 *  ✔ Pattern : bottom-up recursion   (or BFS: count the levels)
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME      SPACE
 *   ───────────────────────────────  ────────  ──────────────
 *   1. recursion (bottom-up)         O(N)      O(H) stack
 *   2. BFS, count levels             O(N)      O(W) queue
 *   3. top-down with depth param     O(N)      O(H)
 *
 *  Dry run of approach 1  (answers flow UP ▲)
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *                      3    → 1 + max(1, 2) = 3  ✔
 *                    /   \
 *     1 + max(0,0) = 1 ◄ 9     20   → 1 + max(1, 1) = 2
 *                            /  \
 *                          15    7
 *                          ▲     ▲
 *                 each = 1 + max(0, 0) = 1
 *
 *        null returns 0
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Bottom-up recursion ->  return 1 + max(depth(left), depth(right))
│  ✔ Time O(N), Space O(H)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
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

int maxDepth(Node* r) {
    if (!r) return 0;
    return 1 + max(maxDepth(r->left), maxDepth(r->right));
}

int main() {

    cout << maxDepth(build({3, 9, 20, -1, -1, 15, 7})) << endl;  // 3
    cout << maxDepth(build({1, -1, 2})) << endl;                 // 2
    cout << maxDepth(build({})) << endl;                         // 0

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  BFS ->  every finished level adds 1
│  ✔ No recursion → safe for very deep (skewed) trees
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <queue>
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

int maxDepth(Node* r) {
    if (!r) return 0;
    queue<Node*> q;
    q.push(r);
    int levels = 0;
    while (!q.empty()) {
        int cnt = q.size();
        while (cnt--) {
            Node* c = q.front(); q.pop();
            if (c->left) q.push(c->left);
            if (c->right) q.push(c->right);
        }
        levels++;                           // one level done
    }
    return levels;
}

int main() {

    cout << maxDepth(build({3, 9, 20, -1, -1, 15, 7})) << endl;  // 3
    cout << maxDepth(build({1, -1, 2})) << endl;                 // 2

    return 0;
}


/*
┌── Approach 3 ─────────────────────────────────────────────────────────────┐
│  Top-down ->  pass the current depth down, record the biggest
│  ✔ Same answer, shows the other style (info flows DOWN)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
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

int best = 0;

void go(Node* r, int depth) {
    if (!r) return;
    best = max(best, depth);
    go(r->left, depth + 1);
    go(r->right, depth + 1);
}

int main() {

    go(build({3, 9, 20, -1, -1, 15, 7}), 1);
    cout << best << endl;                   // 3

    return 0;
}
