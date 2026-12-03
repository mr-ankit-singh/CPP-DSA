/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                  28.  FLATTEN BINARY TREE TO LINKED LIST                  ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Reverse postorder / Morris  Source : LeetCode 114
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Change the tree IN PLACE into a "linked list": every node's left
 *    is null, and right points to the next node in PREORDER
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *                1                       1
 *              /   \                      \
 *             2     5                      2
 *            / \     \         ──►          \
 *           3   4     6                      3
 *                                             \
 *                                              4
 *        preorder: 1 2 3 4 5 6                  \
 *                                                5
 *                                                 \
 *                                                  6
 *
 *  How to identify  (WHICH TREE PATTERN?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "flatten", "in place", "preorder as a list"
 *  ✔ Reason  : the final list is PREORDER. If we walk in the REVERSE
 *    of preorder (right, left, root) and keep a pointer to the node
 *    done just before, we can set  node->right = prev, node->left =
 *    null  without losing anything (children are already done).
 *  ✔ O(1) space trick (Morris style): for each node with a left
 *    child, hang the right subtree under the rightmost node of the
 *    left subtree, then move left subtree to the right.
 *  ✔ Pattern : reverse postorder with a "prev" pointer
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME      SPACE
 *   ───────────────────────────────  ────────  ──────
 *   1. store preorder in a vector    O(N)      O(N)
 *   2. reverse preorder + prev       O(N)      O(H)
 *   3. Morris style, rewire          O(N)      O(1)
 *
 *  Picture of approach 3  (at node 1)
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *       1                  1                    1
 *     /   \              /                       \
 *    2     5     ──►    2           ──►           2
 *   / \     \          / \                       / \
 *  3   4     6        3   4                     3   4
 *                          \                         \
 *                           5   (5 hung under 4,      5
 *                            \   the rightmost         \
 *                             6  of the left side)      6
 *                                                then move to 2 ...
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Store preorder ->  collect nodes, then relink them one by one
│  ✔ Easy, but O(N) extra space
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

void pre(Node* r, vector<Node*>& v) {
    if (!r) return;
    v.push_back(r); pre(r->left, v); pre(r->right, v);
}

void flatten(Node* root) {
    vector<Node*> v;
    pre(root, v);
    for (int i = 0; i < (int)v.size(); i++) {
        v[i]->left = nullptr;
        v[i]->right = (i + 1 < (int)v.size()) ? v[i + 1] : nullptr;
    }
}

int main() {

    Node* root = build({1, 2, 5, 3, 4, -1, 6});
    flatten(root);
    for (Node* c = root; c; c = c->right) cout << c->val << " ";
    cout << endl;                           // 1 2 3 4 5 6

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Reverse preorder + prev ->  visit right, left, then node
│  ✔ node->right = prev; node->left = null; prev = node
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

Node* prevNode = nullptr;

void flatten(Node* r) {
    if (!r) return;
    flatten(r->right);                      // right first
    flatten(r->left);
    r->right = prevNode;
    r->left = nullptr;
    prevNode = r;
}

int main() {

    Node* root = build({1, 2, 5, 3, 4, -1, 6});
    flatten(root);
    for (Node* c = root; c; c = c->right) cout << c->val << " ";
    cout << endl;                           // 1 2 3 4 5 6

    return 0;
}


/*
┌── Approach 3 ─────────────────────────────────────────────────────────────┐
│  Morris style (BEST space) ->  rightmost of left side → hang right
│  ✔ Time O(N), Space O(1)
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

void flatten(Node* root) {
    for (Node* cur = root; cur; cur = cur->right) {
        if (cur->left) {
            Node* pre = cur->left;
            while (pre->right) pre = pre->right;    // rightmost
            pre->right = cur->right;                // hang right side
            cur->right = cur->left;                 // move left to right
            cur->left = nullptr;
        }
    }
}

int main() {

    Node* root = build({1, 2, 5, 3, 4, -1, 6});
    flatten(root);
    for (Node* c = root; c; c = c->right) cout << c->val << " ";
    cout << endl;                           // 1 2 3 4 5 6

    return 0;
}
