/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                          23.  PASCAL'S TRIANGLE                           ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Build row from previous row Source : LeetCode 118
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Return the first numRows rows of Pascal's triangle
 *
 *  Example   (numRows = 5)
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *                    1
 *                  1   1
 *                1   2   1
 *              1   3   3   1
 *            1   4   6   4   1
 *                  ▲
 *              each inner number = sum of the two above it (3 + 3)
 *
 *  How to identify  (WHICH ARRAY TECHNIQUE?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal    : "each value depends on the row above"
 *  ✔ Technique : row i has i+1 values; ends are 1;
 *        row[i][j] = row[i-1][j-1] + row[i-1][j]
 *    (a tiny DP over a 2D array)
 *  ✔ Bonus: the value at row n, col r = C(n, r) = nCr → one row can be
 *    built directly: next = prev × (n - r) / (r + 1)
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME      SPACE
 *   ───────────────────────────────  ────────  ──────
 *   1. build row by row              O(n²)     O(n²)
 *   2. one row with nCr formula      O(n)      O(n)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Row by row ->  row[j] = prev[j-1] + prev[j], ends are 1
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {

    int numRows = 5;
    vector<vector<int>> t;
    for (int i = 0; i < numRows; i++) {
        vector<int> row(i + 1, 1);
        for (int j = 1; j < i; j++) row[j] = t[i - 1][j - 1] + t[i - 1][j];
        t.push_back(row);
    }
    for (auto& row : t) {
        cout << string(2 * (numRows - row.size()), ' ');
        for (int x : row) cout << x << "   ";
        cout << endl;
    }
    //         1
    //       1   1
    //     1   2   1
    //   1   3   3   1
    // 1   4   6   4   1

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  One row with nCr ->  C(n, r+1) = C(n, r) × (n - r) / (r + 1)
│  ✔ Real use: quick binomial coefficients
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
using namespace std;

int main() {

    int n = 4;                              // row index (0-based)
    long long val = 1;
    for (int r = 0; r <= n; r++) {
        cout << val << " ";
        val = val * (n - r) / (r + 1);
    }
    cout << endl;                           // 1 4 6 4 1

    return 0;
}
