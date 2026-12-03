/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                    30.  KTH SMALLEST ELEMENT IN A BST                     ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Inorder with a counter      Source : LeetCode 230
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Return the kth smallest value (1-based) in a BST
 *
 *  Example   (k = 3)
 *  ────────────────────────────────────────────────────────────────────────────
 *                 5
 *               /   \
 *              3     6          inorder: 1  2  3  4  5  6
 *             / \                        1st 2nd 3rd
 *            2   4                               ▲
 *           /                              answer = 3
 *          1
 *
 *  How to identify  (WHICH TREE PATTERN?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "BST" + "kth smallest"
 *  ✔ Reason  : inorder of a BST visits values in SORTED order.
 *    So the kth node visited in inorder IS the answer. Stop as soon
 *    as we reach it (no need to visit the rest).
 *  ✔ Pattern : inorder + counter (iterative inorder stops easily)
 *  ✔ Compare with Heap file 10 (kth largest in an ARRAY): here the
 *    BST is already "sorted", so no heap is needed.
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME       SPACE
 *   ───────────────────────────────  ─────────  ──────
 *   1. full inorder into vector      O(N)       O(N)
 *   2. inorder + counter, stop early O(H + k)   O(H)
 *
 *  Dry run of approach 2  (iterative inorder, k = 3)
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *   stack (top right)   pop    count   count == k?
 *   ─────────────────   ────   ─────   ───────────
 *   [5, 3, 2, 1]        1      1       no
 *   [5, 3, 2]           2      2       no
 *   [5, 3]              3      3       YES → 3 ✔
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Full inorder ->  collect all values, return v[k-1]
│  ✔ Simple, but visits every node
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

void inorder(Node* r, vector<int>& v) {
    if (!r) return;
    inorder(r->left, v); v.push_back(r->val); inorder(r->right, v);
}

int main() {

    vector<int> v;
    inorder(build({5, 3, 6, 2, 4, -1, -1, 1}), v);
    cout << v[3 - 1] << endl;               // 3

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Iterative inorder + counter (BEST) ->  stop at the kth pop
│  ✔ Time O(H + k), Space O(H)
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

int kthSmallest(Node* cur, int k) {
    stack<Node*> st;
    while (cur || !st.empty()) {
        while (cur) { st.push(cur); cur = cur->left; }
        cur = st.top(); st.pop();
        if (--k == 0) return cur->val;      // kth visited
        cur = cur->right;
    }
    return -1;
}

int main() {

    Node* root = build({5, 3, 6, 2, 4, -1, -1, 1});
    cout << kthSmallest(root, 3) << endl;   // 3
    cout << kthSmallest(root, 1) << endl;   // 1
    cout << kthSmallest(root, 6) << endl;   // 6

    return 0;
}
