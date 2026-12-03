/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                               09.  ★ CANDY                                ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : two passes (left rule, right rule)  Source : LC 135 (Hard)
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Children in a line with ratings. Each child gets >= 1 candy. A
 *    child with a HIGHER rating than a neighbour gets MORE candies than
 *    that neighbour. Minimum total candies?
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        ratings = [1, 0, 2]   → 5   (2, 1, 2)
 *        ratings = [1, 2, 2]   → 4   (1, 2, 1)
 *
 *  How to identify  (WHY TWO PASSES?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : a rule about BOTH neighbours (left and right)
 *  ✔ Reason  : split the rule in two and satisfy each with one pass:
 *        pass 1 (L→R): if r[i] > r[i-1]  → c[i] = c[i-1] + 1
 *        pass 2 (R→L): if r[i] > r[i+1]  → c[i] = max(c[i], c[i+1] + 1)
 *    max() keeps pass 1's rule true while fixing the right side.
 *    Each value is the SMALLEST that satisfies its constraints → min.
 *
 *        ratings :  1   3   4   5   2
 *
 *        start   :  1   1   1   1   1
 *        L → R   :  1   2   3   4   1     rising run 1,3,4,5
 *        R → L   :  1   2   3   4   1     5 > 2: max(4, 1+1) = 4
 *                                         total = 11
 *
 *        ratings :  1   0   2
 *        L → R   :  1   1   2
 *        R → L   :  2   1   2             1 > 0: max(1, 1+1) = 2
 *                                         total = 5 ✔
 *
 *        rating   █         peaks need more than both sides:
 *        mountain █ █   █   the two passes measure the slope length
 *                 █ █ █ █   from each side and take the bigger one
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME      SPACE
 *   ───────────────────────────────  ────────  ──────
 *   1. repeat fixing passes until    O(n²)     O(n)
 *      nothing changes
 *   2. two passes  (best)            O(n)      O(n)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Keep fixing violations until stable ->  correct but slow
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int candy(const vector<int>& r) {
    int n = r.size();
    vector<int> c(n, 1);
    bool changed = true;
    while (changed) {
        changed = false;
        for (int i = 0; i < n; i++) {
            if (i > 0 && r[i] > r[i - 1] && c[i] <= c[i - 1])
                { c[i] = c[i - 1] + 1; changed = true; }
            if (i + 1 < n && r[i] > r[i + 1] && c[i] <= c[i + 1])
                { c[i] = c[i + 1] + 1; changed = true; }
        }
    }
    int total = 0;
    for (int x : c) total += x;
    return total;
}

int main() {

    cout << candy({1, 0, 2}) << " " << candy({1, 2, 2}) << " "
         << candy({1, 3, 4, 5, 2}) << endl;     // 5 4 11

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Two passes (BEST) ->  left rule, then right rule with max
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int candy(const vector<int>& r) {
    int n = r.size();
    vector<int> c(n, 1);
    for (int i = 1; i < n; i++)
        if (r[i] > r[i - 1]) c[i] = c[i - 1] + 1;
    for (int i = n - 2; i >= 0; i--)
        if (r[i] > r[i + 1]) c[i] = max(c[i], c[i + 1] + 1);
    int total = 0;
    for (int x : c) total += x;
    return total;
}

int main() {

    cout << candy({1, 0, 2}) << " " << candy({1, 2, 2}) << " "
         << candy({1, 3, 4, 5, 2}) << endl;     // 5 4 11

    return 0;
}
