/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                            01.  1D PREFIX SUM                             ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  The idea
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ P[i] = sum of the FIRST i elements (a[0] .. a[i-1]), P[0] = 0
 *  ✔ sum of a[l..r] = P[r + 1] - P[l]
 *
 *        a     =     3   1   4   1   5   9
 *        index =     0   1   2   3   4   5
 *
 *        P     =  0   3   4   8   9  14  23
 *        P idx =  0   1   2   3   4   5   6
 *
 *        sum(2..4) = a2 + a3 + a4 = 4 + 1 + 5 = 10
 *                  = P[5] - P[2] = 14 - 4 = 10 ✔
 *
 *  Why it works  (the common part cancels)
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        P[5] = a0 + a1 + a2 + a3 + a4
 *        P[2] = a0 + a1
 *        ─────────────────────────────── −
 *                         a2 + a3 + a4
 *
 *        ├──── P[2] ────┤├──── wanted ────┤
 *        ├─────────────── P[5] ───────────┤
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  WHY THE EXTRA 0 AT THE FRONT (size n + 1)?                          ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        without it, sum(0..r) needs a special case (no P[-1]).
 *        with P[0] = 0, every range uses the same formula:
 *            sum(0..r) = P[r+1] - P[0] = P[r+1]
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  COST                                                                ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        build O(n), each query O(1), memory O(n)
 *        q queries: O(n + q) instead of O(n × q)
 *
 *  ⚠ Use long long when sums can pass 2 × 10⁹
 *  ⚠ Works only if the array does NOT change. Changing values +
 *    range queries → Fenwick / segment tree.
 */


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Build P and answer range queries
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {

    vector<int> a = {3, 1, 4, 1, 5, 9};
    int n = a.size();
    vector<long long> P(n + 1, 0);
    for (int i = 0; i < n; i++) P[i + 1] = P[i] + a[i];
    for (long long x : P) cout << x << " ";
    cout << endl;                           // 0 3 4 8 9 14 23

    auto sum = [&](int l, int r) { return P[r + 1] - P[l]; };
    cout << sum(2, 4) << " " << sum(0, 5) << " " << sum(3, 3) << endl;
    // 10 23 1

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  STL ->  partial_sum builds the running sums
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <numeric>
using namespace std;

int main() {

    vector<int> a = {3, 1, 4, 1, 5, 9}, P(a.size());
    partial_sum(a.begin(), a.end(), P.begin());   // inclusive: P[i] = a0..ai
    for (int x : P) cout << x << " ";
    cout << endl;                           // 3 4 8 9 14 23
    // inclusive form: sum(l..r) = P[r] - (l ? P[l-1] : 0)
    cout << P[4] - P[1] << endl;            // 10  (sum of a[2..4])

    return 0;
}
