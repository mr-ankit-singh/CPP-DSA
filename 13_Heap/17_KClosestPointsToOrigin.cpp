/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                      17.  K CLOSEST POINTS TO ORIGIN                      ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Top-K                       Source : LeetCode 973
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Given points (x, y), return the k points closest to (0, 0)
 *  ✔ Distance = sqrt(x*x + y*y). Compare x*x + y*y (no sqrt needed).
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        Input  : points = [[3,3], [5,-1], [-2,4]],  k = 2
 *        Output : [[3,3], [-2,4]]
 *        dist^2 : (3,3) → 18   (5,-1) → 26   (-2,4) → 20
 *
 *  How to identify  (WHY HEAP?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal : "k closest" → the word K
 *  ✔ Reason : keep the k closest seen so far. A new point must be
 *    compared with the FARTHEST of those k, and the farthest is thrown
 *    out. "Farthest again and again" → MAX-heap by distance.
 *  ✔ Which heap? k CLOSEST (smallest distance) → MAX-heap of size k
 *  ✔ Real-world: "show 5 nearest restaurants" in a food app
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME              SPACE
 *   ───────────────────────────────  ────────────────  ──────
 *   1. sort all by distance          O(N log N)        O(N)
 *   2. max-heap of size k  (best)    O(N log k)        O(k)
 *
 *  Dry run of approach 2  (k = 2)
 *  ────────────────────────────────────────────────────────────────────────────
 *   point    dist   heap {dist, idx} (max first)     pop
 *   ──────   ────   ──────────────────────────────   ──────────
 *   (3,3)     18    [{18,0}]
 *   (5,-1)    26    [{26,1}, {18,0}]
 *   (-2,4)    20    [{26,1}, {20,2}, {18,0}]         {26,1}
 *   left: (3,3), (-2,4)  ✔
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Sort by distance ->  sort with a lambda, take first k
│  ✔ Time O(N log N)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

vector<vector<int>> kClosest(vector<vector<int>> p, int k) {
    sort(p.begin(), p.end(), [](const auto& a, const auto& b) {
        return a[0] * a[0] + a[1] * a[1] < b[0] * b[0] + b[1] * b[1];
    });
    return vector<vector<int>>(p.begin(), p.begin() + k);
}

int main() {

    for (auto& pt : kClosest({{3, 3}, {5, -1}, {-2, 4}}, 2))
        cout << "(" << pt[0] << "," << pt[1] << ") ";
    cout << endl;                           // (3,3) (-2,4)

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Max-heap of size k (BEST) ->  heap of {dist, index}
│  ✔ Time O(N log k), Space O(k)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <queue>
using namespace std;

vector<vector<int>> kClosest(const vector<vector<int>>& p, int k) {
    priority_queue<pair<int, int>> pq;      // {dist^2, index}
    for (int i = 0; i < (int)p.size(); i++) {
        int d = p[i][0] * p[i][0] + p[i][1] * p[i][1];
        pq.push({d, i});
        if ((int)pq.size() > k) pq.pop();   // remove the farthest
    }
    vector<vector<int>> res;
    while (!pq.empty()) {
        res.push_back(p[pq.top().second]);
        pq.pop();
    }
    return res;
}

int main() {

    for (auto& pt : kClosest({{3, 3}, {5, -1}, {-2, 4}}, 2))
        cout << "(" << pt[0] << "," << pt[1] << ") ";
    cout << endl;                           // (-2,4) (3,3)

    for (auto& pt : kClosest({{1, 3}, {-2, 2}}, 1))
        cout << "(" << pt[0] << "," << pt[1] << ") ";
    cout << endl;                           // (-2,2)

    return 0;
}
