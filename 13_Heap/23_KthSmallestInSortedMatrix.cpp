/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║               23.  KTH SMALLEST ELEMENT IN A SORTED MATRIX                ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : K-way merge                 Source : LeetCode 378
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ n x n matrix, every ROW and every COLUMN is sorted ascending.
 *    Return the kth smallest element.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        matrix = [ 1   5   9 ]
 *                 [ 10  11  13 ]        k = 8
 *                 [ 12  13  15 ]
 *        sorted : 1 5 9 10 11 12 13 13 15  → 8th = 13
 *
 *  How to identify  (WHY HEAP?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal : "kth smallest" + "each row is sorted"
 *  ✔ Reason : every row is a sorted list → this is "merge n sorted
 *    lists" (file 21), but we stop after k pops. The heap holds one head
 *    per row; pop the min, push the next number in that row.
 *  ✔ Which heap? smallest next → MIN-heap of {value, row, col}
 *  ✔ Advanced: binary search on the VALUE is even better (approach 3)
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME                    SPACE
 *   ───────────────────────────────  ──────────────────────  ──────
 *   1. flatten + sort                O(n² log n)             O(n²)
 *   2. min-heap, k pops              O(n + k log n)          O(n)
 *   3. binary search on value        O(n log(max - min))     O(1)
 *
 *  Dry run of approach 2  (k = 8)
 *  ────────────────────────────────────────────────────────────────────────────
 *   heap starts with column 0: [1, 10, 12]
 *
 *   pop #   pop    push (right neighbour)
 *   ─────   ────   ─────────────────────
 *     1       1     5
 *     2       5     9
 *     3       9     -
 *     4      10    11
 *     5      11    13
 *     6      12    13
 *     7      13    -   (row 1 ends)
 *     8      13   → answer 13  ✔
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Flatten + sort ->  copy all n² values, sort, take [k-1]
│  ✔ Time O(n² log n). Ignores that rows are sorted.
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int kthSmallest(const vector<vector<int>>& m, int k) {
    vector<int> all;
    for (auto& row : m) all.insert(all.end(), row.begin(), row.end());
    sort(all.begin(), all.end());
    return all[k - 1];
}

int main() {

    vector<vector<int>> m = {{1, 5, 9}, {10, 11, 13}, {12, 13, 15}};
    cout << kthSmallest(m, 8) << endl;      // 13

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Min-heap K-way merge (heap answer) ->  push first column, pop k times
│  ✔ Time O(n + k log n), Space O(n)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <queue>
#include <tuple>
#include <functional>
using namespace std;

int kthSmallest(const vector<vector<int>>& m, int k) {
    int n = m.size();
    using T = tuple<int, int, int>;         // {value, row, col}
    priority_queue<T, vector<T>, greater<T>> pq;
    for (int r = 0; r < n; r++) pq.push({m[r][0], r, 0});

    int val = 0;
    for (int i = 0; i < k; i++) {
        auto [v, r, c] = pq.top();
        pq.pop();
        val = v;
        if (c + 1 < n) pq.push({m[r][c + 1], r, c + 1});
    }
    return val;
}

int main() {

    vector<vector<int>> m = {{1, 5, 9}, {10, 11, 13}, {12, 13, 15}};
    cout << kthSmallest(m, 8) << endl;      // 13
    cout << kthSmallest(m, 1) << endl;      // 1
    cout << kthSmallest({{-5}}, 1) << endl; // -5

    return 0;
}


/*
┌── Approach 3 ─────────────────────────────────────────────────────────────┐
│  Binary search on value (when NOT heap) ->  count numbers <= mid
│  ✔ Count from bottom-left corner in O(n) per guess
│  ✔ Time O(n log(max - min)), Space O(1)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int countLessEq(const vector<vector<int>>& m, int x) {
    int n = m.size(), r = n - 1, c = 0, cnt = 0;
    while (r >= 0 && c < n) {
        if (m[r][c] <= x) { cnt += r + 1; c++; }
        else r--;
    }
    return cnt;
}

int kthSmallest(const vector<vector<int>>& m, int k) {
    int n = m.size();
    int lo = m[0][0], hi = m[n - 1][n - 1];
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (countLessEq(m, mid) < k) lo = mid + 1;
        else hi = mid;
    }
    return lo;
}

int main() {

    vector<vector<int>> m = {{1, 5, 9}, {10, 11, 13}, {12, 13, 15}};
    cout << kthSmallest(m, 8) << endl;      // 13

    return 0;
}
