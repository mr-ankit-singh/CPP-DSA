/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                       22.  PATH SUM  (root to leaf)                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Top-down with running sum   Source : LeetCode 112
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Is there a ROOT-TO-LEAF path whose values add up to target?
 *
 *  Example   (target = 22)
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *                  5                 path: 5 → 4 → 11 → 2
 *                /   \                     5 + 4 + 11 + 2 = 22 ✔
 *               4     8
 *              /     / \
 *            11     13   4
 *           /  \          \
 *          7    2          1
 *
 *        Output : true
 *
 *  How to identify  (WHICH TREE PATTERN?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "root to leaf", "path from the root"
 *  ✔ Reason  : the sum at a node depends on what is ABOVE it (the path
 *    so far) → pass it DOWN as a parameter (top-down, preorder).
 *    Check only at a LEAF (both children null).
 *  ✔ Trick   : subtract instead of add: remaining = target - val.
 *    At a leaf, answer is remaining == 0.
 *  ✔ Pattern : top-down recursion
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME      SPACE
 *   ───────────────────────────────  ────────  ──────
 *   1. recursion, subtract target    O(N)      O(H)
 *   2. iterative stack {node, sum}   O(N)      O(H)
 *
 *  Dry run of approach 1  (remaining goes DOWN ▼)
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *                  5   rem 22-5 = 17
 *                /
 *               4      rem 17-4 = 13
 *              /
 *            11        rem 13-11 = 2
 *           /  \
 *          7    2      7: rem -5 at leaf ✘     2: rem 0 at leaf ✔
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Top-down recursion ->  hasPath(node, target - node->val)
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

bool hasPathSum(Node* r, int target) {
    if (!r) return false;
    int rem = target - r->val;
    if (!r->left && !r->right) return rem == 0;     // leaf
    return hasPathSum(r->left, rem) || hasPathSum(r->right, rem);
}

int main() {

    Node* root = build({5, 4, 8, 11, -1, 13, 4, 7, 2, -1, -1, -1, 1});
    cout << boolalpha;
    cout << hasPathSum(root, 22) << endl;   // true
    cout << hasPathSum(root, 26) << endl;   // true  (5+8+13)
    cout << hasPathSum(root, 10) << endl;   // false

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Iterative ->  stack of {node, sumSoFar}
│  ✔ Same idea without recursion
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <queue>
#include <stack>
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

bool hasPathSum(Node* root, int target) {
    if (!root) return false;
    stack<pair<Node*, int>> st;
    st.push({root, root->val});
    while (!st.empty()) {
        auto [c, sum] = st.top(); st.pop();
        if (!c->left && !c->right && sum == target) return true;
        if (c->right) st.push({c->right, sum + c->right->val});
        if (c->left) st.push({c->left, sum + c->left->val});
    }
    return false;
}

int main() {

    Node* root = build({5, 4, 8, 11, -1, 13, 4, 7, 2, -1, -1, -1, 1});
    cout << boolalpha;
    cout << hasPathSum(root, 22) << endl;   // true
    cout << hasPathSum(root, 10) << endl;   // false

    return 0;
}
