/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                      33.  INORDER SUCCESSOR IN A BST                      ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : BST navigation + candidate  Source : LeetCode 285
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Given a node p in a BST, return the next node in inorder
 *    (= the smallest value BIGGER than p). Return null if none.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *                   20
 *                 /    \
 *               8       22         successor(8)  = 10
 *              / \                 successor(10) = 12
 *             4   12               successor(14) = 20
 *                /  \              successor(22) = none
 *              10    14
 *
 *  How to identify  (WHICH TREE PATTERN?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "next bigger", "successor", "ceil(x + 1)" in a BST
 *  ✔ Reason  : walk down from the root like a search for p:
 *        node > p  → node COULD be the answer (remember it), but a
 *                    smaller candidate may be on the LEFT → go left
 *        node <= p → answer must be on the RIGHT → go right
 *    The last remembered candidate is the answer.
 *  ✔ Pattern : BST navigation with a candidate (like ceil in file 04)
 *
 *        successor(14):
 *
 *          20   20 > 14 → candidate = 20, go left
 *         /
 *        8      8 <= 14 → go right
 *         \
 *          12   12 <= 14 → go right
 *            \
 *            14  14 <= 14 → go right → null → answer 20 ✔
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME      SPACE
 *   ───────────────────────────────  ────────  ──────
 *   1. full inorder, find next       O(N)      O(N)
 *   2. walk with candidate  (best)   O(H)      O(1)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Full inorder ->  list all nodes, return the one after p
│  ✔ Works on any binary tree, but O(N)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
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

void inorder(Node* r, vector<int>& v) {
    if (!r) return;
    inorder(r->left, v); v.push_back(r->val); inorder(r->right, v);
}

int main() {

    Node* root = nullptr;
    for (int x : {20, 8, 22, 4, 12, 10, 14}) root = insert(root, x);
    vector<int> v;
    inorder(root, v);                       // 4 8 10 12 14 20 22
    for (int p : {8, 14, 22}) {
        int ans = -1;
        for (int i = 0; i + 1 < (int)v.size(); i++)
            if (v[i] == p) ans = v[i + 1];
        cout << ans << " ";                 // 10 20 -1
    }
    cout << endl;

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Walk with candidate (BEST) ->  node > p: remember + left, else right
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

Node* successor(Node* r, int p) {
    Node* ans = nullptr;
    while (r) {
        if (r->val > p) { ans = r; r = r->left; }   // candidate
        else r = r->right;
    }
    return ans;
}

Node* predecessor(Node* r, int p) {         // mirror image
    Node* ans = nullptr;
    while (r) {
        if (r->val < p) { ans = r; r = r->right; }
        else r = r->left;
    }
    return ans;
}

int main() {

    Node* root = nullptr;
    for (int x : {20, 8, 22, 4, 12, 10, 14}) root = insert(root, x);

    for (int p : {8, 10, 14}) cout << successor(root, p)->val << " ";
    cout << endl;                                       // 10 12 20
    cout << (successor(root, 22) == nullptr) << endl;   // 1
    cout << predecessor(root, 10)->val << endl;         // 8

    return 0;
}
