/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                  08.  ★ RANGE SUM QUERY 2D  —  IMMUTABLE                  ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : 2D prefix sum  Source : LeetCode 304
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Matrix given once, then many queries: sum of the rectangle with
 *    top-left (r1, c1) and bottom-right (r2, c2)
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        3 0 1 4 2
 *        5 6 3 2 1
 *        1 2 0 1 5          sumRegion(2,1,4,3) → 8
 *        4 1 0 1 7          sumRegion(1,1,2,2) → 11
 *        1 0 3 0 5          sumRegion(1,2,2,4) → 12
 *
 *  How to identify  (WHY 2D PREFIX?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "many rectangle sums" on a fixed grid
 *  ✔ Reason  : one O(R × C) build, then each query is 4 lookups
 *    (inclusion-exclusion, file 02)
 *
 *        sumRegion(2,1,4,3):  rows 2..4, cols 1..3
 *
 *              c0 c1 c2 c3 c4
 *        r0     3  0  1  4  2
 *        r1     5  6  3  2  1
 *        r2     1 [2  0  1] 5
 *        r3     4 [1  0  1] 7         2+0+1+1+0+1+0+3+0 = 8 ✔
 *        r4     1 [0  3  0] 5
 *
 *        = P[5][4] - P[2][4] - P[5][1] + P[2][1]
 *
 *  Approaches  (q queries)
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         BUILD       QUERY
 *   ───────────────────────────────  ──────────  ──────────
 *   1. loop over the rectangle       O(1)        O(R × C)
 *   2. prefix per row                O(R × C)    O(R)
 *   3. 2D prefix  (best)             O(R × C)    O(1)
 */


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Prefix sum per row ->  each row costs O(1), loop rows
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

class NumMatrix {
    vector<vector<int>> P;                  // P[r][c+1] = row r up to c
public:
    NumMatrix(const vector<vector<int>>& m) {
        for (auto& row : m) {
            vector<int> p(row.size() + 1, 0);
            for (int c = 0; c < (int)row.size(); c++) p[c + 1] = p[c] + row[c];
            P.push_back(p);
        }
    }
    int sumRegion(int r1, int c1, int r2, int c2) {
        int s = 0;
        for (int r = r1; r <= r2; r++) s += P[r][c2 + 1] - P[r][c1];
        return s;
    }
};

int main() {

    NumMatrix nm({{3, 0, 1, 4, 2}, {5, 6, 3, 2, 1}, {1, 2, 0, 1, 5},
                  {4, 1, 0, 1, 7}, {1, 0, 3, 0, 5}});
    cout << nm.sumRegion(2, 1, 4, 3) << " " << nm.sumRegion(1, 1, 2, 2) << " "
         << nm.sumRegion(1, 2, 2, 4) << endl;      // 8 11 12

    return 0;
}


/*
┌── Approach 3 ─────────────────────────────────────────────────────────────┐
│  2D prefix (BEST) ->  four lookups per query
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

class NumMatrix {
    vector<vector<int>> P;
public:
    NumMatrix(const vector<vector<int>>& m) {
        int R = m.size(), C = m[0].size();
        P.assign(R + 1, vector<int>(C + 1, 0));
        for (int i = 1; i <= R; i++)
            for (int j = 1; j <= C; j++)
                P[i][j] = m[i - 1][j - 1] + P[i - 1][j] + P[i][j - 1]
                          - P[i - 1][j - 1];
    }
    int sumRegion(int r1, int c1, int r2, int c2) {
        return P[r2 + 1][c2 + 1] - P[r1][c2 + 1] - P[r2 + 1][c1] + P[r1][c1];
    }
};

int main() {

    NumMatrix nm({{3, 0, 1, 4, 2}, {5, 6, 3, 2, 1}, {1, 2, 0, 1, 5},
                  {4, 1, 0, 1, 7}, {1, 0, 3, 0, 5}});
    cout << nm.sumRegion(2, 1, 4, 3) << " " << nm.sumRegion(1, 1, 2, 2) << " "
         << nm.sumRegion(1, 2, 2, 4) << endl;      // 8 11 12

    return 0;
}
