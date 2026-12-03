/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║              03.  DIFFERENCE ARRAY  —  RANGE UPDATES IN O(1)              ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  The problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Many updates "add v to every a[l..r]", then read the final array.
 *    Doing each update cell by cell = O(n) per update ✘
 *
 *  The trick  (prefix sum in reverse)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Keep D (size n + 1). For "add v to [l, r]":
 *        D[l]     += v      the effect STARTS at l
 *        D[r + 1] -= v      and STOPS after r
 *  ✔ At the end, a = prefix sum of D  (the +v spreads right until the
 *    -v cancels it)
 *
 *        n = 6, updates:  +2 on [1,3],  +3 on [2,5]
 *
 *        index    0   1   2   3   4   5   6
 *        D after  0  +2   0   0  -2   0   0     (+2 on [1,3])
 *        D after  0  +2  +3   0  -2   0  -3     (+3 on [2,5])
 *        prefix   0   2   5   5   3   3        ← final array ✔
 *
 *        check:   index 2 gets 2 + 3 = 5 ✔, index 4 gets only 3 ✔
 *
 *  Picture
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        +2 on [1,3]:   ·  ▓▓▓▓▓▓▓▓▓▓▓  ·   ·   ·
 *        +3 on [2,5]:   ·  ·   ████████████████
 *        D marks:          ↑+2 ↑+3      ↑-2         ↑-3 (past the end)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2D DIFFERENCE  (add v to a rectangle)                                   ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        D[r1][c1]     += v      D[r1][c2+1]   -= v
 *        D[r2+1][c1]   -= v      D[r2+1][c2+1] += v
 *        then take the 2D prefix sum of D
 *
 *        +  .  .  -          the 4 corners: the "-" stop the effect
 *        .  ░  ░  .          on the right and below, the extra "+"
 *        .  ░  ░  .          fixes the double stop at the far corner
 *        -  .  .  +
 *
 *  ✔ k updates + one final pass: O(k + n) instead of O(k × n)
 *  ✔ Same idea as the sweep line (15_Greedy/03): +1 at start, -1 at end
 */


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  1D difference array ->  2 updates, then prefix
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {

    int n = 6;
    vector<int> D(n + 1, 0);
    auto addRange = [&](int l, int r, int v) { D[l] += v; D[r + 1] -= v; };
    addRange(1, 3, 2);
    addRange(2, 5, 3);
    vector<int> a(n);
    int run = 0;
    for (int i = 0; i < n; i++) { run += D[i]; a[i] = run; }
    for (int x : a) cout << x << " ";
    cout << endl;                           // 0 2 5 5 3 3

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  2D difference ->  add to rectangles, then 2D prefix
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {

    int R = 3, C = 4;
    vector<vector<int>> D(R + 1, vector<int>(C + 1, 0));
    auto addRect = [&](int r1, int c1, int r2, int c2, int v) {
        D[r1][c1] += v;       D[r1][c2 + 1] -= v;
        D[r2 + 1][c1] -= v;   D[r2 + 1][c2 + 1] += v;
    };
    addRect(0, 0, 1, 1, 1);
    addRect(1, 1, 2, 3, 2);
    for (int i = 0; i < R; i++)             // 2D prefix in place
        for (int j = 0; j < C; j++) {
            if (i) D[i][j] += D[i - 1][j];
            if (j) D[i][j] += D[i][j - 1];
            if (i && j) D[i][j] -= D[i - 1][j - 1];
        }
    for (int i = 0; i < R; i++) {
        for (int j = 0; j < C; j++) cout << D[i][j] << " ";
        cout << endl;
    }
    // 1 1 0 0
    // 1 3 2 2
    // 0 2 2 2

    return 0;
}
