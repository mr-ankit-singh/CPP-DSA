/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                     17.  ZIGZAG LEVEL ORDER TRAVERSAL                     ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : BFS by level + direction    Source : LeetCode 103
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Level order, but the direction flips every level:
 *    level 0 left → right, level 1 right → left, and so on
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *                 3          ──►   [3]
 *               /   \
 *              9     20      ◄──   [20, 9]
 *             / \   /  \
 *            4   5 15   7    ──►   [4, 5, 15, 7]
 *
 *        Output : [[3], [20, 9], [4, 5, 15, 7]]
 *
 *  How to identify  (WHICH TREE PATTERN?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "level by level" + "alternate direction"
 *  ✔ Reason  : levels → BFS with q.size() (file 16). The direction
 *    only changes how we WRITE a level, not how we visit. So fill the
 *    level from the back when going right → left.
 *  ✔ Pattern : BFS by level + a leftToRight flag
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME      SPACE
 *   ───────────────────────────────  ────────  ──────
 *   1. BFS, reverse odd levels       O(N)      O(W)
 *   2. BFS, write at index directly  O(N)      O(W)
 *   3. two stacks                    O(N)      O(W)
 *
 *  Dry run of approach 2
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *   level  flag    nodes popped     index used          level list
 *   ─────  ──────  ───────────────  ──────────────────  ────────────
 *    0     L→R     3                0                   [3]
 *    1     R→L     9, 20            9→1, 20→0           [20, 9]
 *    2     L→R     4, 5, 15, 7      0, 1, 2, 3          [4,5,15,7]
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  BFS + reverse ->  normal level, reverse it on odd levels
│  ✔ Simple. reverse() costs O(level size) → total still O(N)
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

int main() {

    Node* root = build({3, 9, 20, 4, 5, 15, 7});
    queue<Node*> q;
    q.push(root);
    bool flip = false;
    while (!q.empty()) {
        int cnt = q.size();
        vector<int> lvl;
        while (cnt--) {
            Node* c = q.front(); q.pop();
            lvl.push_back(c->val);
            if (c->left) q.push(c->left);
            if (c->right) q.push(c->right);
        }
        if (flip) reverse(lvl.begin(), lvl.end());
        flip = !flip;
        for (int x : lvl) cout << x << " ";
        cout << "| ";
    }
    cout << endl;                           // 3 | 20 9 | 4 5 15 7 |

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  BFS + direct index ->  pos = leftToRight ? i : size-1-i
│  ✔ No reverse needed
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

vector<vector<int>> zigzag(Node* root) {
    vector<vector<int>> res;
    if (!root) return res;
    queue<Node*> q;
    q.push(root);
    bool leftToRight = true;
    while (!q.empty()) {
        int sz = q.size();
        vector<int> lvl(sz);
        for (int i = 0; i < sz; i++) {
            Node* c = q.front(); q.pop();
            lvl[leftToRight ? i : sz - 1 - i] = c->val;
            if (c->left) q.push(c->left);
            if (c->right) q.push(c->right);
        }
        res.push_back(lvl);
        leftToRight = !leftToRight;
    }
    return res;
}

int main() {

    for (auto& lvl : zigzag(build({3, 9, 20, 4, 5, 15, 7}))) {
        for (int x : lvl) cout << x << " ";
        cout << "| ";
    }
    cout << endl;                           // 3 | 20 9 | 4 5 15 7 |

    return 0;
}


/*
┌── Approach 3 ─────────────────────────────────────────────────────────────┐
│  Two stacks ->  cur level in one stack, next level in the other
│  ✔ L→R level pushes left then right; R→L pushes right then left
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

int main() {

    Node* root = build({3, 9, 20, 4, 5, 15, 7});
    stack<Node*> cur, nxt;
    cur.push(root);
    bool leftToRight = true;
    while (!cur.empty()) {
        while (!cur.empty()) {
            Node* c = cur.top(); cur.pop();
            cout << c->val << " ";
            if (leftToRight) {
                if (c->left) nxt.push(c->left);
                if (c->right) nxt.push(c->right);
            } else {
                if (c->right) nxt.push(c->right);
                if (c->left) nxt.push(c->left);
            }
        }
        cout << "| ";
        swap(cur, nxt);
        leftToRight = !leftToRight;
    }
    cout << endl;                           // 3 | 20 9 | 4 5 15 7 |

    return 0;
}
