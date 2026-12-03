/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                   31.  LOWEST COMMON ANCESTOR IN A BST                    ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : BST navigation (split point) Source : LeetCode 235
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Same as file 24, but the tree is a BST
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *                    6
 *                 /     \
 *                2       8          LCA(2, 8) = 6
 *               / \     / \         LCA(2, 4) = 2
 *              0   4   7   9        LCA(3, 5) = 4
 *                 / \
 *                3   5
 *
 *  How to identify  (WHICH TREE PATTERN?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "LCA" + "BST"
 *  ✔ Reason  : in a BST we KNOW where p and q are:
 *        both smaller than node → both in the LEFT subtree → go left
 *        both bigger than node  → both in the RIGHT subtree → go right
 *        otherwise (one each side, or equal) → THIS is the split point
 *    So we walk ONE path down, no need to search both sides (file 24).
 *  ✔ Pattern : BST navigation
 *
 *        LCA(3, 5):
 *
 *          6   3 < 6 and 5 < 6  → go left
 *         /
 *        2     3 > 2 and 5 > 2  → go right
 *         \
 *          4   3 < 4 < 5        → split here → answer 4 ✔
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME      SPACE
 *   ───────────────────────────────  ────────  ──────
 *   1. general LCA (file 24)         O(N)      O(H)
 *   2. BST walk, iterative  (best)   O(H)      O(1)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  General LCA ->  works on any tree, ignores BST order
│  ✔ O(N): may look at every node
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
using namespace std;

struct Node {
    int val;
    Node *left, *right;
    Node(int v) : val(v), left(nullptr), right(nullptr) {}
};

Node* insert(Node* r, int x) {
    if (!r) return new Node(x);
    if (x < r->val) r->left = insert(r->left, x);
    else r->right = insert(r->right, x);
    return r;
}

Node* lca(Node* r, int p, int q) {
    if (!r || r->val == p || r->val == q) return r;
    Node* L = lca(r->left, p, q);
    Node* R = lca(r->right, p, q);
    if (L && R) return r;
    return L ? L : R;
}

int main() {

    Node* root = nullptr;
    for (int x : {6, 2, 8, 0, 4, 7, 9, 3, 5}) root = insert(root, x);
    cout << lca(root, 2, 8)->val << " " << lca(root, 2, 4)->val << " "
         << lca(root, 3, 5)->val << endl;   // 6 2 4

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  BST walk (BEST) ->  both < node: left, both > node: right, else stop
│  ✔ Time O(H), Space O(1)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
using namespace std;

struct Node {
    int val;
    Node *left, *right;
    Node(int v) : val(v), left(nullptr), right(nullptr) {}
};

Node* insert(Node* r, int x) {
    if (!r) return new Node(x);
    if (x < r->val) r->left = insert(r->left, x);
    else r->right = insert(r->right, x);
    return r;
}

Node* lcaBST(Node* r, int p, int q) {
    while (r) {
        if (p < r->val && q < r->val) r = r->left;
        else if (p > r->val && q > r->val) r = r->right;
        else return r;                      // split point
    }
    return nullptr;
}

int main() {

    Node* root = nullptr;
    for (int x : {6, 2, 8, 0, 4, 7, 9, 3, 5}) root = insert(root, x);
    cout << lcaBST(root, 2, 8)->val << endl;    // 6
    cout << lcaBST(root, 2, 4)->val << endl;    // 2
    cout << lcaBST(root, 3, 5)->val << endl;    // 4
    cout << lcaBST(root, 7, 9)->val << endl;    // 8

    return 0;
}
