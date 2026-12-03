/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                     PREFIX SUM  (+ DIFFERENCE ARRAY)                      ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  What is a prefix sum?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ pre[i] = sum of the first i elements  (a[0] + ... + a[i-1])
 *  ✔ Build once in O(n). Then ANY range sum is O(1):
 *        sum(l..r) = pre[r + 1] - pre[l]
 *
 *        a   :      3    1    4    1    5
 *        index:     0    1    2    3    4
 *
 *        pre :  0   3    4    8    9   14         (pre has n+1 values)
 *               ▲ pre[0] = 0 (empty prefix)
 *
 *        sum(1..3) = pre[4] - pre[1] = 9 - 3 = 6   (1 + 4 + 1 ✔)
 *
 *        picture:   pre[4] = │3│1│4│1│
 *                   pre[1] = │3│
 *                   ───────────────────
 *                   diff   =   │1│4│1│   → the range 1..3
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  WHY / WHEN                                                          ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Many range-sum questions on an array that does NOT change
 *        brute force: each query O(n)  → q queries O(n × q)
 *        prefix sum : build O(n), each query O(1)
 *  ✔ "Subarray with sum = k" → sum(l..r) = k  ⇔  pre[r+1] - pre[l] = k
 *    ⇔  pre[l] = pre[r+1] - k  → look it up in a HASH MAP (file 15)
 *  ✘ Array changes often → Fenwick / segment tree (DSA/Tree file 07)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  2D PREFIX SUM                                                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ P[r][c] = sum of the rectangle from (0,0) to (r-1, c-1)
 *  ✔ Build : P[r][c] = a[r-1][c-1] + P[r-1][c] + P[r][c-1] - P[r-1][c-1]
 *  ✔ Query (r1,c1)..(r2,c2):
 *        P[r2+1][c2+1] - P[r1][c2+1] - P[r2+1][c1] + P[r1][c1]
 *
 *        ┌─────────┬────────┐
 *        │    A    │   B    │        wanted = D
 *        ├─────────┼────────┤        D = (A+B+C+D) - (A+B) - (A+C) + A
 *        │    C    │   D    │        (A was subtracted twice → add back)
 *        └─────────┴────────┘
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  DIFFERENCE ARRAY  (the reverse idea)                                ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Many updates "add x to every element in l..r", then read all
 *  ✔ diff[l] += x,  diff[r+1] -= x   → O(1) per update
 *    At the end, prefix sum of diff = final array
 *
 *        add 5 to range 1..3 of [0,0,0,0,0]:
 *
 *        diff   : [0, 5, 0, 0, -5, 0]
 *        prefix : [0, 5, 5, 5, 0]          ✔
 *
 *  ✔ Real-world: train seat bookings, "how many people at each stop"
 */


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Prefix sum + range query ->  pre[r+1] - pre[l]
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {

    vector<int> a = {3, 1, 4, 1, 5};
    int n = a.size();
    vector<long long> pre(n + 1, 0);
    for (int i = 0; i < n; i++) pre[i + 1] = pre[i] + a[i];

    auto rangeSum = [&](int l, int r) { return pre[r + 1] - pre[l]; };
    cout << rangeSum(1, 3) << endl;         // 6
    cout << rangeSum(0, 4) << endl;         // 14
    cout << rangeSum(2, 2) << endl;         // 4

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Brute force vs prefix ->  same answers, different speed
│  ✔ 3 queries on daily sales
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {

    vector<int> sales = {120, 80, 150, 90, 200, 60, 110};   // Mon..Sun
    vector<pair<int, int>> q = {{0, 2}, {3, 6}, {1, 5}};

    for (auto [l, r] : q) {                 // brute: O(n) each
        int s = 0;
        for (int i = l; i <= r; i++) s += sales[i];
        cout << s << " ";                   // 350 460 580
    }
    cout << endl;

    vector<int> pre(sales.size() + 1, 0);   // prefix: O(1) each
    for (int i = 0; i < (int)sales.size(); i++) pre[i + 1] = pre[i] + sales[i];
    for (auto [l, r] : q) cout << pre[r + 1] - pre[l] << " ";   // 350 460 580
    cout << endl;

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  2D prefix sum ->  rectangle sum in O(1)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {

    vector<vector<int>> a = {{1, 2, 3},
                             {4, 5, 6},
                             {7, 8, 9}};
    int R = 3, C = 3;
    vector<vector<int>> P(R + 1, vector<int>(C + 1, 0));
    for (int r = 1; r <= R; r++)
        for (int c = 1; c <= C; c++)
            P[r][c] = a[r - 1][c - 1] + P[r - 1][c] + P[r][c - 1]
                      - P[r - 1][c - 1];

    auto rect = [&](int r1, int c1, int r2, int c2) {
        return P[r2 + 1][c2 + 1] - P[r1][c2 + 1] - P[r2 + 1][c1]
               + P[r1][c1];
    };
    cout << rect(1, 1, 2, 2) << endl;       // 28 (5+6+8+9)
    cout << rect(0, 0, 2, 2) << endl;       // 45

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Difference array ->  many range adds, read once at the end
│  ✔ Bus stops: passengers get on at l, get off after r
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <array>
using namespace std;

int main() {

    int stops = 6;
    vector<int> diff(stops + 1, 0);
    // {people, from stop, to stop}
    vector<array<int, 3>> trips = {{3, 0, 2}, {2, 1, 4}, {5, 3, 5}};
    for (auto [p, l, r] : trips) { diff[l] += p; diff[r + 1] -= p; }

    int cur = 0;
    for (int i = 0; i < stops; i++) {
        cur += diff[i];
        cout << cur << " ";                 // 3 5 5 7 7 5
    }
    cout << endl;

    return 0;
}
