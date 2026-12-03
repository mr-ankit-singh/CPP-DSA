/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                            12.  SYMMETRIC TREE                            ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Two trees together (mirror) Source : LeetCode 101
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Check if the tree is a mirror of itself (symmetric around the
 *    center line)
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *             1        │                   1
 *           /   \      │                 /   \
 *          2     2     │ ◄ mirror       2     2
 *         / \   / \    │   line          \     \
 *        3   4 4   3   │                  3     3
 *
 *           true ✔                       false ✘
 *
 *  How to identify  (WHICH TREE PATTERN?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "mirror", "symmetric"
 *  ✔ Reason  : tree is symmetric if its LEFT subtree is a mirror of
 *    its RIGHT subtree. Two subtrees a, b are mirrors if:
 *        a->val == b->val
 *        a->left  mirrors b->right     (outer pair)
 *        a->right mirrors b->left      (inner pair)
 *    → compare two trees at once, but CROSSED (file 10 with a twist)
 *  ✔ Pattern : "two trees together" recursion
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME      SPACE
 *   ───────────────────────────────  ────────  ──────────
 *   1. invert a copy + same tree     O(N)      O(N)
 *   2. mirror recursion  (best)      O(N)      O(H)
 *   3. BFS with pairs                O(N)      O(W)
 *
 *  Dry run of approach 2
 *  ────────────────────────────────────────────────────────────────────────────
 *     mirror(2, 2)        values 2 == 2 ✔
 *        ├── outer: mirror(3, 3) ✔     (left.left  vs right.right)
 *        └── inner: mirror(4, 4) ✔     (left.right vs right.left)
 *     → true
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Copy + invert + compare ->  symmetric if tree == mirror(tree)
│  ✔ Easy to think, but uses O(N) extra memory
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

Node* mirrorCopy(Node* r) {
    if (!r) return nullptr;
    Node* c = new Node(r->val);
    c->left = mirrorCopy(r->right);
    c->right = mirrorCopy(r->left);
    return c;
}

bool same(Node* a, Node* b) {
    if (!a || !b) return a == b;
    return a->val == b->val && same(a->left, b->left) &&
           same(a->right, b->right);
}

int main() {

    Node* t1 = build({1, 2, 2, 3, 4, 4, 3});
    Node* t2 = build({1, 2, 2, -1, 3, -1, 3});
    cout << boolalpha << same(t1, mirrorCopy(t1)) << endl;  // true
    cout << same(t2, mirrorCopy(t2)) << endl;               // false

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Mirror recursion (BEST) ->  isMirror(a, b): outer + inner pairs
│  ✔ Time O(N), Space O(H)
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

bool isMirror(Node* a, Node* b) {
    if (!a || !b) return a == b;
    return a->val == b->val &&
           isMirror(a->left, b->right) &&   // outer
           isMirror(a->right, b->left);     // inner
}

bool isSymmetric(Node* r) { return !r || isMirror(r->left, r->right); }

int main() {

    cout << boolalpha;
    cout << isSymmetric(build({1, 2, 2, 3, 4, 4, 3})) << endl;     // true
    cout << isSymmetric(build({1, 2, 2, -1, 3, -1, 3})) << endl;   // false

    return 0;
}


/*
┌── Approach 3 ─────────────────────────────────────────────────────────────┐
│  BFS with pairs ->  push (left, right); then (outer), (inner) pairs
│  ✔ No recursion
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

bool isSymmetric(Node* r) {
    if (!r) return true;
    queue<pair<Node*, Node*>> q;
    q.push({r->left, r->right});
    while (!q.empty()) {
        auto [a, b] = q.front(); q.pop();
        if (!a && !b) continue;
        if (!a || !b || a->val != b->val) return false;
        q.push({a->left, b->right});
        q.push({a->right, b->left});
    }
    return true;
}

int main() {

    cout << boolalpha;
    cout << isSymmetric(build({1, 2, 2, 3, 4, 4, 3})) << endl;     // true
    cout << isSymmetric(build({1, 2, 2, -1, 3, -1, 3})) << endl;   // false

    return 0;
}
