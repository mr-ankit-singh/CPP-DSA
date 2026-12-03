/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                       13.  DIAMETER OF BINARY TREE                        ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Bottom-up + global answer   Source : LeetCode 543
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Diameter = number of EDGES on the longest path between ANY two
 *    nodes. The path may or may not pass through the root.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *                  1
 *                /   \
 *               2     3          longest path: 4 → 2 → 1 → 3
 *              / \                             (or 5 → 2 → 1 → 3)
 *             4   5              edges = 3  → Output : 3
 *
 *  How to identify  (WHICH TREE PATTERN?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "longest path between any two nodes"
 *  ✔ Reason  : every path has a HIGHEST node (where it turns). At that
 *    node, path length = height(left) + height(right). So compute
 *    heights bottom-up, and at each node check L + R.
 *  ✔ But the parent can only CONTINUE one side → return 1 + max(L, R)
 *    to the parent, and keep the best L + R in a separate variable.
 *  ✔ Pattern : bottom-up + GLOBAL answer
 *
 *        path through node x:
 *
 *                 x          length = L + R
 *               /   \
 *            ...     ...     returned to parent = 1 + max(L, R)
 *            L deep  R deep  (a path can't come in from both sides
 *                             AND go up to the parent)
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME      SPACE
 *   ───────────────────────────────  ────────  ──────
 *   1. at every node, call height()  O(N^2)    O(H)
 *   2. one pass: height + best       O(N)      O(H)
 *
 *  Dry run of approach 2  (h = height in nodes)
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *   node   L    R    best = max(best, L+R)    return 1 + max(L, R)
 *   ────   ──   ──   ──────────────────────   ────────────────────
 *    4     0    0    0                        1
 *    5     0    0    0                        1
 *    2     1    1    2                        2
 *    3     0    0    2                        1
 *    1     2    1    3  ✔                     3
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Brute force ->  diameter = max(L+R here, diameter(left), diameter(right))
│  ✔ height() is called again for every node → O(N^2) on skewed trees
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

int diameter(Node* r) {
    if (!r) return 0;
    int through = height(r->left) + height(r->right);
    return max({through, diameter(r->left), diameter(r->right)});
}

int main() {

    cout << diameter(build({1, 2, 3, 4, 5})) << endl;    // 3
    cout << diameter(build({1, 2})) << endl;             // 1

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  One pass (BEST) ->  return height, update best with L + R
│  ✔ Time O(N), Space O(H)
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

int height(Node* r, int& best) {
    if (!r) return 0;
    int L = height(r->left, best);
    int R = height(r->right, best);
    best = max(best, L + R);                // path that turns at r
    return 1 + max(L, R);                   // one side goes up
}

int diameter(Node* r) {
    int best = 0;
    height(r, best);
    return best;
}

int main() {

    cout << diameter(build({1, 2, 3, 4, 5})) << endl;    // 3
    cout << diameter(build({1, 2})) << endl;             // 1

    /*
       longest path does NOT pass the root here:
                1
               /
              2
             / \
            3   4
           /     \
          5       6
    */
    cout << diameter(build({1, 2, -1, 3, 4, 5, -1, -1, 6})) << endl;  // 4

    return 0;
}
