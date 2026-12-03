/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                            02.  2D PREFIX SUM                             ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  The idea
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ P[i][j] = sum of the rectangle from (0,0) to (i-1, j-1)
 *    (again with an extra row 0 and column 0 full of zeros)
 *
 *  BUILD:  P[i][j] = a[i-1][j-1] + P[i-1][j] + P[i][j-1] - P[i-1][j-1]
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        ┌───────────┬───┐
 *        │           │   │      P[i-1][j]   = top part (incl. corner)
 *        │  corner   │top│      P[i][j-1]   = left part (incl. corner)
 *        │           │   │      the corner is added TWICE
 *        ├───────────┼───┤      → subtract P[i-1][j-1] once
 *        │   left    │ ■ │      ■ = a[i-1][j-1] (the new cell)
 *        └───────────┴───┘
 *
 *  QUERY rectangle (r1,c1) .. (r2,c2):
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        sum = P[r2+1][c2+1] - P[r1][c2+1] - P[r2+1][c1] + P[r1][c1]
 *
 *        ┌─────┬──────────┐
 *        │  D  │    B     │     whole = A + B + C + D   (P[r2+1][c2+1])
 *        ├─────┼──────────┤     B + D = P[r1][c2+1]   (rows above)
 *        │  C  │    A     │     C + D = P[r2+1][c1]   (cols left)
 *        │     │ (wanted) │     D removed twice → add P[r1][c1] back
 *        └─────┴──────────┘     A = whole - (B+D) - (C+D) + D ✔
 *
 *  Example grid
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        a =  3 0 1 4             P (5 × 5, first row / col = 0):
 *             5 6 3 2               0  0  0  0  0
 *             1 2 0 1               0  3  3  4  8
 *                                   0  8 14 18 24
 *                                   0  9 17 21 28
 *
 *        sum of rows 1..2, cols 1..2 = 6+3+2+0 = 11
 *        = P[3][3] - P[1][3] - P[3][1] + P[1][1]
 *        = 21 - 4 - 9 + 3 = 11 ✔
 *
 *  ✔ Build O(R × C), each rectangle query O(1)
 */


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Build the 2D prefix and query a rectangle
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {

    vector<vector<int>> a = {{3, 0, 1, 4}, {5, 6, 3, 2}, {1, 2, 0, 1}};
    int R = a.size(), C = a[0].size();
    vector<vector<int>> P(R + 1, vector<int>(C + 1, 0));
    for (int i = 1; i <= R; i++)
        for (int j = 1; j <= C; j++)
            P[i][j] = a[i - 1][j - 1] + P[i - 1][j] + P[i][j - 1]
                      - P[i - 1][j - 1];        // corner counted twice
    for (int i = 0; i <= R; i++) {
        for (int j = 0; j <= C; j++) cout << P[i][j] << " ";
        cout << endl;
    }
    // 0 0 0 0 0
    // 0 3 3 4 8
    // 0 8 14 18 24
    // 0 9 17 21 28
    auto rect = [&](int r1, int c1, int r2, int c2) {
        return P[r2 + 1][c2 + 1] - P[r1][c2 + 1] - P[r2 + 1][c1] + P[r1][c1];
    };
    cout << rect(1, 1, 2, 2) << " " << rect(0, 0, 2, 3) << endl;  // 11 28

    return 0;
}
