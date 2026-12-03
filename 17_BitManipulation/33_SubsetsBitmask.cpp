/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                 33.  ★ SUBSETS  (power set with bitmask)                  ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : mask from 0 to 2ⁿ - 1  Source : LeetCode 78
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Return all subsets of an array of distinct numbers
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        nums = [1, 2, 3]
 *        → [] [1] [2] [1,2] [3] [1,3] [2,3] [1,2,3]
 *
 *  How to identify  (WHY BITMASK?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "all subsets / combinations", n <= 20
 *  ✔ Reason  : every element is either IN or OUT = one bit.
 *    n elements → n bits → each number 0 .. 2ⁿ - 1 is one subset,
 *    and counting goes through every pattern exactly once.
 *
 *        nums  :        3   2   1
 *        index :        2   1   0
 *
 *        mask   bits         subset
 *        ────   ──────────   ─────────
 *        0      0   0   0    [ ]
 *        1      0   0   1    [1]
 *        2      0   1   0    [2]
 *        3      0   1   1    [1, 2]
 *        4      1   0   0    [3]
 *        5      1   0   1    [1, 3]
 *        6      1   1   0    [2, 3]
 *        7      1   1   1    [1, 2, 3]
 *
 *        mask 5 = 101 → check each index:
 *          i = 0: (5 >> 0) & 1 = 1 → take nums[0] = 1
 *          i = 1: (5 >> 1) & 1 = 0 → skip
 *          i = 2: (5 >> 2) & 1 = 1 → take nums[2] = 3   → [1, 3] ✔
 *
 *  Recursion vs bitmask
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        recursion (pick / not pick) builds the same 2ⁿ leaves:
 *
 *                         [ ]
 *                take 1 /     \ skip 1
 *                    [1]       [ ]
 *                   /   \     /   \
 *               [1,2]  [1] [2]   [ ]      ... and so on for 3
 *
 *        every root-to-leaf path = a sequence of take/skip choices
 *        = exactly the bits of a mask
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME          SPACE
 *   ───────────────────────────────  ────────────  ──────────────
 *   1. recursion pick / not pick     O(n × 2ⁿ)     O(n) stack
 *   2. bitmask loop  (iterative)     O(n × 2ⁿ)     O(1) extra
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Recursion ->  take or skip each element
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

void build(const vector<int>& a, int i, vector<int>& cur,
           vector<vector<int>>& res) {
    if (i == (int)a.size()) { res.push_back(cur); return; }
    build(a, i + 1, cur, res);              // skip a[i]
    cur.push_back(a[i]);
    build(a, i + 1, cur, res);              // take a[i]
    cur.pop_back();
}

int main() {

    vector<vector<int>> res;
    vector<int> cur;
    build({1, 2, 3}, 0, cur, res);
    for (auto& s : res) {
        cout << "[";
        for (int x : s) cout << x;
        cout << "] ";
    }
    cout << endl;   // [] [3] [2] [23] [1] [13] [12] [123]

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Bitmask (BEST to write fast) ->  bit i of mask = take nums[i]
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

vector<vector<int>> subsets(const vector<int>& a) {
    int n = a.size();
    vector<vector<int>> res;
    for (int mask = 0; mask < (1 << n); mask++) {
        vector<int> s;
        for (int i = 0; i < n; i++)
            if ((mask >> i) & 1) s.push_back(a[i]);
        res.push_back(s);
    }
    return res;
}

int main() {

    for (auto& s : subsets({1, 2, 3})) {
        cout << "[";
        for (int x : s) cout << x;
        cout << "] ";
    }
    cout << endl;   // [] [1] [2] [12] [3] [13] [23] [123]

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Bitmask for a counting question ->  subsets with sum == target
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {

    vector<int> a = {2, 3, 5, 7, 8};
    int target = 10, n = a.size(), ways = 0;
    for (int mask = 0; mask < (1 << n); mask++) {
        int sum = 0;
        for (int i = 0; i < n; i++)
            if ((mask >> i) & 1) sum += a[i];
        if (sum == target) ways++;
    }
    cout << ways << endl;                   // 3   ({2,8} {3,7} {2,3,5})

    return 0;
}
