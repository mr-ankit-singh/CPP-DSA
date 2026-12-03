/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                     24.  LOWEST COMMON ANCESTOR (LCA)                     ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Bottom-up, return a node    Source : LeetCode 236
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Given two nodes p and q, find their LOWEST common ancestor:
 *    the deepest node that has BOTH p and q in its subtree
 *    (a node counts as its own ancestor)
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *                    3
 *                 /     \
 *                5       1
 *               / \     / \
 *              6   2   0   8
 *                 / \
 *                7   4
 *
 *        LCA(5, 1) = 3       p left, q right of 3
 *        LCA(5, 4) = 5       4 is inside 5's subtree
 *        LCA(7, 4) = 2
 *
 *  How to identify  (WHICH TREE PATTERN?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "common ancestor", "where two nodes meet"
 *  ✔ Reason  : ask each subtree "did you find p or q?" (bottom-up).
 *        - node is null, p or q   → return the node itself
 *        - both sides return non-null → p and q are split here
 *                                       → THIS node is the LCA
 *        - only one side non-null     → pass that answer up
 *  ✔ Pattern : bottom-up recursion that RETURNS A NODE
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME      SPACE
 *   ───────────────────────────────  ────────  ──────
 *   1. store both root paths,        O(N)      O(N)
 *      last common node
 *   2. one bottom-up pass  (best)    O(N)      O(H)
 *
 *  Dry run of approach 2   LCA(7, 4)
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *                    3   L = 2, R = null → return 2
 *                 /     \
 *    return 2 ◄  5       1   → null (nothing found)
 *               / \
 *        null  6   2   L = 7, R = 4 → BOTH found → return 2 ✔
 *                 / \
 *                7   4    each returns itself
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Two paths ->  find root→p and root→q paths, last common node
│  ✔ Easy to understand, uses O(N) extra memory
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

bool pathTo(Node* r, int x, vector<Node*>& path) {
    if (!r) return false;
    path.push_back(r);
    if (r->val == x) return true;
    if (pathTo(r->left, x, path) || pathTo(r->right, x, path)) return true;
    path.pop_back();
    return false;
}

int lca(Node* root, int p, int q) {
    vector<Node*> a, b;
    pathTo(root, p, a);
    pathTo(root, q, b);
    int i = 0;
    while (i < (int)a.size() && i < (int)b.size() && a[i] == b[i]) i++;
    return a[i - 1]->val;
}

int main() {

    Node* root = build({3, 5, 1, 6, 2, 0, 8, -1, -1, 7, 4});
    cout << lca(root, 5, 1) << endl;        // 3
    cout << lca(root, 5, 4) << endl;        // 5
    cout << lca(root, 7, 4) << endl;        // 2

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  One bottom-up pass (BEST) ->  both sides found → I am the LCA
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

Node* lca(Node* r, int p, int q) {
    if (!r || r->val == p || r->val == q) return r;
    Node* L = lca(r->left, p, q);
    Node* R = lca(r->right, p, q);
    if (L && R) return r;                   // split here
    return L ? L : R;                       // pass the found one up
}

int main() {

    Node* root = build({3, 5, 1, 6, 2, 0, 8, -1, -1, 7, 4});
    cout << lca(root, 5, 1)->val << endl;   // 3
    cout << lca(root, 5, 4)->val << endl;   // 5
    cout << lca(root, 7, 4)->val << endl;   // 2
    cout << lca(root, 6, 8)->val << endl;   // 3

    return 0;
}
