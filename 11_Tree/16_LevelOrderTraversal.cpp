/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                  16.  BINARY TREE LEVEL ORDER TRAVERSAL                   ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : BFS by level                Source : LeetCode 102
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Return the values level by level, as a list of lists
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *                 3          ◄── level 0 → [3]
 *               /   \
 *              9     20      ◄── level 1 → [9, 20]
 *                   /  \
 *                 15    7    ◄── level 2 → [15, 7]
 *
 *        Output : [[3], [9, 20], [15, 7]]
 *
 *  How to identify  (WHICH TREE PATTERN?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "level by level", "each level"
 *  ✔ Reason  : a QUEUE gives nodes in the order they were found: all
 *    of level 0, then all of level 1 ... (first in, first out).
 *    To know where a level ENDS, read q.size() before the inner loop:
 *    that many nodes belong to the current level.
 *  ✔ Pattern : BFS by level  (the base of files 17 – 21)
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME      SPACE
 *   ───────────────────────────────  ────────  ──────
 *   1. DFS with a depth parameter    O(N)      O(H)
 *   2. BFS with q.size()  (best)     O(N)      O(W)
 *
 *  Dry run of approach 2
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *   queue before         size   pop & collect        push
 *   ──────────────────   ────   ──────────────────   ─────────
 *   [3]                  1      [3]                  9, 20
 *   [9, 20]              2      [9, 20]              15, 7
 *   [15, 7]              2      [15, 7]              -
 *   []                   done
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  DFS with depth ->  res[depth].push_back(val)
│  ✔ Preorder visits left before right, so each level is in order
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

void dfs(Node* r, int d, vector<vector<int>>& res) {
    if (!r) return;
    if ((int)res.size() == d) res.push_back({});    // new level
    res[d].push_back(r->val);
    dfs(r->left, d + 1, res);
    dfs(r->right, d + 1, res);
}

int main() {

    vector<vector<int>> res;
    dfs(build({3, 9, 20, -1, -1, 15, 7}), 0, res);
    for (auto& lvl : res) {
        for (int x : lvl) cout << x << " ";
        cout << "| ";
    }
    cout << endl;                           // 3 | 9 20 | 15 7 |

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  BFS by level (BEST) ->  cnt = q.size(), pop cnt nodes = one level
│  ✔ Time O(N), Space O(W) (widest level)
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

vector<vector<int>> levelOrder(Node* root) {
    vector<vector<int>> res;
    if (!root) return res;
    queue<Node*> q;
    q.push(root);
    while (!q.empty()) {
        int cnt = q.size();
        vector<int> lvl;
        while (cnt--) {
            Node* c = q.front(); q.pop();
            lvl.push_back(c->val);
            if (c->left) q.push(c->left);
            if (c->right) q.push(c->right);
        }
        res.push_back(lvl);
    }
    return res;
}

int main() {

    for (auto& lvl : levelOrder(build({3, 9, 20, -1, -1, 15, 7}))) {
        for (int x : lvl) cout << x << " ";
        cout << "| ";
    }
    cout << endl;                           // 3 | 9 20 | 15 7 |

    // bonus: average of each level
    for (auto& lvl : levelOrder(build({3, 9, 20, -1, -1, 15, 7}))) {
        double s = 0;
        for (int x : lvl) s += x;
        cout << s / lvl.size() << " ";      // 3 14.5 11
    }
    cout << endl;

    return 0;
}
