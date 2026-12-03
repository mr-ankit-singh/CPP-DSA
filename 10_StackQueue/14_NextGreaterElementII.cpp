/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║             14.  ★ NEXT GREATER ELEMENT II  (circular array)              ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Monotonic stack, loop twice  Source : LeetCode 503
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ The array is CIRCULAR: after the last element comes the first.
 *    For each element find the next greater one (searching around the
 *    circle), or -1.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        [1, 2, 1]    → [2, -1, 2]
 *
 *              ┌───────────────┐
 *              ▼               │
 *             [1] → [2] → [1] ─┘       the last 1 wraps to the first 1,
 *                                       then 2 → its answer is 2
 *
 *        [1, 2, 3, 4, 3]  → [2, 3, 4, -1, 4]
 *
 *  How to identify  (WHY MONOTONIC STACK?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : next greater + "circular"
 *  ✔ Trick   : pretend the array is written TWICE: [1,2,1,1,2,1].
 *    Loop i from 0 to 2n-1, use a[i % n]. Only PUSH indexes in the
 *    first round (i < n); the second round only answers the ones
 *    still waiting.
 *
 *  Stack state step by step  ([1, 2, 1], loop 2n = 6 times)
 *   (stack holds indexes, values shown)
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        i   i%n  value   pop & answer                stack (values)
 *        ─   ───  ─────   ──────────────────────────  ──────────────
 *        0   0    1       -                           [1]
 *        1   1    2       pop idx0 → ans[0] = 2       [2]
 *        2   2    1       -                           [2, 1]
 *        3   0    1       - (round 2, no push)        [2, 1]
 *        4   1    2       pop idx2 → ans[2] = 2       [2]
 *        5   2    1       -                           [2]
 *        end idx1 (value 2) never answered → -1
 *
 *        answer: [2, -1, 2] ✔
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME      SPACE
 *   ───────────────────────────────  ────────  ──────
 *   1. for each i, scan n-1 steps    O(n²)     O(1)
 *      around the circle
 *   2. monotonic stack, 2n loop      O(n)      O(n)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Brute force ->  check (i+1) % n, (i+2) % n, ... up to n-1 steps
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {

    vector<int> a = {1, 2, 3, 4, 3};
    int n = a.size();
    for (int i = 0; i < n; i++) {
        int ans = -1;
        for (int k = 1; k < n; k++)
            if (a[(i + k) % n] > a[i]) { ans = a[(i + k) % n]; break; }
        cout << ans << " ";                 // 2 3 4 -1 4
    }
    cout << endl;

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Monotonic stack, loop twice (BEST) ->  push only in the first round
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

vector<int> nextGreaterCircular(const vector<int>& a) {
    int n = a.size();
    vector<int> ans(n, -1), st;             // st holds indexes
    for (int i = 0; i < 2 * n; i++) {
        int x = a[i % n];
        while (!st.empty() && a[st.back()] < x) {
            ans[st.back()] = x;
            st.pop_back();
        }
        if (i < n) st.push_back(i);
    }
    return ans;
}

int main() {

    for (int x : nextGreaterCircular({1, 2, 1})) cout << x << " ";
    cout << endl;                           // 2 -1 2
    for (int x : nextGreaterCircular({1, 2, 3, 4, 3})) cout << x << " ";
    cout << endl;                           // 2 3 4 -1 4

    return 0;
}
