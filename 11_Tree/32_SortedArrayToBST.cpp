/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                 32.  CONVERT SORTED ARRAY TO BALANCED BST                 ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Divide and conquer (middle) Source : LeetCode 108
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Given a SORTED array, build a HEIGHT-BALANCED BST from it
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        Input : [-10, -3, 0, 5, 9]
 *
 *                  0                ◄ middle of whole array
 *                /   \
 *             -10     5             ◄ middles of each half
 *                \     \
 *                -3     9
 *
 *  How to identify  (WHICH TREE PATTERN?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "sorted array" + "balanced BST"
 *  ✔ Reason  : to be balanced, the root must split the values into
 *    two halves of (almost) equal size → the MIDDLE element. Left half
 *    builds the left subtree, right half the right subtree. Repeat.
 *    Same idea as binary search.
 *  ✔ Pattern : divide and conquer on index ranges
 *  ✔ Inserting the values one by one in order would make a SKEWED
 *    tree (height N) → that is what we avoid
 *
 *        [-10, -3, 0, 5, 9]
 *                  ▲ mid = 2 → root 0
 *        [-10, -3]       [5, 9]
 *          ▲ mid=0         ▲ mid=0
 *         -10              5
 *           [-3]             [9]
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME      SPACE
 *   ───────────────────────────────  ────────  ──────────
 *   1. insert one by one (plain BST) O(N^2)    skewed ✘
 *   2. pick middle, recurse  (best)  O(N)      O(log N)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Insert in order (what NOT to do) ->  gives a skewed tree
│  ✔ Shows why the middle trick is needed
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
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

int height(Node* r) {
    return r ? 1 + max(height(r->left), height(r->right)) : 0;
}

int main() {

    Node* root = nullptr;
    for (int x : {-10, -3, 0, 5, 9}) root = insert(root, x);
    cout << "height = " << height(root) << endl;    // height = 5 (bad)

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Middle as root (BEST) ->  build(lo, hi): mid, left half, right half
│  ✔ Time O(N), height = O(log N)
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

Node* build(const vector<int>& a, int lo, int hi) {
    if (lo > hi) return nullptr;
    int mid = lo + (hi - lo) / 2;
    Node* r = new Node(a[mid]);
    r->left = build(a, lo, mid - 1);
    r->right = build(a, mid + 1, hi);
    return r;
}

int height(Node* r) {
    return r ? 1 + max(height(r->left), height(r->right)) : 0;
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

    vector<int> a = {-10, -3, 0, 5, 9};
    Node* root = build(a, 0, a.size() - 1);
    levelPrint(root);                       // 0 -10 5 -3 9
    cout << "height = " << height(root) << endl;    // height = 3

    vector<int> big(1000);
    for (int i = 0; i < 1000; i++) big[i] = i;
    cout << height(build(big, 0, 999)) << endl;     // 10

    return 0;
}
