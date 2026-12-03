/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                   15.  COMBINATION SUM  (reuse allowed)                   ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Start index + prune         Source : LeetCode 39
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Distinct candidates, a target. Return all UNIQUE combinations that
 *    sum to target. A number may be used ANY number of times.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        candidates = [2, 3, 6, 7],  target = 7
 *        Output: [2, 2, 3]  [7]
 *
 *  How to identify  (WHY BACKTRACKING?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "all combinations that sum to target"
 *  ✔ Reason  : build the combination one number at a time. To avoid
 *    [2,3,2] and [3,2,2] (same combination), only pick numbers at or
 *    AFTER the current index (start index). Reuse allowed → recurse
 *    with i (not i + 1).
 *  ✔ Prune: if the remaining target < 0 (or the sorted candidate is
 *    too big) → stop this branch.
 *
 *  Decision tree  (remain = what we still need)
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *                                 remain 7
 *               /             /            \            \
 *            +2             +3             +6            +7
 *          remain 5       remain 4       remain 1      remain 0 ✔ [7]
 *         /    |    \      /    \           │
 *       +2    +3    +6✘  +3    +6✘         +6✘ ...
 *     rem 3  rem 2       rem 1           (all > 1: cut)
 *     /  \     │           │
 *   +2   +3   +3✘         +3✘
 *  rem1 rem0✔ (3>2)      (3>1)
 *   │   [2,2,3]
 *  +2✘ (2>1)
 *
 *        ✔ = answer   ✘ = pruned (number bigger than remain)
 *        start index: under "+3" we never go back to +2
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME                SPACE
 *   ───────────────────────────────  ──────────────────  ──────────
 *   1. backtracking + start index    O(n^(target/min))   O(target)
 *   2. same + sort + break (prune)   much faster         O(target)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Backtracking ->  start index, recurse with i (reuse), stop at <0
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

vector<int> path;

void dfs(const vector<int>& c, int start, int remain) {
    if (remain < 0) return;                 // overshoot
    if (remain == 0) {
        for (int x : path) cout << x << " ";
        cout << "| ";
        return;
    }
    for (int i = start; i < (int)c.size(); i++) {
        path.push_back(c[i]);
        dfs(c, i, remain - c[i]);           // i → same number again OK
        path.pop_back();
    }
}

int main() {

    dfs({2, 3, 6, 7}, 0, 7);
    cout << endl;                           // 2 2 3 | 7 |

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Sorted + break (BEST) ->  once c[i] > remain, all later ones are too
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
        if (c[i] > remain) break;           // prune the whole rest
        path.push_back(c[i]);
        dfs(c, i, remain - c[i]);
        path.pop_back();
    }
}

int main() {

    vector<int> c = {8, 2, 3, 5};
    sort(c.begin(), c.end());
    dfs(c, 0, 8);
    for (auto& v : res) {
        for (int x : v) cout << x << " ";
        cout << "| ";
    }
    cout << endl;               // 2 2 2 2 | 2 3 3 | 3 5 | 8 |

    return 0;
}
