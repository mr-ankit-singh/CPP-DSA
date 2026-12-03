/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                    13.  SUBSETS II  (with duplicates)                     ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Sort + skip same value      Source : LeetCode 90
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ nums may contain DUPLICATES. Return all subsets WITHOUT duplicate
 *    subsets.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        nums = [1, 2, 2]
 *        Output: [] [1] [1,2] [1,2,2] [2] [2,2]          (6, not 8)
 *
 *  How to identify  (WHY BACKTRACKING?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "all subsets" + "may contain duplicates" + "no
 *    duplicate subsets"
 *  ✔ Reason  : same tree as file 12, but two equal numbers would
 *    create the SAME branch twice. SORT first, then in the for-loop
 *    style skip a[i] if it equals a[i-1] AT THE SAME LEVEL
 *    (i > start). Deeper levels may still use the second 2.
 *
 *  Decision tree  (sorted [1, 2, 2], for-loop style)
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *                            []
 *              /              |               \
 *            [1]             [2]              [2] ✘ skip
 *          /     \            |               (same value, same level)
 *       [1,2]   [1,2] ✘      [2,2]
 *         |      skip
 *      [1,2,2]
 *
 *        kept nodes: [] [1] [1,2] [1,2,2] [2] [2,2]   ✔
 *
 *  ✔ WHY "i > start" and not "i > 0"? At a DEEPER level, the second 2
 *    is allowed (it makes [2,2]). We only skip a repeat among the
 *    SIBLINGS of one node.
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME          SPACE
 *   ───────────────────────────────  ────────────  ──────────
 *   1. all subsets + set to dedupe   O(2^n n log)  O(2^n × n)
 *   2. sort + skip duplicates        O(2^n × n)    O(n)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Generate all + set ->  sorted subsets in a set remove duplicates
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <set>
#include <algorithm>
using namespace std;

int main() {

    vector<int> a = {2, 1, 2};
    sort(a.begin(), a.end());
    set<vector<int>> st;
    int n = a.size();
    for (int mask = 0; mask < (1 << n); mask++) {
        vector<int> s;
        for (int i = 0; i < n; i++) if (mask >> i & 1) s.push_back(a[i]);
        st.insert(s);
    }
    for (auto& s : st) {
        cout << "[";
        for (int x : s) cout << x;
        cout << "] ";
    }
    cout << endl;       // [] [1] [12] [122] [2] [22]

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Sort + skip (BEST) ->  if (i > start && a[i] == a[i-1]) continue
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

vector<vector<int>> res;
vector<int> path;

void dfs(const vector<int>& a, int start) {
    res.push_back(path);
    for (int i = start; i < (int)a.size(); i++) {
        if (i > start && a[i] == a[i - 1]) continue;    // same level dup
        path.push_back(a[i]);
        dfs(a, i + 1);
        path.pop_back();
    }
}

int main() {

    vector<int> a = {2, 1, 2};
    sort(a.begin(), a.end());               // must sort first
    dfs(a, 0);
    for (auto& s : res) {
        cout << "[";
        for (int x : s) cout << x;
        cout << "] ";
    }
    cout << endl;       // [] [1] [12] [122] [2] [22]

    return 0;
}
