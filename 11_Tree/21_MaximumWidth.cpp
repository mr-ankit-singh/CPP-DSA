/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                     21.  MAXIMUM WIDTH OF BINARY TREE                     ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : BFS + heap-style index      Source : LeetCode 662
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Width of a level = distance between the leftmost and rightmost
 *    NON-null nodes, counting the null gaps in between
 *  ✔ Return the maximum width over all levels
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *                   1               index 0
 *                 /   \
 *                3     2            index 0, 1
 *               / \     \
 *              5   3     9          index 0, 1, _, 3
 *
 *        last level: 5 3 (gap) 9 → width = 3 - 0 + 1 = 4
 *        Output : 4
 *
 *  How to identify  (WHICH TREE PATTERN?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "width of a level", nulls in between count
 *  ✔ Reason  : per level → BFS. To count the GAPS, give each node a
 *    position like in a heap array (see Heap 01_Introduction):
 *        left child  = 2 * i + 1
 *        right child = 2 * i + 2
 *    width = last index - first index + 1
 *  ⚠ Indexes double every level → overflow on deep trees.
 *    Fix: subtract the level's first index before computing children.
 *  ✔ Pattern : BFS by level + index
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME      SPACE
 *   ───────────────────────────────  ────────  ──────
 *   1. BFS putting nulls in queue    O(2^H)    huge  (bad)
 *   2. BFS with {node, index}        O(N)      O(W)
 *
 *  Dry run of approach 2  (index normalised per level)
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *   level   nodes {val, idx}             first  last   width
 *   ─────   ──────────────────────────   ─────  ────   ─────
 *    0      {1,0}                        0      0      1
 *    1      {3,0} {2,1}                  0      1      2
 *    2      {5,0} {3,1} {9,3}            0      3      4  ✔
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  BFS with nulls ->  push null children too, trim nulls at both ends
│  ✔ Works but the queue can blow up (2^height) on sparse deep trees
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <queue>
#include <deque>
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

int widthWithNulls(Node* root) {
    deque<Node*> lvl = {root};
    int best = 0;
    while (!lvl.empty()) {
        while (!lvl.empty() && !lvl.front()) lvl.pop_front();  // trim
        while (!lvl.empty() && !lvl.back()) lvl.pop_back();
        if (lvl.empty()) break;
        best = max(best, (int)lvl.size());
        deque<Node*> next;
        for (Node* c : lvl) {
            next.push_back(c ? c->left : nullptr);
            next.push_back(c ? c->right : nullptr);
        }
        lvl = next;
    }
    return best;
}

int main() {

    cout << widthWithNulls(build({1, 3, 2, 5, 3, -1, 9})) << endl;   // 4

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  BFS with index (BEST) ->  {node, idx}, children 2i+1 / 2i+2
│  ✔ Subtract the first index of the level to avoid overflow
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

int widthOfBinaryTree(Node* root) {
    if (!root) return 0;
    queue<pair<Node*, unsigned long long>> q;
    q.push({root, 0});
    int best = 0;
    while (!q.empty()) {
        int sz = q.size();
        unsigned long long first = q.front().second, last = first;
        for (int i = 0; i < sz; i++) {
            auto [c, idx] = q.front(); q.pop();
            idx -= first;                   // normalise
            last = idx;
            if (c->left) q.push({c->left, 2 * idx + 1});
            if (c->right) q.push({c->right, 2 * idx + 2});
        }
        best = max(best, (int)(last + 1));
    }
    return best;
}

int main() {

    cout << widthOfBinaryTree(build({1, 3, 2, 5, 3, -1, 9})) << endl;  // 4
    cout << widthOfBinaryTree(build({1, 3, 2, 5})) << endl;            // 2
    cout << widthOfBinaryTree(build({1, 3, 2, 5, -1, -1, 9, 6, -1, 7}))
         << endl;                                                     // 7

    return 0;
}
