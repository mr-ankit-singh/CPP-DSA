/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                   25.  FIND K PAIRS WITH SMALLEST SUMS                    ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : K-way merge                 Source : LeetCode 373
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Two SORTED arrays a and b. A pair = (a[i], b[j]).
 *    Return the k pairs with the smallest sums.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        Input  : a = [1, 7, 11],  b = [2, 4, 6],  k = 3
 *        Output : [1,2]  [1,4]  [1,6]      (sums 3, 5, 7)
 *
 *  How to identify  (WHY HEAP?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal : "k pairs" + "smallest" + sorted arrays
 *  ✔ Reason : imagine a grid: row i = a[i] paired with every b[j].
 *    Each ROW is sorted by sum (because b is sorted). So it is
 *    "merge n sorted rows, take first k" = files 21 / 23!
 *    Start with (i, 0) for each row; pop the smallest sum, push
 *    (i, j+1) from the same row.
 *  ✔ Which heap? smallest sum next → MIN-heap {sum, i, j}
 *
 *            b:   2    4    6
 *        a: 1 [   3    5    7 ]   ◄ each row is sorted
 *           7 [   9   11   13 ]
 *          11 [  13   15   17 ]
 *
 *  Approaches  (n, m = sizes)
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME                 SPACE
 *   ───────────────────────────────  ───────────────────  ──────
 *   1. all pairs + max-heap of k     O(n m log k)         O(k)
 *   2. row-wise min-heap  (best)     O(k log min(n,k))    O(n)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  All pairs + max-heap of size k ->  try every pair, keep k smallest
│  ✔ Time O(n * m * log k). Too slow for big arrays.
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <queue>
#include <tuple>
#include <algorithm>
using namespace std;

vector<pair<int, int>> kSmallestPairs(const vector<int>& a,
                                      const vector<int>& b, int k) {
    priority_queue<tuple<int, int, int>> pq;    // {sum, x, y} max-heap
    for (int x : a)
        for (int y : b) {
            pq.push({x + y, x, y});
            if ((int)pq.size() > k) pq.pop();
        }
    vector<pair<int, int>> res;
    while (!pq.empty()) {
        auto [s, x, y] = pq.top();
        pq.pop();
        res.push_back({x, y});
    }
    reverse(res.begin(), res.end());
    return res;
}

int main() {

    for (auto [x, y] : kSmallestPairs({1, 7, 11}, {2, 4, 6}, 3))
        cout << "[" << x << "," << y << "] ";   // [1,2] [1,4] [1,6]
    cout << endl;

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Row-wise min-heap (BEST) ->  push (i, 0) for first k rows,
│                                pop smallest, push (i, j+1)
│  ✔ Time O(k log min(n, k)), Space O(min(n, k))
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <queue>
#include <tuple>
#include <functional>
using namespace std;

vector<pair<int, int>> kSmallestPairs(const vector<int>& a,
                                      const vector<int>& b, int k) {
    using T = tuple<int, int, int>;         // {sum, i, j}
    priority_queue<T, vector<T>, greater<T>> pq;
    vector<pair<int, int>> res;
    if (a.empty() || b.empty()) return res;

    for (int i = 0; i < (int)a.size() && i < k; i++)
        pq.push({a[i] + b[0], i, 0});

    while (!pq.empty() && (int)res.size() < k) {
        auto [s, i, j] = pq.top();
        pq.pop();
        res.push_back({a[i], b[j]});
        if (j + 1 < (int)b.size()) pq.push({a[i] + b[j + 1], i, j + 1});
    }
    return res;
}

int main() {

    for (auto [x, y] : kSmallestPairs({1, 7, 11}, {2, 4, 6}, 3))
        cout << "[" << x << "," << y << "] ";   // [1,2] [1,4] [1,6]
    cout << endl;

    for (auto [x, y] : kSmallestPairs({1, 1, 2}, {1, 2, 3}, 2))
        cout << "[" << x << "," << y << "] ";   // [1,1] [1,1]
    cout << endl;

    return 0;
}
