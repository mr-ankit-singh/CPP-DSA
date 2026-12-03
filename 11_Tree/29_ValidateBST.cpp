/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                     29.  VALIDATE BINARY SEARCH TREE                      ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Top-down range / inorder    Source : LeetCode 98
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Check if a binary tree is a valid BST:
 *        every node in the left subtree  <  node
 *        every node in the right subtree >  node
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *            5                         5
 *          /   \                     /   \
 *         1     7     true ✔        1     7     false ✘
 *              / \                       / \
 *             6   8                     4   8
 *                                       ▲
 *                     4 < 7 is fine locally, BUT 4 is in the RIGHT
 *                     subtree of 5, so it must be > 5 → invalid
 *
 *  How to identify  (WHICH TREE PATTERN?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "valid BST", "is it a BST"
 *  ✔ Trap    : checking only node vs its children is WRONG (see 4)
 *  ✔ Reason 1 (top-down range): each node must lie in a range
 *    (low, high) that comes from its ANCESTORS. Going left → high =
 *    node's value; going right → low = node's value.
 *  ✔ Reason 2 (inorder): inorder of a BST is strictly increasing.
 *  ✔ Pattern : top-down with (min, max)   or   inorder + prev
 *
 *        allowed range of every node (2nd tree):
 *
 *                    5  (-inf, +inf)
 *                  /   \
 *     (-inf, 5)   1     7   (5, +inf)
 *                      / \
 *            (5, 7)   4   8   (7, +inf)
 *                     ▲
 *                 4 is NOT in (5, 7) → false ✘
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME      SPACE
 *   ───────────────────────────────  ────────  ──────
 *   1. inorder into vector, check    O(N)      O(N)
 *   2. range (low, high) recursion   O(N)      O(H)
 *   3. inorder with prev pointer     O(N)      O(H)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Inorder to vector ->  valid if the list is strictly increasing
│  ✔ Simple, O(N) extra memory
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

bool isValidBST(Node* root) {
    vector<int> v;
    inorder(root, v);
    for (int i = 1; i < (int)v.size(); i++)
        if (v[i] <= v[i - 1]) return false;
    return true;
}

int main() {

    cout << boolalpha;
    cout << isValidBST(build({5, 1, 7, -1, -1, 6, 8})) << endl;   // true
    cout << isValidBST(build({5, 1, 7, -1, -1, 4, 8})) << endl;   // false

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Range recursion (BEST) ->  valid(node, low, high)
│  ✔ long long bounds so that INT_MIN / INT_MAX values still work
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <queue>
#include <climits>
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

bool valid(Node* r, long long low, long long high) {
    if (!r) return true;
    if (r->val <= low || r->val >= high) return false;
    return valid(r->left, low, r->val) && valid(r->right, r->val, high);
}

bool isValidBST(Node* root) { return valid(root, LLONG_MIN, LLONG_MAX); }

int main() {

    cout << boolalpha;
    cout << isValidBST(build({5, 1, 7, -1, -1, 6, 8})) << endl;   // true
    cout << isValidBST(build({5, 1, 7, -1, -1, 4, 8})) << endl;   // false
    cout << isValidBST(build({2, 2, 2})) << endl;                 // false

    return 0;
}


/*
┌── Approach 3 ─────────────────────────────────────────────────────────────┐
│  Inorder with prev ->  compare each node with the one visited before
│  ✔ O(H) space, stops at the first problem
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

bool inorderCheck(Node* r) {
    if (!r) return true;
    if (!inorderCheck(r->left)) return false;
    if (prevNode && r->val <= prevNode->val) return false;
    prevNode = r;
    return inorderCheck(r->right);
}

int main() {

    cout << boolalpha;
    cout << inorderCheck(build({5, 1, 7, -1, -1, 6, 8})) << endl;  // true
    prevNode = nullptr;
    cout << inorderCheck(build({5, 1, 7, -1, -1, 4, 8})) << endl;  // false

    return 0;
}
