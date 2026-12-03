/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║              16.  ★ NUMBER OF SUBMATRICES THAT SUM TO TARGET              ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : fix two rows → 1D "subarray sum = k"  Source : LC 1074 (Hard)
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Count all (non-empty) submatrices whose sum equals target
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        0 1 0
 *        1 1 1         target 0  → 4   (the four single 0 cells)
 *        0 1 0
 *
 *        [[1,-1],[-1,1]], target 0 → 5
 *
 *  How to identify  (WHY FIX TWO ROWS?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "count submatrices with sum k" (2D version of
 *    01_Array/15 subarray sum equals k)
 *  ✔ Reason  : a submatrix = (top row, bottom row, left col, right col).
 *    Fix top and bottom → collapse each column between them into ONE
 *    number (column sum). Now the matrix is a 1D array, and the left /
 *    right choice is "count subarrays with sum = target" → prefix +
 *    hash map in O(C).
 *
 *        rows top=0 .. bottom=1 of [[1,-1],[-1,1]]:
 *
 *           1  -1
 *          -1   1
 *          ───────  column sums
 *           0   0   → 1D array [0, 0], subarrays with sum 0: 3
 *
 *        all (top, bottom) pairs:
 *          (0,0): [1,-1]  → 1     (0,1): [0,0] → 3
 *          (1,1): [-1,1]  → 1                     total = 5 ✔
 *
 *  Approaches  (R × C)
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME              SPACE
 *   ───────────────────────────────  ────────────────  ──────
 *   1. 2D prefix + all rectangles    O(R² × C²)        O(R·C)
 *   2. fix rows + 1D hash map        O(R² × C)         O(C)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  2D prefix + every rectangle
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int numSubmatrixSumTarget(const vector<vector<int>>& m, int target) {
    int R = m.size(), C = m[0].size(), cnt = 0;
    vector<vector<int>> P(R + 1, vector<int>(C + 1, 0));
    for (int i = 1; i <= R; i++)
        for (int j = 1; j <= C; j++)
            P[i][j] = m[i - 1][j - 1] + P[i - 1][j] + P[i][j - 1]
                      - P[i - 1][j - 1];
    for (int r1 = 0; r1 < R; r1++)
        for (int r2 = r1; r2 < R; r2++)
            for (int c1 = 0; c1 < C; c1++)
                for (int c2 = c1; c2 < C; c2++)
                    if (P[r2 + 1][c2 + 1] - P[r1][c2 + 1] - P[r2 + 1][c1]
                        + P[r1][c1] == target) cnt++;
    return cnt;
}

int main() {

    cout << numSubmatrixSumTarget({{0, 1, 0}, {1, 1, 1}, {0, 1, 0}}, 0) << " "
         << numSubmatrixSumTarget({{1, -1}, {-1, 1}}, 0) << endl;  // 4 5

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Fix top / bottom rows + 1D prefix map (BEST)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <unordered_map>
using namespace std;

int numSubmatrixSumTarget(const vector<vector<int>>& m, int target) {
    int R = m.size(), C = m[0].size(), cnt = 0;
    for (int top = 0; top < R; top++) {
        vector<int> col(C, 0);              // column sums top..bottom
        for (int bot = top; bot < R; bot++) {
            for (int c = 0; c < C; c++) col[c] += m[bot][c];
            unordered_map<int, int> seen{{0, 1}};
            int P = 0;
            for (int c = 0; c < C; c++) {   // 1D subarray sum == target
                P += col[c];
                auto it = seen.find(P - target);
                if (it != seen.end()) cnt += it->second;
                seen[P]++;
            }
        }
    }
    return cnt;
}

int main() {

    cout << numSubmatrixSumTarget({{0, 1, 0}, {1, 1, 1}, {0, 1, 0}}, 0) << " "
         << numSubmatrixSumTarget({{1, -1}, {-1, 1}}, 0) << " "
         << numSubmatrixSumTarget({{904}}, 0) << endl;     // 4 5 0

    return 0;
}
