/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                 HOW TO IDENTIFY RECURSION / BACKTRACKING                  ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Signals
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ SIGNAL 1 — "generate ALL / print ALL / return ALL" (subsets,
 *    permutations, combinations, partitions, paths)  → BACKTRACKING
 *  ✔ SIGNAL 2 — "is it possible to place / fill / arrange" on a board
 *    (N-Queens, Sudoku, word search)                 → BACKTRACKING
 *  ✔ SIGNAL 3 — the problem is defined by a smaller copy of itself
 *    (pow, fib, Hanoi, tree height)                  → RECURSION
 *  ✔ SIGNAL 4 — split into halves and combine (merge sort)
 *                                                    → DIVIDE & CONQUER
 *  ✔ SIGNAL 5 — small n (n <= 15 ... 20)             → exponential is OK
 *  ✔ SIGNAL 6 — "count ways / min / max" AND subproblems repeat
 *                                                    → recursion + MEMO
 *                                                      = DP folder
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  KEYWORD → PATTERN TABLE                                             ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   KEYWORD IN THE QUESTION            PATTERN                  FILE
 *   ─────────────────────────────────  ───────────────────────  ──────
 *   x^n fast                           halve the problem        08
 *   nth fibonacci                      tree recursion → memo    09
 *   move disks between rods            recursion "trust"        10
 *   sort by splitting                  divide & conquer         11
 *   all subsets                        pick / not-pick          12, 13
 *   all orderings                      used[] / swap            14
 *   combinations summing to target     start index + prune      15, 16
 *   all strings from keypad / rules    one choice per position  17, 18
 *   split string into valid pieces     try every cut            19
 *   find word / path in a grid         DFS + mark + unmark      20, 23
 *   place queens / fill sudoku         try, check, undo         21, 22
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  WHICH TREE TO DRAW?  (decide this first)                            ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   QUESTION                           EACH LEVEL = ...       BRANCHES
 *   ─────────────────────────────────  ─────────────────────  ──────────────
 *   subsets                            one element            take / skip
 *   combinations / combination sum     one position in answer elements from
 *                                                             start index on
 *   permutations                       one position           unused elements
 *   letter combinations                one digit              its letters
 *   partitioning                       where the next piece   each end index
 *                                      starts
 *   board (N-Queens)                   one row                each column
 *   grid path                          one step               4 directions
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  DECISION FLOW                                                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *                 Need ALL solutions (list them)?
 *               ┌──── YES ─────┴───── NO ────┐
 *               ▼                            ▼
 *         BACKTRACKING              need best / count?
 *         (draw the tree,          ┌── YES ──┴── NO ──┐
 *          add pruning)            ▼                  ▼
 *                         subproblems repeat?    plain recursion
 *                         ┌─ YES ─┴─ NO ─┐       (D&C / simple)
 *                         ▼              ▼
 *                    DP (memo)     backtracking with
 *                                  pruning / greedy
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   4)  COMMON MISTAKES                                                     ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ⚠ Forgetting to UNDO (pop_back / unmark / swap back)
 *  ⚠ Saving a REFERENCE to the path instead of a copy:
 *        res.push_back(path)  copies ✔ (vector), but saving a pointer ✘
 *  ⚠ Missing base case or not moving toward it
 *  ⚠ Duplicates: forgetting to SORT before "skip a[i] == a[i-1]"
 *  ⚠ Using i+1 vs i: reuse allowed → recurse with i, else i+1
 *  ⚠ No pruning → TLE on boards (check validity BEFORE recursing)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   5)  TEMPLATES  (below)                                                  ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 */


/*
┌── Template ───────────────────────────────────────────────────────────────┐
│  PICK / NOT-PICK ->  f(i): take a[i] → f(i+1); skip a[i] → f(i+1)
│  ✔ Example: count subsets with sum == k
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

vector<int> a = {1, 2, 1};
int k = 2;

int countSubsets(int i, int sum) {
    if (i == (int)a.size()) return sum == k ? 1 : 0;
    return countSubsets(i + 1, sum + a[i])      // take
         + countSubsets(i + 1, sum);            // skip
}

int main() {

    cout << countSubsets(0, 0) << endl;     // 2  ({1,1} and {2})

    return 0;
}


/*
┌── Template ───────────────────────────────────────────────────────────────┐
│  FOR-LOOP + START INDEX ->  combinations, each element once
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

vector<int> a = {1, 2, 3, 4}, path;

void bt(int start, int k) {
    if ((int)path.size() == k) {
        for (int x : path) cout << x;
        cout << " ";
        return;
    }
    for (int i = start; i < (int)a.size(); i++) {
        path.push_back(a[i]);
        bt(i + 1, k);
        path.pop_back();
    }
}

int main() {

    bt(0, 3);
    cout << endl;                           // 123 124 134 234

    return 0;
}


/*
┌── Template ───────────────────────────────────────────────────────────────┐
│  USED[] ->  permutations of a string
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
#include <vector>
using namespace std;

string s = "abc", path;
vector<bool> used(3, false);

void perm() {
    if (path.size() == s.size()) { cout << path << " "; return; }
    for (int i = 0; i < (int)s.size(); i++) {
        if (used[i]) continue;
        used[i] = true; path += s[i];
        perm();
        used[i] = false; path.pop_back();
    }
}

int main() {

    perm();
    cout << endl;                           // abc acb bac bca cab cba

    return 0;
}


/*
┌── Template ───────────────────────────────────────────────────────────────┐
│  GRID DFS + MARK / UNMARK ->  count all paths from top-left to
│                               bottom-right avoiding walls
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
using namespace std;

vector<string> g = {"...", ".#.", "..."};
int R = 3, C = 3;

int paths(int r, int c) {
    if (r < 0 || r >= R || c < 0 || c >= C || g[r][c] != '.') return 0;
    if (r == R - 1 && c == C - 1) return 1;
    g[r][c] = 'v';                          // mark (on current path)
    int total = paths(r + 1, c) + paths(r - 1, c) + paths(r, c + 1)
              + paths(r, c - 1);
    g[r][c] = '.';                          // unmark (backtrack)
    return total;
}

int main() {

    cout << paths(0, 0) << endl;            // 2

    return 0;
}
