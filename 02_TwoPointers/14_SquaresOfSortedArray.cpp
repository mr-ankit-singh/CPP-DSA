/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                      14.  SQUARES OF A SORTED ARRAY                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Opposite ends, fill back    Source : LeetCode 977
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Sorted array (may have negatives). Return the squares, sorted.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        [-4, -1, 0, 3, 10]   →   [0, 1, 9, 16, 100]
 *
 *  How to identify  (WHY TWO POINTERS?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : sorted + negatives + squares / absolute values
 *  ✔ Reason  : the BIGGEST square is always at one of the two ENDS
 *    (most negative or most positive). Compare |a[l]| and |a[r]|,
 *    put the bigger square at the END of the result, move that pointer.
 *
 *        a   : [-4, -1, 0, 3, 10]
 *                l              r      100 > 16 → res[4] = 100, r--
 *                l          r          16 > 9   → res[3] = 16,  l++
 *                    l      r          9 > 1    → res[2] = 9,   r--
 *                    l  r              1 > 0    → res[1] = 1,   l++
 *                       lr             0        → res[0] = 0
 *        res : [0, 1, 9, 16, 100] ✔
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME          SPACE
 *   ───────────────────────────────  ────────────  ──────
 *   1. square all, then sort         O(n log n)    O(1)
 *   2. two pointers from ends        O(n)          O(n) output
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Square + sort ->  simple, ignores the sorted input
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {

    vector<int> a = {-4, -1, 0, 3, 10};
    for (int& x : a) x *= x;
    sort(a.begin(), a.end());
    for (int x : a) cout << x << " ";       // 0 1 9 16 100
    cout << endl;

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Two pointers (BEST) ->  bigger absolute value goes to the back
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <cstdlib>
using namespace std;

vector<int> sortedSquares(const vector<int>& a) {
    int n = a.size(), l = 0, r = n - 1;
    vector<int> res(n);
    for (int k = n - 1; k >= 0; k--) {
        if (abs(a[l]) > abs(a[r])) { res[k] = a[l] * a[l]; l++; }
        else { res[k] = a[r] * a[r]; r--; }
    }
    return res;
}

int main() {

    for (int x : sortedSquares({-4, -1, 0, 3, 10})) cout << x << " ";
    cout << endl;                           // 0 1 9 16 100
    for (int x : sortedSquares({-7, -3, 2, 3, 11})) cout << x << " ";
    cout << endl;                           // 4 9 9 49 121

    return 0;
}
