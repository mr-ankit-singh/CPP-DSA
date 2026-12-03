/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                  14.  PERMUTATIONS  (+ with duplicates)                   ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : used[] / swap               Source : LeetCode 46, 47
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ LC 46: distinct numbers → return all orderings
 *  ✔ LC 47: numbers may repeat → return all UNIQUE orderings
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        [1, 2, 3] → 123 132 213 231 312 321         (3! = 6)
 *        [1, 1, 2] → 112 121 211                     (3, not 6)
 *
 *  How to identify  (WHY BACKTRACKING?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "all arrangements / orderings / permutations"
 *  ✔ Reason  : fill positions one by one. Position 1 can take ANY of
 *    the n numbers, position 2 any of the remaining n-1 ... → a tree
 *    with n! leaves. used[i] remembers which numbers are taken.
 *
 *  Decision tree  ([1, 2, 3], used[] style)
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *   position 1:                    _ _ _
 *                     /              |              \
 *                  1 _ _           2 _ _           3 _ _
 *                 /     \         /     \         /     \
 *   position 2: 1 2 _  1 3 _   2 1 _  2 3 _   3 1 _  3 2 _
 *                 |      |       |      |       |      |
 *   position 3: 1 2 3  1 3 2   2 1 3  2 3 1   3 1 2  3 2 1
 *
 *        used[] while at "1 3 _":  used = [T, F, T]  → only 2 is free
 *
 *  Duplicates (LC 47): sort, then at one level skip a[i] if a[i] ==
 *  a[i-1] and a[i-1] is NOT used (that copy was already tried here)
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        [1, 1', 2] sorted
 *
 *                        _ _ _
 *              /           |            \
 *           1 _ _       1' _ _ ✘        2 _ _
 *          /     \     (same as the      /    \
 *       1 1' _  1 2 _   first 1)     2 1 _   2 1' _ ✘
 *         |       |                    |
 *       1 1' 2  1 2 1'               2 1 1'
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME          SPACE
 *   ───────────────────────────────  ────────────  ──────
 *   1. used[] + path                 O(n! × n)     O(n)
 *   2. swap in place                 O(n! × n)     O(n)
 *   3. duplicates: sort + skip       O(n! × n)     O(n)
 *   4. STL next_permutation          O(n! × n)     O(1)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  used[] + path ->  pick any unused number at each position
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

vector<int> path;
vector<bool> used;

void dfs(const vector<int>& a) {
    if (path.size() == a.size()) {
        for (int x : path) cout << x;
        cout << " ";
        return;
    }
    for (int i = 0; i < (int)a.size(); i++) {
        if (used[i]) continue;
        used[i] = true;  path.push_back(a[i]);
        dfs(a);
        used[i] = false; path.pop_back();
    }
}

int main() {

    vector<int> a = {1, 2, 3};
    used.assign(a.size(), false);
    dfs(a);
    cout << endl;                           // 123 132 213 231 312 321

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Swap ->  position i takes each a[j] (j >= i) by swapping
│
│        [1 2 3]  i=0: swap(0,0) [1 2 3]  swap(0,1) [2 1 3]
│                      swap(0,2) [3 2 1]  ... swap back each time
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

void dfs(vector<int>& a, int i) {
    if (i == (int)a.size()) {
        for (int x : a) cout << x;
        cout << " ";
        return;
    }
    for (int j = i; j < (int)a.size(); j++) {
        swap(a[i], a[j]);
        dfs(a, i + 1);
        swap(a[i], a[j]);                   // undo
    }
}

int main() {

    vector<int> a = {1, 2, 3};
    dfs(a, 0);
    cout << endl;                           // 123 132 213 231 321 312

    return 0;
}


/*
┌── Approach 3 ─────────────────────────────────────────────────────────────┐
│  Duplicates (LC 47) ->  sort; skip a[i] == a[i-1] when !used[i-1]
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

vector<int> path;
vector<bool> used;

void dfs(const vector<int>& a) {
    if (path.size() == a.size()) {
        for (int x : path) cout << x;
        cout << " ";
        return;
    }
    for (int i = 0; i < (int)a.size(); i++) {
        if (used[i]) continue;
        if (i > 0 && a[i] == a[i - 1] && !used[i - 1]) continue;
        used[i] = true;  path.push_back(a[i]);
        dfs(a);
        used[i] = false; path.pop_back();
    }
}

int main() {

    vector<int> a = {1, 2, 1};
    sort(a.begin(), a.end());
    used.assign(a.size(), false);
    dfs(a);
    cout << endl;                           // 112 121 211

    return 0;
}


/*
┌── Approach 4 ─────────────────────────────────────────────────────────────┐
│  STL next_permutation ->  start sorted, it skips duplicates too
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {

    vector<int> a = {1, 1, 2};
    sort(a.begin(), a.end());
    do {
        for (int x : a) cout << x;
        cout << " ";
    } while (next_permutation(a.begin(), a.end()));
    cout << endl;                           // 112 121 211

    return 0;
}
