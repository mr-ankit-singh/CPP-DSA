/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                    22.  ROTATE IMAGE  (90° clockwise)                     ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Transpose + reverse rows    Source : LeetCode 48
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Rotate an n x n matrix by 90 degrees CLOCKWISE, in place
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        1 2 3              7 4 1
 *        4 5 6      ──►     8 5 2
 *        7 8 9              9 6 3
 *
 *  How to identify  (WHICH ARRAY TECHNIQUE?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal    : "rotate the matrix / image", "in place"
 *  ✔ Technique : a 90° clockwise turn = TRANSPOSE, then REVERSE every
 *    row. Both are simple in-place swaps.
 *
 *        original        transpose         reverse each row
 *        1 2 3           1 4 7             7 4 1
 *        4 5 6    ──►    2 5 8     ──►     8 5 2
 *        7 8 9           3 6 9             9 6 3   ✔
 *
 *  ✔ Anticlockwise: transpose, then reverse every COLUMN (or reverse
 *    rows first, then transpose)
 *  ✔ Formula behind it: new[j][n-1-i] = old[i][j]
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME      SPACE
 *   ───────────────────────────────  ────────  ──────
 *   1. new matrix with the formula   O(n²)     O(n²)
 *   2. transpose + reverse  (best)   O(n²)     O(1)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Extra matrix ->  res[j][n-1-i] = m[i][j]
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {

    vector<vector<int>> m = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
    int n = m.size();
    vector<vector<int>> res(n, vector<int>(n));
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) res[j][n - 1 - i] = m[i][j];
    for (auto& r : res) { for (int x : r) cout << x << " "; cout << "| "; }
    cout << endl;                           // 7 4 1 | 8 5 2 | 9 6 3 |

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Transpose + reverse rows (BEST) ->  in place
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

void rotate90(vector<vector<int>>& m) {
    int n = m.size();
    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++) swap(m[i][j], m[j][i]);
    for (auto& row : m) reverse(row.begin(), row.end());
}

int main() {

    vector<vector<int>> m = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
    rotate90(m);
    for (auto& r : m) { for (int x : r) cout << x << " "; cout << "| "; }
    cout << endl;                           // 7 4 1 | 8 5 2 | 9 6 3 |

    return 0;
}
