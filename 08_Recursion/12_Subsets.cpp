/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                         12.  SUBSETS  (power set)                         ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Pick / not-pick             Source : LeetCode 78
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Given distinct integers, return ALL possible subsets
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        nums = [1, 2, 3]
 *        Output: [] [1] [2] [3] [1,2] [1,3] [2,3] [1,2,3]   (2³ = 8)
 *
 *  How to identify  (WHY BACKTRACKING?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "return ALL subsets / power set", n small (<= 20)
 *  ✔ Reason  : every element has exactly 2 choices: IN or OUT. Make the
 *    choice for element 0, then 1, then 2 ... → a binary decision tree
 *    with 2^n leaves, each leaf = one subset.
 *
 *  Decision tree  (each level decides one element)
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *   element 1:                       []
 *                        take 1 /          \ skip 1
 *   element 2:              [1]                  []
 *                 take 2 /     \ skip    take 2 /    \ skip
 *   element 3:      [1,2]       [1]          [2]       []
 *                  /    \      /   \        /   \     /   \
 *   leaves:  [1,2,3] [1,2] [1,3]  [1]   [2,3]  [2]  [3]   []
 *
 *        path is pushed when going "take", popped when coming back
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME          SPACE
 *   ───────────────────────────────  ────────────  ──────────
 *   1. pick / not-pick recursion     O(2^n × n)    O(n) depth
 *   2. for-loop + start index        O(2^n × n)    O(n)
 *   3. iterative: double the list    O(2^n × n)    O(2^n × n)
 *   4. bitmask 0 .. 2^n - 1          O(2^n × n)    O(1) extra
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Pick / not-pick ->  take a[i], recurse, undo; skip a[i], recurse
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

vector<vector<int>> res;
vector<int> path;

void dfs(const vector<int>& a, int i) {
    if (i == (int)a.size()) { res.push_back(path); return; }
    path.push_back(a[i]);                   // take
    dfs(a, i + 1);
    path.pop_back();                        // undo
    dfs(a, i + 1);                          // skip
}

int main() {

    dfs({1, 2, 3}, 0);
    for (auto& s : res) {
        cout << "[";
        for (int x : s) cout << x;
        cout << "] ";
    }
    cout << endl;       // [123] [12] [13] [1] [23] [2] [3] []

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  For-loop + start index ->  every node of the tree is a subset
│
│                    []
│           /        |       \
│         [1]       [2]      [3]
│        /   \       |
│     [1,2] [1,3]  [2,3]
│       |
│    [1,2,3]
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

vector<vector<int>> res;
vector<int> path;

void dfs(const vector<int>& a, int start) {
    res.push_back(path);                    // save at EVERY node
    for (int i = start; i < (int)a.size(); i++) {
        path.push_back(a[i]);
        dfs(a, i + 1);
        path.pop_back();
    }
}

int main() {

    dfs({1, 2, 3}, 0);
    for (auto& s : res) {
        cout << "[";
        for (int x : s) cout << x;
        cout << "] ";
    }
    cout << endl;       // [] [1] [12] [123] [13] [2] [23] [3]

    return 0;
}


/*
┌── Approach 3 ─────────────────────────────────────────────────────────────┐
│  Iterative doubling ->  for each new x, copy all subsets and add x
│
│        start      : []
│        add 1      : [] [1]
│        add 2      : [] [1] [2] [1,2]
│        add 3      : [] [1] [2] [1,2] [3] [1,3] [2,3] [1,2,3]
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {

    vector<int> a = {1, 2, 3};
    vector<vector<int>> res = {{}};
    for (int x : a) {
        int sz = res.size();
        for (int i = 0; i < sz; i++) {
            res.push_back(res[i]);
            res.back().push_back(x);
        }
    }
    for (auto& s : res) {
        cout << "[";
        for (int x : s) cout << x;
        cout << "] ";
    }
    cout << endl;       // [] [1] [2] [12] [3] [13] [23] [123]

    return 0;
}


/*
┌── Approach 4 ─────────────────────────────────────────────────────────────┐
│  Bitmask ->  bit i of mask says "take a[i]"
│
│        mask  binary  subset
│        0     000     []
│        5     101     [1, 3]
│        7     111     [1, 2, 3]
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {

    vector<int> a = {1, 2, 3};
    int n = a.size();
    for (int mask = 0; mask < (1 << n); mask++) {
        cout << "[";
        for (int i = 0; i < n; i++) if (mask & (1 << i)) cout << a[i];
        cout << "] ";
    }
    cout << endl;       // [] [1] [2] [12] [3] [13] [23] [123]

    return 0;
}
