/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                 18.  ★ MAXIMAL RECTANGLE  (binary matrix)                 ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Histogram per row + file 17  Source : LeetCode 85 (Hard)
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Binary matrix of '0' / '1'. Find the largest RECTANGLE (not just
 *    square) containing only 1s, return its area.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        1 0 1 0 0
 *        1 0 1 1 1
 *        1 1 1 1 1           best: rows 1..2, cols 2..4 → 2 × 3 = 6
 *        1 0 0 1 0
 *
 *  How to identify  (WHY MONOTONIC STACK?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "largest rectangle of 1s" in a matrix
 *  ✔ Reduction: treat each row as the GROUND of a histogram. Bar height
 *    at column c = number of consecutive 1s going UP from this row.
 *    Then run "largest rectangle in histogram" (file 17) on every row.
 *
 *        heights after each row:
 *
 *        row 0:  1 0 1 0 0        best in histogram = 1
 *        row 1:  2 0 2 1 1        best = 3   (1 × 3, cols 2..4)
 *        row 2:  3 1 3 2 2        best = 6   (2 × 3, cols 2..4) ★
 *        row 3:  4 0 0 3 0        best = 4   (4 × 1)
 *
 *        row 2 as a histogram:
 *
 *          3 │ █     █
 *          2 │ █     ▓  ▓  ▓        ▓ = area 6
 *          1 │ █  █  ▓  ▓  ▓
 *            └───────────────
 *              0  1  2  3  4
 *
 *        update rule: cell '1' → height[c] + 1,  cell '0' → 0
 *
 *  Approaches  (R × C matrix)
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME            SPACE
 *   ───────────────────────────────  ──────────────  ──────
 *   1. every pair of corners         O(R²C²)         O(1)
 *      (with prefix sums)
 *   2. histogram per row + stack     O(R × C)        O(C)
 */


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Histogram per row (BEST) ->  build heights, reuse the stack solution
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

int largestInHistogram(const vector<int>& h) {
    int n = h.size(), best = 0;
    vector<int> st;
    for (int i = 0; i <= n; i++) {
        int cur = (i == n) ? 0 : h[i];
        while (!st.empty() && h[st.back()] > cur) {
            int height = h[st.back()];
            st.pop_back();
            int left = st.empty() ? -1 : st.back();
            best = max(best, height * (i - left - 1));
        }
        st.push_back(i);
    }
    return best;
}

int maximalRectangle(const vector<string>& m) {
    int C = m[0].size(), best = 0;
    vector<int> heights(C, 0);
    for (auto& row : m) {
        for (int c = 0; c < C; c++)
            heights[c] = (row[c] == '1') ? heights[c] + 1 : 0;
        best = max(best, largestInHistogram(heights));
    }
    return best;
}

int main() {

    vector<string> m = {"10100", "10111", "11111", "10010"};
    cout << maximalRectangle(m) << endl;                    // 6
    cout << maximalRectangle({"0"}) << endl;                // 0
    cout << maximalRectangle({"111", "111"}) << endl;       // 6

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Print the heights row by row ->  see the histograms being built
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
using namespace std;

int main() {

    vector<string> m = {"10100", "10111", "11111", "10010"};
    vector<int> h(5, 0);
    for (int r = 0; r < 4; r++) {
        for (int c = 0; c < 5; c++) h[c] = (m[r][c] == '1') ? h[c] + 1 : 0;
        cout << "row " << r << ": ";
        for (int x : h) cout << x << " ";
        cout << endl;
    }
    // row 0: 1 0 1 0 0
    // row 1: 2 0 2 1 1
    // row 2: 3 1 3 2 2
    // row 3: 4 0 0 3 0

    return 0;
}
