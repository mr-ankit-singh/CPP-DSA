/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║               23.  ALL ROOT-TO-LEAF PATHS  (+ PATH SUM II)                ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Top-down + backtracking     Source : LeetCode 257, 113
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Part A: print every root-to-leaf path as "1->2->5"
 *  ✔ Part B: return every root-to-leaf path whose sum == target
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *                 1
 *               /   \               paths:  1->2->5
 *              2     3                      1->3
 *               \
 *                5
 *
 *  How to identify  (WHICH TREE PATTERN?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "all paths", "every root-to-leaf path"
 *  ✔ Reason  : we carry the CURRENT PATH down (top-down). When we
 *    come back up from a child, we must remove that child from the
 *    path → BACKTRACKING (push before going down, pop after).
 *  ✔ Pattern : top-down DFS + backtracking
 *
 *        path vector while walking:
 *
 *        visit 1   → [1]
 *        visit 2   → [1, 2]
 *        visit 5   → [1, 2, 5]   leaf → save "1->2->5"
 *        back      → [1, 2]      (pop 5)
 *        back      → [1]         (pop 2)
 *        visit 3   → [1, 3]      leaf → save "1->3"
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME        SPACE
 *   ───────────────────────────────  ──────────  ──────
 *   1. pass path BY VALUE (copies)   O(N * H)    O(N*H)
 *   2. one path + backtracking       O(N * H)*   O(H)
 *        * copying the final paths costs O(H) each
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Path by value (Part A) ->  each call gets its own copy of the string
│  ✔ Simple: no need to undo anything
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

void paths(Node* r, string path, vector<string>& out) {
    if (!r) return;
    path += to_string(r->val);
    if (!r->left && !r->right) { out.push_back(path); return; }
    paths(r->left, path + "->", out);
    paths(r->right, path + "->", out);
}

int main() {

    vector<string> out;
    paths(build({1, 2, 3, -1, 5}), "", out);
    for (auto& p : out) cout << p << endl;
    // 1->2->5
    // 1->3

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Backtracking (Part B: Path Sum II) ->  push, recurse, pop
│  ✔ One shared vector → O(H) memory while walking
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

void dfs(Node* r, int rem, vector<int>& path, vector<vector<int>>& out) {
    if (!r) return;
    path.push_back(r->val);                 // choose
    rem -= r->val;
    if (!r->left && !r->right && rem == 0) out.push_back(path);
    dfs(r->left, rem, path, out);           // explore
    dfs(r->right, rem, path, out);
    path.pop_back();                        // un-choose (backtrack)
}

int main() {

    /*
                  5
                /   \
               4     8
              /     / \
            11     13   4
           /  \        / \
          7    2      5   1
    */
    Node* root = build({5, 4, 8, 11, -1, 13, 4, 7, 2, -1, -1, 5, 1});

    vector<int> path;
    vector<vector<int>> out;
    dfs(root, 22, path, out);
    for (auto& p : out) {
        for (int x : p) cout << x << " ";
        cout << endl;
    }
    // 5 4 11 2
    // 5 8 4 5

    return 0;
}
