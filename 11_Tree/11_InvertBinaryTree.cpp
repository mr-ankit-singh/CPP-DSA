/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                     11.  INVERT BINARY TREE  (MIRROR)                     ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Simple recursion / BFS      Source : LeetCode 226
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Swap the left and right child of EVERY node (mirror image)
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *              4                            4
 *            /   \                        /   \
 *           2     7        ──►           7     2
 *          / \   / \                    / \   / \
 *         1   3 6   9                  9   6 3   1
 *
 *        Input  : [4, 2, 7, 1, 3, 6, 9]
 *        Output : [4, 7, 2, 9, 6, 3, 1]
 *
 *  How to identify  (WHICH TREE PATTERN?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "do the same change at every node"
 *  ✔ Reason  : mirror of a tree = swap the children of the root, then
 *    mirror both subtrees. Each node is handled the same way, order
 *    does not matter much → any traversal works (pre / post / BFS).
 *  ✔ Pattern : visit every node once + swap
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME      SPACE
 *   ───────────────────────────────  ────────  ──────────
 *   1. recursion (swap, recurse)     O(N)      O(H)
 *   2. BFS (swap each popped node)   O(N)      O(W)
 *
 *  Dry run of approach 1
 *  ────────────────────────────────────────────────────────────────────────────
 *     step 1: at 4, swap children     step 2: at 7, swap     step 3: at 2
 *
 *              4                          4                      4
 *            /   \                      /   \                  /   \
 *           7     2                    7     2                7     2
 *          / \   / \                  / \   / \              / \   / \
 *         6   9 1   3                9   6 1   3            9   6 3   1
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Recursion ->  swap(left, right), invert both children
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

void levelPrint(Node* r) {
    queue<Node*> q;
    if (r) q.push(r);
    while (!q.empty()) {
        Node* c = q.front(); q.pop();
        cout << c->val << " ";
        if (c->left) q.push(c->left);
        if (c->right) q.push(c->right);
    }
    cout << endl;
}

Node* invert(Node* r) {
    if (!r) return nullptr;
    swap(r->left, r->right);
    invert(r->left);
    invert(r->right);
    return r;
}

int main() {

    Node* root = build({4, 2, 7, 1, 3, 6, 9});
    levelPrint(invert(root));               // 4 7 2 9 6 3 1

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  BFS ->  pop a node, swap its children, push them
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

void levelPrint(Node* r) {
    queue<Node*> q;
    if (r) q.push(r);
    while (!q.empty()) {
        Node* c = q.front(); q.pop();
        cout << c->val << " ";
        if (c->left) q.push(c->left);
        if (c->right) q.push(c->right);
    }
    cout << endl;
}

Node* invert(Node* root) {
    queue<Node*> q;
    if (root) q.push(root);
    while (!q.empty()) {
        Node* c = q.front(); q.pop();
        swap(c->left, c->right);
        if (c->left) q.push(c->left);
        if (c->right) q.push(c->right);
    }
    return root;
}

int main() {

    levelPrint(invert(build({4, 2, 7, 1, 3, 6, 9})));   // 4 7 2 9 6 3 1
    levelPrint(invert(build({2, 1, 3})));               // 2 3 1

    return 0;
}
