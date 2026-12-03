/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                           15.  MATRIX BLOCK SUM                           ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : 2D prefix + clamp the rectangle  Source : LeetCode 1314
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ answer[i][j] = sum of mat[r][c] for every cell with
 *    i-k <= r <= i+k and j-k <= c <= j+k (inside the matrix)
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        mat = 1 2 3        k = 1      answer = 12 21 16
 *              4 5 6                            27 45 33
 *              7 8 9                            24 39 28
 *
 *  How to identify  (WHY 2D PREFIX?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "for every cell, sum of a window / block around it"
 *  ✔ Reason  : each cell asks for ONE rectangle sum → build the 2D
 *    prefix once, then clamp the block to the matrix borders and do
 *    the 4-lookup query (file 02)
 *
 *        cell (0,0), k = 1 → rows -1..1, cols -1..1
 *        clamp → rows 0..1, cols 0..1
 *
 *          [1  2] 3
 *          [4  5] 6        1 + 2 + 4 + 5 = 12 ✔
 *           7  8  9
 *
 *        cell (1,1) → rows 0..2, cols 0..2 → whole matrix = 45 ✔
 *
 *  Approaches  (R × C, block (2k+1)²)
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME              SPACE
 *   ───────────────────────────────  ────────────────  ──────
 *   1. sum each block directly       O(R·C·k²)         O(1)
 *   2. 2D prefix  (best)             O(R·C)            O(R·C)
 */


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  2D prefix + clamped rectangle query
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

vector<vector<int>> matrixBlockSum(const vector<vector<int>>& m, int k) {
    int R = m.size(), C = m[0].size();
    vector<vector<int>> P(R + 1, vector<int>(C + 1, 0));
    for (int i = 1; i <= R; i++)
        for (int j = 1; j <= C; j++)
            P[i][j] = m[i - 1][j - 1] + P[i - 1][j] + P[i][j - 1]
                      - P[i - 1][j - 1];
    vector<vector<int>> ans(R, vector<int>(C));
    for (int i = 0; i < R; i++)
        for (int j = 0; j < C; j++) {
            int r1 = max(0, i - k), c1 = max(0, j - k);
            int r2 = min(R - 1, i + k), c2 = min(C - 1, j + k);
            ans[i][j] = P[r2 + 1][c2 + 1] - P[r1][c2 + 1]
                        - P[r2 + 1][c1] + P[r1][c1];
        }
    return ans;
}

int main() {

    for (auto& row : matrixBlockSum({{1, 2, 3}, {4, 5, 6}, {7, 8, 9}}, 1)) {
        for (int x : row) cout << x << " ";
        cout << endl;
    }
    // 12 21 16
    // 27 45 33
    // 24 39 28

    return 0;
}
