/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                     18.  BINARY TREE RIGHT SIDE VIEW                      ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : BFS by level (last node)    Source : LeetCode 199
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Stand on the RIGHT side of the tree. Return the values you can
 *    see, from top to bottom (one per level).
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *                 1      ◄── see 1
 *               /   \
 *              2     3   ◄── see 3
 *               \
 *                5       ◄── see 5  (nothing on the right blocks it)
 *
 *        Output : [1, 3, 5]
 *
 *        eye ►  the RIGHTMOST node of each level is visible
 *
 *  How to identify  (WHICH TREE PATTERN?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "view", "visible", "one per level"
 *  ✔ Reason  : the visible node = the LAST node of each level.
 *    BFS by level → take the last node popped in each level.
 *    Or DFS visiting RIGHT first → the first node reached at a new
 *    depth is the visible one.
 *  ✔ Pattern : BFS by level  (left view = FIRST node of each level)
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME      SPACE
 *   ───────────────────────────────  ────────  ──────
 *   1. BFS, last node of each level  O(N)      O(W)
 *   2. DFS right-first + depth       O(N)      O(H)
 *
 *  Dry run of approach 2  (visit root, RIGHT, left)
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *   visit   depth   res.size()   new depth?   res
 *   ─────   ─────   ──────────   ──────────   ─────────
 *    1      0       0            yes          [1]
 *    3      1       1            yes          [1, 3]
 *    2      1       2            no           [1, 3]
 *    5      2       2            yes          [1, 3, 5]
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  BFS ->  when i == size-1 (last of the level), record it
│  ✔ Time O(N)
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

vector<int> rightView(Node* root) {
    vector<int> res;
    if (!root) return res;
    queue<Node*> q;
    q.push(root);
    while (!q.empty()) {
        int sz = q.size();
        for (int i = 0; i < sz; i++) {
            Node* c = q.front(); q.pop();
            if (i == sz - 1) res.push_back(c->val);     // last one
            if (c->left) q.push(c->left);
            if (c->right) q.push(c->right);
        }
    }
    return res;
}

int main() {

    for (int x : rightView(build({1, 2, 3, -1, 5}))) cout << x << " ";
    cout << endl;                           // 1 3 5

    for (int x : rightView(build({1, 2, 3, 4}))) cout << x << " ";
    cout << endl;                           // 1 3 4

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  DFS right-first ->  if depth == res.size(), this is a new level
│  ✔ Space O(H). Swap the two calls to get the LEFT view.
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

void rightDfs(Node* r, int d, vector<int>& res) {
    if (!r) return;
    if (d == (int)res.size()) res.push_back(r->val);
    rightDfs(r->right, d + 1, res);         // right first
    rightDfs(r->left, d + 1, res);
}

void leftDfs(Node* r, int d, vector<int>& res) {
    if (!r) return;
    if (d == (int)res.size()) res.push_back(r->val);
    leftDfs(r->left, d + 1, res);           // left first
    leftDfs(r->right, d + 1, res);
}

int main() {

    Node* root = build({1, 2, 3, -1, 5});
    vector<int> rv, lv;
    rightDfs(root, 0, rv);
    leftDfs(root, 0, lv);

    for (int x : rv) cout << x << " ";      // 1 3 5
    cout << endl;
    for (int x : lv) cout << x << " ";      // 1 2 5
    cout << endl;

    return 0;
}
