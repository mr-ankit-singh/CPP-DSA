/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                              10.  SAME TREE                               ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Two trees together          Source : LeetCode 100
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Given two binary trees, check if they are EXACTLY the same:
 *    same shape AND same values
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        p:      1         q:      1          → true
 *              /   \             /   \
 *             2     3           2     3
 *
 *        p:      1         q:      1          → false (shape differs)
 *              /                     \
 *             2                       2
 *
 *  How to identify  (WHICH TREE PATTERN?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : compare TWO trees node by node
 *  ✔ Reason  : two trees are same if roots match AND left subtrees
 *    are same AND right subtrees are same. Move through both trees
 *    TOGETHER with one recursion: solve(a, b).
 *  ✔ Pattern : "two trees together" recursion
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME      SPACE
 *   ───────────────────────────────  ────────  ──────────
 *   1. compare two traversals        O(N)      O(N)
 *      (with null markers)
 *   2. recursion on both trees       O(N)      O(H)
 *   3. BFS with a queue of pairs     O(N)      O(W)
 *
 *  Dry run of approach 2
 *  ────────────────────────────────────────────────────────────────────────────
 *     same(1,1): values equal ✔ → check left and right
 *        ├── same(2,2): equal ✔ → same(null,null) ✔, same(null,null) ✔
 *        └── same(3,3): equal ✔ → same(null,null) ✔, same(null,null) ✔
 *     → true
 *
 *     same(1,1) for 2nd example:
 *        └── same(2, null): one is null, other is not → false ✘
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Compare traversals ->  preorder WITH "#" for null, then compare
│  ✔ Without null markers, different shapes can give the same list!
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <queue>
#include <string>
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

void ser(Node* r, string& s) {
    if (!r) { s += "#,"; return; }
    s += to_string(r->val) + ",";
    ser(r->left, s);
    ser(r->right, s);
}

bool isSame(Node* p, Node* q) {
    string a, b;
    ser(p, a);
    ser(q, b);
    return a == b;
}

int main() {

    cout << boolalpha;
    cout << isSame(build({1, 2, 3}), build({1, 2, 3})) << endl;      // true
    cout << isSame(build({1, 2}), build({1, -1, 2})) << endl;        // false

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Recursion on both (BEST) ->  null checks, value check, recurse
│  ✔ Time O(N), Space O(H). Stops at the first difference.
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

bool isSame(Node* p, Node* q) {
    if (!p && !q) return true;              // both empty
    if (!p || !q) return false;             // only one empty
    if (p->val != q->val) return false;
    return isSame(p->left, q->left) && isSame(p->right, q->right);
}

int main() {

    cout << boolalpha;
    cout << isSame(build({1, 2, 3}), build({1, 2, 3})) << endl;      // true
    cout << isSame(build({1, 2}), build({1, -1, 2})) << endl;        // false
    cout << isSame(build({1, 2, 1}), build({1, 1, 2})) << endl;      // false

    return 0;
}


/*
┌── Approach 3 ─────────────────────────────────────────────────────────────┐
│  BFS with pairs ->  queue of {p, q}, compare each pair
│  ✔ No recursion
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

bool isSame(Node* p, Node* q) {
    queue<pair<Node*, Node*>> qu;
    qu.push({p, q});
    while (!qu.empty()) {
        auto [a, b] = qu.front(); qu.pop();
        if (!a && !b) continue;
        if (!a || !b || a->val != b->val) return false;
        qu.push({a->left, b->left});
        qu.push({a->right, b->right});
    }
    return true;
}

int main() {

    cout << boolalpha;
    cout << isSame(build({1, 2, 3}), build({1, 2, 3})) << endl;      // true
    cout << isSame(build({1, 2}), build({1, -1, 2})) << endl;        // false

    return 0;
}
