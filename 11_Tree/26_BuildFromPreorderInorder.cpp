/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                 26.  BUILD TREE FROM PREORDER AND INORDER                 ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Divide by root index        Source : LeetCode 105
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Given preorder and inorder traversals (all values unique),
 *    rebuild the tree
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        preorder = [3, 9, 20, 15, 7]
 *        inorder  = [9, 3, 15, 20, 7]
 *
 *                 3
 *               /   \
 *              9     20
 *                   /  \
 *                 15    7
 *
 *  How to identify  (WHICH TREE PATTERN?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "construct / build the tree from traversals"
 *  ✔ Reason  : two facts:
 *        1) preorder[0] is ALWAYS the root
 *        2) in inorder, everything LEFT of the root is the left
 *           subtree, everything RIGHT is the right subtree
 *    So: take root from preorder, find it in inorder, split, recurse
 *    on both halves → divide and conquer.
 *  ✔ Pattern : recursion on index ranges + hash map for fast lookup
 *
 *        preorder:  [ 3 | 9 | 20 15 7 ]
 *                     ▲   ▲   └─right─┘
 *                   root left
 *
 *        inorder :  [ 9 | 3 | 15 20 7 ]
 *                   left root └─right─┘
 *                   size 1 → so left part of preorder has 1 item
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME      SPACE
 *   ───────────────────────────────  ────────  ──────
 *   1. linear search for root        O(N^2)    O(H)
 *   2. hash map value → inorder idx  O(N)      O(N)
 *
 *  Dry run of approach 2
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *   call                       root   inorder idx   left size
 *   ─────────────────────────  ────   ───────────   ─────────
 *   build(pre 0..4, in 0..4)   3      1             1
 *     build(pre 1..1, in 0..0) 9      0             0   (leaf)
 *     build(pre 2..4, in 2..4) 20     3             1
 *       build(pre 3..3, ...)   15     2             leaf
 *       build(pre 4..4, ...)   7      4             leaf
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Linear search ->  find root in inorder with a loop
│  ✔ O(N^2) for a skewed tree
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

Node* build(const vector<int>& pre, int ps, int pe,
            const vector<int>& in, int is, int ie) {
    if (ps > pe) return nullptr;
    Node* root = new Node(pre[ps]);
    int k = is;
    while (in[k] != pre[ps]) k++;           // O(N) search
    int leftSize = k - is;
    root->left = build(pre, ps + 1, ps + leftSize, in, is, k - 1);
    root->right = build(pre, ps + leftSize + 1, pe, in, k + 1, ie);
    return root;
}

void levelPrint(Node* r) {
    queue<Node*> q;
    q.push(r);
    while (!q.empty()) {
        Node* c = q.front(); q.pop();
        cout << c->val << " ";
        if (c->left) q.push(c->left);
        if (c->right) q.push(c->right);
    }
    cout << endl;
}

int main() {

    vector<int> pre = {3, 9, 20, 15, 7}, in = {9, 3, 15, 20, 7};
    levelPrint(build(pre, 0, 4, in, 0, 4));     // 3 9 20 15 7

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Hash map (BEST) ->  pos[value] = index in inorder, preIdx moves on
│  ✔ Time O(N), Space O(N)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <queue>
#include <unordered_map>
using namespace std;

struct Node {
    int val;
    Node *left, *right;
    Node(int v) : val(v), left(nullptr), right(nullptr) {}
};

class Builder {
    unordered_map<int, int> pos;
    const vector<int>& pre;
    int preIdx = 0;

    Node* go(int lo, int hi) {              // inorder range
        if (lo > hi) return nullptr;
        Node* root = new Node(pre[preIdx++]);
        int k = pos[root->val];
        root->left = go(lo, k - 1);         // left FIRST (preorder)
        root->right = go(k + 1, hi);
        return root;
    }

public:
    Builder(const vector<int>& p, const vector<int>& in) : pre(p) {
        for (int i = 0; i < (int)in.size(); i++) pos[in[i]] = i;
    }
    Node* build() { return go(0, pre.size() - 1); }
};

void postorder(Node* r) {
    if (!r) return;
    postorder(r->left); postorder(r->right); cout << r->val << " ";
}

int main() {

    vector<int> pre = {3, 9, 20, 15, 7}, in = {9, 3, 15, 20, 7};
    Builder b(pre, in);
    postorder(b.build());                   // 9 15 7 20 3
    cout << endl;

    return 0;
}
