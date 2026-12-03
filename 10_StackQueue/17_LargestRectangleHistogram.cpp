/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                   17.  ★ LARGEST RECTANGLE IN HISTOGRAM                   ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Monotonic increasing stack  Source : LeetCode 84 (Hard)
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ heights[i] = height of bar i (width 1). Find the area of the
 *    largest rectangle that fits inside the histogram.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        heights = [2, 1, 5, 6, 2, 3]   → 10
 *
 *          6 │          █
 *          5 │       ▓  ▓
 *          4 │       ▓  ▓             ▓ = best rectangle:
 *          3 │       ▓  ▓     █           height 5, bars 2..3,
 *          2 │ █     ▓  ▓  █  █           width 2 → area 10
 *          1 │ █  █  ▓  ▓  █  █
 *            └──────────────────
 *              0  1  2  3  4  5
 *
 *  How to identify  (WHY MONOTONIC STACK?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "largest rectangle / area" made of bars
 *  ✔ Key idea: suppose bar i is the SHORTEST bar of the rectangle.
 *    Then the rectangle stretches left and right until it hits a bar
 *    SHORTER than heights[i]:
 *        left wall  = PREVIOUS smaller bar
 *        right wall = NEXT smaller bar
 *        area(i)    = heights[i] × (right - left - 1)
 *    Answer = max over all i → we need previous AND next smaller for
 *    every bar → monotonic INCREASING stack.
 *
 *        bar 2 (height 5):  prev smaller = bar 1 (h 1)
 *                           next smaller = bar 4 (h 2)
 *                           width = 4 - 1 - 1 = 2 → area 10 ✔
 *
 *  One-pass trick: when bar i POPS bar j from the stack,
 *  ────────────────────────────────────────────────────────────────────────────
 *        - i is j's NEXT smaller (right wall)
 *        - the new top of the stack is j's PREVIOUS smaller (left wall)
 *        → compute j's area right there
 *
 *   i  h   pop (top taller than h) → area                 stack (indexes)
 *   ─  ──  ─────────────────────────────────────────────   ───────────────
 *   0  2   -                                               [0]
 *   1  1   pop 0 (h2): left=-1, right=1 → 2×1 = 2          [1]
 *   2  5   -                                               [1, 2]
 *   3  6   -                                               [1, 2, 3]
 *   4  2   pop 3 (h6): left=2, right=4 → 6×1 = 6
 *          pop 2 (h5): left=1, right=4 → 5×2 = 10 ★        [1, 4]
 *   5  3   -                                               [1, 4, 5]
 *   end (i = 6, height 0 pops everything)
 *          pop 5 (h3): left=4, right=6 → 3×1 = 3
 *          pop 4 (h2): left=1, right=6 → 2×4 = 8
 *          pop 1 (h1): left=-1, right=6 → 1×6 = 6
 *
 *        best = 10 ✔
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME      SPACE
 *   ───────────────────────────────  ────────  ──────
 *   1. every pair (l, r), min height O(n²)     O(1)
 *   2. prev smaller + next smaller   O(n)      O(n)
 *      arrays (two passes)
 *   3. one pass, area on pop (best)  O(n)      O(n)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Brute force ->  fix the left bar, extend right keeping the min height
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {

    vector<int> h = {2, 1, 5, 6, 2, 3};
    int best = 0;
    for (int l = 0; l < (int)h.size(); l++) {
        int mn = h[l];
        for (int r = l; r < (int)h.size(); r++) {
            mn = min(mn, h[r]);
            best = max(best, mn * (r - l + 1));
        }
    }
    cout << best << endl;                   // 10

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Prev smaller + next smaller arrays ->  area(i) = h × (R - L - 1)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {

    vector<int> h = {2, 1, 5, 6, 2, 3};
    int n = h.size();
    vector<int> L(n), R(n), st;
    for (int i = 0; i < n; i++) {           // previous smaller index
        while (!st.empty() && h[st.back()] >= h[i]) st.pop_back();
        L[i] = st.empty() ? -1 : st.back();
        st.push_back(i);
    }
    st.clear();
    for (int i = n - 1; i >= 0; i--) {      // next smaller index
        while (!st.empty() && h[st.back()] >= h[i]) st.pop_back();
        R[i] = st.empty() ? n : st.back();
        st.push_back(i);
    }
    int best = 0;
    for (int i = 0; i < n; i++) {
        cout << "bar " << i << ": h=" << h[i] << " walls " << L[i] << ","
             << R[i] << " area " << h[i] * (R[i] - L[i] - 1) << endl;
        best = max(best, h[i] * (R[i] - L[i] - 1));
    }
    // bar 0: h=2 walls -1,1 area 2
    // bar 1: h=1 walls -1,6 area 6
    // bar 2: h=5 walls 1,4 area 10
    // bar 3: h=6 walls 2,4 area 6
    // bar 4: h=2 walls 1,6 area 8
    // bar 5: h=3 walls 4,6 area 3
    cout << "best = " << best << endl;      // best = 10

    return 0;
}


/*
┌── Approach 3 ─────────────────────────────────────────────────────────────┐
│  One pass, area on pop (BEST) ->  add a 0-height bar at the end to
│                                   flush the stack
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int largestRectangleArea(const vector<int>& h) {
    int n = h.size(), best = 0;
    vector<int> st;                         // increasing heights
    for (int i = 0; i <= n; i++) {
        int cur = (i == n) ? 0 : h[i];      // sentinel 0 at the end
        while (!st.empty() && h[st.back()] > cur) {
            int height = h[st.back()];
            st.pop_back();
            int left = st.empty() ? -1 : st.back();     // prev smaller
            best = max(best, height * (i - left - 1));  // i = next smaller
        }
        st.push_back(i);
    }
    return best;
}

int main() {

    cout << largestRectangleArea({2, 1, 5, 6, 2, 3}) << endl;   // 10
    cout << largestRectangleArea({2, 4}) << endl;               // 4
    cout << largestRectangleArea({6, 2, 5, 4, 5, 1, 6}) << endl;// 12

    return 0;
}
