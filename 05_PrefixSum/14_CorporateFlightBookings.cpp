/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                      14.  CORPORATE FLIGHT BOOKINGS                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : difference array, then prefix  Source : LeetCode 1109
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ n flights labelled 1..n. bookings[i] = [first, last, seats]: add
 *    `seats` to every flight from first to last. Return the total for
 *    each flight.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        bookings = [[1,2,10],[2,3,20],[2,5,25]],  n = 5
 *        → [10, 55, 45, 25, 25]
 *
 *  How to identify  (WHY DIFFERENCE ARRAY?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "add a value to a RANGE" many times, read all at the end
 *  ✔ Reason  : file 03 directly: D[first] += s, D[last + 1] -= s,
 *    answer = prefix sums of D. (Labels are 1-based → shift by 1.)
 *
 *        flight          1    2    3    4    5    (6)
 *        [1,2,10]       +10       -10
 *        [2,3,20]            +20       -20
 *        [2,5,25]            +25                  -25
 *        ───────────────────────────────────────────
 *        D              10   45  -10  -20    0
 *        prefix         10   55   45   25   25    ✔
 *
 *  Approaches  (m bookings)
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME         SPACE
 *   ───────────────────────────────  ───────────  ──────
 *   1. add seat by seat              O(m × n)     O(n)
 *   2. difference array  (best)      O(m + n)     O(n)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Brute force ->  loop over each booking's range
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

vector<int> corpFlightBookings(const vector<vector<int>>& b, int n) {
    vector<int> res(n, 0);
    for (auto& x : b)
        for (int f = x[0]; f <= x[1]; f++) res[f - 1] += x[2];
    return res;
}

int main() {

    for (int v : corpFlightBookings({{1, 2, 10}, {2, 3, 20}, {2, 5, 25}}, 5))
        cout << v << " ";
    cout << endl;                           // 10 55 45 25 25

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Difference array (BEST)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

vector<int> corpFlightBookings(const vector<vector<int>>& b, int n) {
    vector<int> D(n + 1, 0);
    for (auto& x : b) {
        D[x[0] - 1] += x[2];                // 1-based → 0-based
        D[x[1]] -= x[2];                    // (last - 1) + 1
    }
    vector<int> res(n);
    int run = 0;
    for (int i = 0; i < n; i++) res[i] = run += D[i];
    return res;
}

int main() {

    for (int v : corpFlightBookings({{1, 2, 10}, {2, 3, 20}, {2, 5, 25}}, 5))
        cout << v << " ";
    cout << endl;                           // 10 55 45 25 25

    return 0;
}
