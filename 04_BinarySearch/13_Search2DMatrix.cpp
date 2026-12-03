/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                          13.  SEARCH A 2D MATRIX                          ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Matrix as one sorted array  Source : LeetCode 74, 240
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ LC 74: each row is sorted, and the first number of a row is
 *    bigger than the last number of the previous row. Find target.
 *  ✔ LC 240 (variant): rows sorted AND columns sorted (no row-to-row
 *    rule) → staircase search
 *
 *  Example  (LC 74, target = 3)
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *         1   3   5   7          read row by row it is ONE sorted list:
 *        10  11  16  20          1 3 5 7 10 11 16 20 23 30 34 60
 *        23  30  34  60
 *
 *        index k in the flat list → row = k / C,  col = k % C
 *        k = 1 → (0, 1) → 3 ✔
 *
 *  How to identify  (WHY BINARY SEARCH?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : sorted matrix + O(log(R × C))
 *  ✔ Reason  : LC 74's rules make the whole matrix one sorted array
 *    of R × C elements → normal binary search with index mapping.
 *  ✔ LC 240: not one sorted list. Start at the TOP-RIGHT corner:
 *        value > target → move LEFT (whole column is too big)
 *        value < target → move DOWN (whole row is too small)
 *    O(R + C) "staircase"
 *
 *        staircase for 5 in LC 240 style matrix:
 *
 *         1   4   7  [11]  start: 11 > 5 → left
 *         2   5   8   12   7 > 5 → left,  4 < 5 → down,  5 = 5 ✔
 *         3   6   9   16
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME              SPACE
 *   ───────────────────────────────  ────────────────  ──────
 *   1. scan everything               O(R × C)          O(1)
 *   2. binary search each row        O(R log C)        O(1)
 *   3. flat binary search (LC 74)    O(log(R × C))     O(1)
 *   4. staircase (LC 240)            O(R + C)          O(1)
 */


/*
┌── Approach 3 ─────────────────────────────────────────────────────────────┐
│  Flat binary search (LC 74) ->  k → (k / C, k % C)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

bool searchMatrix(const vector<vector<int>>& m, int t) {
    int R = m.size(), C = m[0].size(), lo = 0, hi = R * C - 1;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        int v = m[mid / C][mid % C];
        if (v == t) return true;
        if (v < t) lo = mid + 1; else hi = mid - 1;
    }
    return false;
}

int main() {

    vector<vector<int>> m = {{1, 3, 5, 7}, {10, 11, 16, 20}, {23, 30, 34, 60}};
    cout << boolalpha << searchMatrix(m, 3) << " " << searchMatrix(m, 13)
         << endl;                           // true false

    return 0;
}


/*
┌── Approach 4 ─────────────────────────────────────────────────────────────┐
│  Staircase (LC 240) ->  start top-right, go left or down
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

bool searchMatrixII(const vector<vector<int>>& m, int t) {
    int r = 0, c = m[0].size() - 1;
    while (r < (int)m.size() && c >= 0) {
        if (m[r][c] == t) return true;
        if (m[r][c] > t) c--;               // column too big
        else r++;                           // row too small
    }
    return false;
}

int main() {

    vector<vector<int>> m = {{1, 4, 7, 11}, {2, 5, 8, 12}, {3, 6, 9, 16}};
    cout << boolalpha << searchMatrixII(m, 5) << " " << searchMatrixII(m, 10)
         << endl;                           // true false

    return 0;
}
