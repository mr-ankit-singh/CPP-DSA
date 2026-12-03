/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                            23.  ★ 132 PATTERN                             ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Decreasing stack from the right + "third" value  LC 456
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Is there i < j < k with nums[i] < nums[k] < nums[j] ?
 *    (shape: low, HIGH, middle  →  "1 3 2")
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        [1, 2, 3, 4]       → false
 *        [3, 1, 4, 2]       → true    (1, 4, 2)
 *        [-1, 3, 2, 0]      → true    (-1, 3, 2)
 *
 *                 4
 *                 █
 *                 █     2          "3" = 4 (peak)
 *            1    █     █          "2" = 2 (after the peak, lower)
 *            █    █     █          "1" = 1 (before, lower than "2")
 *           [1]  [4]   [2]
 *
 *  How to identify  (WHY MONOTONIC STACK?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : find a triple with an ORDER + SIZE shape (i<j<k and
 *    a "middle" value) → think "previous / next greater" ideas
 *  ✔ Trick   : walk from the RIGHT. Keep a DECREASING stack of
 *    candidates for "3". When a bigger value arrives, it pops smaller
 *    ones → each popped value is a valid "2" (it is to the right of
 *    a bigger "3"). Keep the LARGEST such "2" in a variable `third`.
 *    If we ever see a value < third → that's the "1" → TRUE.
 *
 *  Stack state step by step  ([3, 1, 4, 2], walk right → left)
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        i  val  val < third?   pop smaller (→ third)    stack   third
 *        ─  ───  ────────────   ──────────────────────   ─────   ─────
 *        3   2   2 < -∞ no      -                        [2]     -∞
 *        2   4   4 < -∞ no      pop 2 → third = 2        [4]      2
 *        1   1   1 < 2  YES ✔   found 1, 4, 2
 *
 *        → true
 *
 *  Why largest third? A bigger "2" makes it EASIER for a "1" to be
 *  smaller than it, and the "3" that popped it is still to its left.
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME      SPACE
 *   ───────────────────────────────  ────────  ──────
 *   1. all triples                   O(n³)     O(1)
 *   2. prefix min as "1", scan k     O(n²)     O(1)
 *   3. stack from the right (best)   O(n)      O(n)
 */


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Prefix minimum ->  for each j, the best "1" is min(nums[0..j-1])
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>
using namespace std;

bool find132(const vector<int>& a) {
    int mn = INT_MAX;
    for (int j = 0; j < (int)a.size(); j++) {
        mn = min(mn, a[j]);                 // best "1" up to j
        for (int k = j + 1; k < (int)a.size(); k++)
            if (mn < a[k] && a[k] < a[j]) return true;
    }
    return false;
}

int main() {

    cout << boolalpha << find132({1, 2, 3, 4}) << " "
         << find132({3, 1, 4, 2}) << " "
         << find132({-1, 3, 2, 0}) << endl;     // false true true

    return 0;
}


/*
┌── Approach 3 ─────────────────────────────────────────────────────────────┐
│  Stack from the right (BEST) ->  popped values become "third" ("2")
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <climits>
using namespace std;

bool find132pattern(const vector<int>& a) {
    vector<int> st;                         // candidates for "3"
    long long third = LLONG_MIN;            // best "2" so far
    for (int i = a.size() - 1; i >= 0; i--) {
        if (a[i] < third) return true;      // a[i] is the "1"
        while (!st.empty() && st.back() < a[i]) {
            third = st.back();              // a[i] is a "3" for it
            st.pop_back();
        }
        st.push_back(a[i]);
    }
    return false;
}

int main() {

    cout << boolalpha;
    cout << find132pattern({1, 2, 3, 4}) << endl;       // false
    cout << find132pattern({3, 1, 4, 2}) << endl;       // true
    cout << find132pattern({-1, 3, 2, 0}) << endl;      // true
    cout << find132pattern({1, 0, 1, -4, -3}) << endl;  // false

    return 0;
}
