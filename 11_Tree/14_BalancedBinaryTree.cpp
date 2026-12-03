/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                         14.  BALANCED BINARY TREE                         ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Bottom-up with fail signal  Source : LeetCode 110
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ A tree is height-balanced if, for EVERY node, the heights of
 *    the left and right subtrees differ by at most 1
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *            3                              1
 *          /   \                          /   \
 *         9     20        true ✔         2     2        false ✘
 *              /  \                     / \
 *             15   7                   3   3
 *                                     / \
 *                                    4   4
 *                       at node 1: left height 3, right height 1
 *                       difference 2 > 1
 *
 *  How to identify  (WHICH TREE PATTERN?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "for every node, compare left and right heights"
 *  ✔ Reason  : a node needs BOTH children's heights first → bottom-up.
 *    Trick: return -1 to mean "already unbalanced", so we don't need
 *    a second variable and we stop early.
 *  ✔ Pattern : bottom-up, special return value as a fail signal
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME      SPACE
 *   ───────────────────────────────  ────────  ──────
 *   1. check every node with height  O(N^2)    O(H)
 *   2. one pass, -1 = unbalanced     O(N)      O(H)
 *
 *  Dry run of approach 2  (2nd example)
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *   node     L     R     |L-R| > 1 ?     return
 *   ──────   ──    ──    ───────────     ─────────────
 *   4, 4     0     0     no              1
 *   3 (low)  1     1     no              2
 *   3 (leaf) 0     0     no              1
 *   2 (left) 2     1     no              3
 *   2 (right)0     0     no              1
 *   1        3     1     YES  → -1       -1  → false ✔
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Brute force ->  at every node compute both heights again
│  ✔ Time O(N^2) in the worst case
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <cstdlib>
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

int height(Node* r) {
    return r ? 1 + max(height(r->left), height(r->right)) : 0;
}

bool isBalanced(Node* r) {
    if (!r) return true;
    if (abs(height(r->left) - height(r->right)) > 1) return false;
    return isBalanced(r->left) && isBalanced(r->right);
}

int main() {

    cout << boolalpha;
    cout << isBalanced(build({3, 9, 20, -1, -1, 15, 7})) << endl;      // true
    cout << isBalanced(build({1, 2, 2, 3, 3, -1, -1, 4, 4})) << endl;  // false

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  One pass (BEST) ->  return height, or -1 if any subtree failed
│  ✔ Time O(N), stops as soon as something is unbalanced
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <cstdlib>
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

int check(Node* r) {
    if (!r) return 0;
    int L = check(r->left);
    if (L == -1) return -1;                 // left already failed
    int R = check(r->right);
    if (R == -1) return -1;
    if (abs(L - R) > 1) return -1;          // fails here
    return 1 + max(L, R);
}

bool isBalanced(Node* r) { return check(r) != -1; }

int main() {

    cout << boolalpha;
    cout << isBalanced(build({3, 9, 20, -1, -1, 15, 7})) << endl;      // true
    cout << isBalanced(build({1, 2, 2, 3, 3, -1, -1, 4, 4})) << endl;  // false
    cout << isBalanced(build({})) << endl;                             // true

    return 0;
}
