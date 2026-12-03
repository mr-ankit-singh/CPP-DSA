/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                16.  COMBINATION SUM II  (each number once)                ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Start index + skip dups     Source : LeetCode 40
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Candidates may contain DUPLICATES. Each number may be used ONCE.
 *    Return all UNIQUE combinations that sum to target.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        candidates = [10, 1, 2, 7, 6, 1, 5],  target = 8
 *        sorted     = [1, 1, 2, 5, 6, 7, 10]
 *        Output: [1,1,6]  [1,2,5]  [1,7]  [2,6]
 *
 *  How to identify  (WHY BACKTRACKING?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "all combinations" + "each number once" + duplicates
 *  ✔ Reason  : file 15 + two changes:
 *        1) each number once → recurse with i + 1
 *        2) duplicates → SORT and skip c[i] == c[i-1] at the same
 *           level (i > start), exactly like Subsets II (file 13)
 *
 *  Decision tree  (top levels only, sorted [1, 1', 2, 5, 6, 7, 10])
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *                               remain 8
 *          /           |            |           |           \
 *        +1          +1' ✘         +2          +6          +7
 *      rem 7       (same value   rem 6       rem 2       rem 1
 *    /   |   \      at this      /    \        ✘           ✘
 *  +1'  +2   +7     level)     +5 ✘   +6    (7, 10     (10 too
 *  rem6 rem5 rem0 ✔           rem 1  rem0 ✔  too big)    big)
 *   │    │   [1,7]            nothing [2,6]
 *  +6   +5                    fits
 *  rem0 ✔ rem0 ✔
 *  [1,1,6] [1,2,5]
 *
 *        (+5 at the top level gives rem 3 and nothing fits → ✘)
 *
 *        the second "1" is skipped at level 1 (it would repeat every
 *        combination that starts with 1), but USED at level 2 → [1,1,6]
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME          SPACE
 *   ───────────────────────────────  ────────────  ──────
 *   1. all subsets + set             O(2^n × n)    O(2^n)
 *   2. sort + skip dups + prune      O(2^n) worst  O(n)
 */


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Sort + skip duplicates + prune (BEST) ->  i + 1, skip same at level
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

vector<vector<int>> res;
vector<int> path;

void dfs(const vector<int>& c, int start, int remain) {
    if (remain == 0) { res.push_back(path); return; }
    for (int i = start; i < (int)c.size(); i++) {
        if (i > start && c[i] == c[i - 1]) continue;    // same level dup
        if (c[i] > remain) break;                       // prune
        path.push_back(c[i]);
        dfs(c, i + 1, remain - c[i]);                   // use once
        path.pop_back();
    }
}

int main() {

    vector<int> c = {10, 1, 2, 7, 6, 1, 5};
    sort(c.begin(), c.end());
    dfs(c, 0, 8);
    for (auto& v : res) {
        cout << "[";
        for (int i = 0; i < (int)v.size(); i++)
            cout << (i ? "," : "") << v[i];
        cout << "] ";
    }
    cout << endl;                   // [1,1,6] [1,2,5] [1,7] [2,6]

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Related: combination sum III ->  k numbers from 1..9, sum n
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

vector<int> path;

void dfs(int start, int k, int remain) {
    if ((int)path.size() == k) {
        if (remain == 0) {
            for (int x : path) cout << x;
            cout << " ";
        }
        return;
    }
    for (int d = start; d <= 9 && d <= remain; d++) {
        path.push_back(d);
        dfs(d + 1, k, remain - d);
        path.pop_back();
    }
}

int main() {

    dfs(1, 3, 9);
    cout << endl;                           // 126 135 234

    return 0;
}
