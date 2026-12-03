/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                     15.  BINARY TREE MAXIMUM PATH SUM                     ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Bottom-up + global answer   Source : LeetCode 124
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ A path = any sequence of connected nodes (each node used once).
 *    It does NOT need to pass the root. Return the MAX path sum.
 *  ✔ Values can be NEGATIVE
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *              -10
 *              /  \
 *             9    20             best path: 15 → 20 → 7
 *                 /  \            sum = 42  → Output : 42
 *               15    7
 *
 *  How to identify  (WHICH TREE PATTERN?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "max path", "any node to any node"
 *  ✔ Reason  : same shape as diameter (file 13). Every path turns at
 *    one highest node x. Best path through x =
 *        x->val + (best going down-left) + (best going down-right)
 *    The parent can only extend ONE side → return
 *        x->val + max(downLeft, downRight)
 *  ✔ Negative trick: if a side gives a negative sum, DON'T take it
 *    → use max(0, side)
 *  ✔ Pattern : bottom-up + GLOBAL answer
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME      SPACE
 *   ───────────────────────────────  ────────  ──────
 *   1. bottom-up + global best       O(N)      O(H)
 *
 *  Dry run
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *   node   gainL   gainR   through = val+L+R   best   return val+max(L,R)
 *   ────   ─────   ─────   ─────────────────   ────   ───────────────────
 *    9     0       0       9                   9      9
 *   15     0       0       15                  15     15
 *    7     0       0       7                   15     7
 *   20     15      7       42                  42 ✔   35
 *  -10     9       35      34                  42     25
 *
 *        gain = max(0, child's return)   ← drop negative sides
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Bottom-up + global best ->  gain(node) = val + max(0, L, R) ...
│  ✔ best = max(best, val + max(0,L) + max(0,R))
│  ✔ Time O(N), Space O(H)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <queue>
#include <climits>
#include <algorithm>
using namespace std;

struct Node {
    int val;
    Node *left, *right;
    Node(int v) : val(v), left(nullptr), right(nullptr) {}
};

// here -1000 marks "no node" because -1 can be a real value
Node* build(const vector<int>& a) {
    const int NIL = -1000;
    if (a.empty() || a[0] == NIL) return nullptr;
    Node* root = new Node(a[0]);
    queue<Node*> q;
    q.push(root);
    int i = 1, n = a.size();
    while (!q.empty() && i < n) {
        Node* cur = q.front(); q.pop();
        if (i < n && a[i] != NIL) q.push(cur->left = new Node(a[i]));
        i++;
        if (i < n && a[i] != NIL) q.push(cur->right = new Node(a[i]));
        i++;
    }
    return root;
}

int gain(Node* r, int& best) {
    if (!r) return 0;
    int L = max(0, gain(r->left, best));    // drop negative sides
    int R = max(0, gain(r->right, best));
    best = max(best, r->val + L + R);       // path turns at r
    return r->val + max(L, R);              // one side to parent
}

int maxPathSum(Node* r) {
    int best = INT_MIN;
    gain(r, best);
    return best;
}

int main() {

    const int N = -1000;
    cout << maxPathSum(build({-10, 9, 20, N, N, 15, 7})) << endl;  // 42
    cout << maxPathSum(build({1, 2, 3})) << endl;                  // 6
    cout << maxPathSum(build({-3})) << endl;                       // -3
    cout << maxPathSum(build({2, -1})) << endl;                    // 2

    return 0;
}
