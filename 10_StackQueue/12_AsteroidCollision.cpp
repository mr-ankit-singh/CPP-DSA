/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                          12.  ASTEROID COLLISION                          ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Stack, compare with the top  Source : LeetCode 735
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Each asteroid: |value| = size, sign = direction (+ right, - left).
 *    Same speed. When a right-mover meets a left-mover, the smaller
 *    explodes; equal sizes both explode. Return the survivors.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        [5, 10, -5]    → [5, 10]       (-5 hits 10 and explodes)
 *        [8, -8]        → []            (equal → both gone)
 *        [10, 2, -5]    → [10]          (-5 kills 2, then dies at 10)
 *
 *        10 →   2 →   ← 5
 *               ✗ (2 < 5)
 *        10 →         ← 5
 *        ✓            ✗ (5 < 10)
 *
 *  How to identify  (WHY STACK?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : each new item interacts with the PREVIOUS survivors,
 *    nearest first, possibly removing several of them
 *  ✔ Reason  : survivors so far sit in a stack. A new LEFT-mover only
 *    meets RIGHT-movers on top of the stack; fight the top repeatedly
 *    (pop the losers) until it dies or the top isn't a right-mover.
 *
 *  Stack state step by step  ([10, 2, -5])
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        new    top    fight                        stack
 *        ───    ───    ───────────────────────────  ─────────
 *        10     -      push                         [10]
 *        2      10     both move right → push       [10, 2]
 *        -5     2      2 < 5 → pop 2, -5 continues  [10]
 *               10     10 > 5 → -5 explodes         [10]   ✔
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME      SPACE
 *   ───────────────────────────────  ────────  ──────
 *   1. simulate pairwise, repeat     O(n²)     O(n)
 *   2. stack  (best)                 O(n)      O(n)
 */


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Stack (BEST) ->  a left-mover fights right-movers on top
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <cstdlib>
using namespace std;

vector<int> asteroidCollision(const vector<int>& a) {
    vector<int> st;
    for (int x : a) {
        bool alive = true;
        while (alive && x < 0 && !st.empty() && st.back() > 0) {
            if (st.back() < -x) st.pop_back();          // top explodes
            else if (st.back() == -x) { st.pop_back(); alive = false; }
            else alive = false;                         // x explodes
        }
        if (alive) st.push_back(x);
    }
    return st;
}

int main() {

    for (auto v : {vector<int>{5, 10, -5}, vector<int>{8, -8},
                   vector<int>{10, 2, -5}, vector<int>{-2, -1, 1, 2}}) {
        cout << "[";
        for (int x : asteroidCollision(v)) cout << x << " ";
        cout << "] ";
    }
    cout << endl;               // [5 10 ] [] [10 ] [-2 -1 1 2 ]

    return 0;
}
