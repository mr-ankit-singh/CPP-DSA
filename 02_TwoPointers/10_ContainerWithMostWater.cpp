/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                      10.  CONTAINER WITH MOST WATER                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Opposite ends, move shorter Source : LeetCode 11
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ height[i] = a vertical line at x = i. Pick two lines that, with
 *    the x-axis, hold the MOST water. area = min(h[l], h[r]) × (r - l)
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        height = [1, 8, 6, 2, 5, 4, 8, 3, 7]
 *
 *         8 │    █              █
 *         7 │    █  ~  ~  ~  ~  █  ~  █
 *         6 │    █  █  ~  ~  ~  █  ~  █
 *         5 │    █  █  ~  █  ~  █  ~  █
 *         4 │    █  █  ~  █  █  █  ~  █
 *         3 │    █  █  ~  █  █  █  █  █
 *         2 │    █  █  █  █  █  █  █  █
 *         1 │ █  █  █  █  █  █  █  █  █
 *           └───────────────────────────
 *             0  1  2  3  4  5  6  7  8
 *
 *        lines 1 and 8: min(8, 7) × (8 - 1) = 49   → Output : 49
 *
 *  How to identify  (WHY TWO POINTERS?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "two lines / walls", "maximum area", width × height
 *  ✔ Reason  : start with the WIDEST container (l = 0, r = n-1). To
 *    find a bigger one, the width will shrink, so the height must grow.
 *    The SHORTER line limits the area; keeping it and moving the taller
 *    line can never help → always move the SHORTER line inward.
 *
 *        l  r   h[l] h[r]  area             move
 *        ─  ─   ──── ────  ───────────────  ─────────
 *        0  8    1    7    1 × 8 = 8        l (shorter)
 *        1  8    8    7    7 × 7 = 49 ✔     r
 *        1  7    8    3    3 × 6 = 18       r
 *        1  6    8    8    8 × 5 = 40       either
 *        ...                                best = 49
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME      SPACE
 *   ───────────────────────────────  ────────  ──────
 *   1. all pairs                     O(n²)     O(1)
 *   2. two pointers  (best)          O(n)      O(1)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Brute force ->  every pair of lines
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {

    vector<int> h = {1, 8, 6, 2, 5, 4, 8, 3, 7};
    int best = 0;
    for (int i = 0; i < (int)h.size(); i++)
        for (int j = i + 1; j < (int)h.size(); j++)
            best = max(best, min(h[i], h[j]) * (j - i));
    cout << best << endl;                   // 49

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Two pointers (BEST) ->  compute area, move the shorter line
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int maxArea(const vector<int>& h) {
    int l = 0, r = h.size() - 1, best = 0;
    while (l < r) {
        best = max(best, min(h[l], h[r]) * (r - l));
        if (h[l] < h[r]) l++;
        else r--;
    }
    return best;
}

int main() {

    cout << maxArea({1, 8, 6, 2, 5, 4, 8, 3, 7}) << endl;  // 49
    cout << maxArea({1, 1}) << endl;                       // 1

    return 0;
}
