/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                       20.  VERTICAL ORDER TRAVERSAL                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Column + row map (sorted)   Source : LeetCode 987
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Give each node (row, col): root (0, 0), left child (row+1,
 *    col-1), right child (row+1, col+1).
 *  ✔ Return columns from left to right. Inside a column: top to
 *    bottom; if two nodes have the SAME row and col, smaller value
 *    first.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        col:     -2     -1      0     +1     +2
 *                                │
 *        row 0                   1
 *                              /   \
 *        row 1               2       3
 *                          /   \   /   \
 *        row 2            4     6 5     7
 *                               ▲ ▲
 *                     6 and 5 both at (2, 0) → sorted: 5, 6
 *
 *        Output : [[4], [2], [1, 5, 6], [3], [7]]
 *
 *  How to identify  (WHICH TREE PATTERN?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "vertical", "column by column"
 *  ✔ Reason  : we need to GROUP nodes by column, and order them by
 *    row, then by value. A nested sorted map does exactly that:
 *        map<col, map<row, multiset<value>>>
 *    Any traversal can fill it (DFS or BFS) because the map sorts.
 *  ✔ Pattern : traversal + coordinates + sorted map
 *
 *        the map after filling:
 *
 *        col -2 → row 2 → {4}
 *        col -1 → row 1 → {2}
 *        col  0 → row 0 → {1},  row 2 → {5, 6}
 *        col +1 → row 1 → {3}
 *        col +2 → row 2 → {7}
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME          SPACE
 *   ───────────────────────────────  ────────────  ──────
 *   1. collect (col,row,val), sort   O(N log N)    O(N)
 *   2. DFS + nested map / multiset   O(N log N)    O(N)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Collect + sort ->  vector of {col, row, val}, sort, then group
│  ✔ Tuple sort does col, then row, then val automatically
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <queue>
#include <tuple>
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

void collect(Node* r, int row, int col, vector<tuple<int, int, int>>& v) {
    if (!r) return;
    v.push_back({col, row, r->val});
    collect(r->left, row + 1, col - 1, v);
    collect(r->right, row + 1, col + 1, v);
}

int main() {

    vector<tuple<int, int, int>> v;
    collect(build({1, 2, 3, 4, 6, 5, 7}), 0, 0, v);
    sort(v.begin(), v.end());

    int prevCol = get<0>(v[0]);
    for (auto [col, row, val] : v) {
        if (col != prevCol) { cout << "| "; prevCol = col; }
        cout << val << " ";
    }
    cout << endl;                           // 4 | 2 | 1 5 6 | 3 | 7

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  DFS + nested map ->  map<col, map<row, multiset<val>>>
│  ✔ multiset keeps equal (row, col) values sorted
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <queue>
#include <map>
#include <set>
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

map<int, map<int, multiset<int>>> grid;

void dfs(Node* r, int row, int col) {
    if (!r) return;
    grid[col][row].insert(r->val);
    dfs(r->left, row + 1, col - 1);
    dfs(r->right, row + 1, col + 1);
}

int main() {

    dfs(build({1, 2, 3, 4, 6, 5, 7}), 0, 0);

    vector<vector<int>> res;
    for (auto& [col, rows] : grid) {
        vector<int> column;
        for (auto& [row, vals] : rows)
            column.insert(column.end(), vals.begin(), vals.end());
        res.push_back(column);
    }
    for (auto& c : res) {
        for (int x : c) cout << x << " ";
        cout << "| ";
    }
    cout << endl;                           // 4 | 2 | 1 5 6 | 3 | 7 |

    return 0;
}
