/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                            05.  ASSIGN COOKIES                            ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : sort both + two pointers  Source : LeetCode 455
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Child i is happy with a cookie of size >= g[i] (greed). Each child
 *    gets at most one cookie. Maximise the number of happy children.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        g = [1, 2, 3], s = [1, 1]       → 1
 *        g = [1, 2],    s = [1, 2, 3]    → 2
 *
 *  How to identify  (WHY GREEDY?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "match items of two lists", maximise matches
 *  ✔ Reason  : give each child the SMALLEST cookie that satisfies them.
 *    A bigger cookie wasted on a small greed could have made a greedier
 *    child happy (exchange argument). Least greedy child first.
 *
 *        g sorted: 1 2 3          s sorted: 1 1 3 4
 *
 *        child  greed  cookie tried       result
 *        ─────  ─────  ────────────────   ────────────────
 *          0      1    1 ✔                happy (cookie 0)
 *          1      2    1 ✘ skip, 3 ✔      happy (cookie 2)
 *          2      3    4 ✔                happy (cookie 3)   → 3
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME                 SPACE
 *   ───────────────────────────────  ───────────────────  ──────
 *   1. for each child scan cookies   O(n × m)             O(m)
 *   2. sort both + two pointers      O(n log n + m log m) O(1)
 */


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Sort both, two pointers ->  smallest cookie that fits
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int findContentChildren(vector<int> g, vector<int> s) {
    sort(g.begin(), g.end());
    sort(s.begin(), s.end());
    int child = 0;
    for (int c = 0; c < (int)s.size() && child < (int)g.size(); c++)
        if (s[c] >= g[child]) child++;      // this cookie works → next child
    return child;
}

int main() {

    cout << findContentChildren({1, 2, 3}, {1, 1}) << " "
         << findContentChildren({1, 2}, {1, 2, 3}) << " "
         << findContentChildren({1, 2, 3}, {4, 1, 3, 1}) << endl;   // 1 2 3

    return 0;
}
