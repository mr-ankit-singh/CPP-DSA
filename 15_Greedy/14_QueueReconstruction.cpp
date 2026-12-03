/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                    14.  QUEUE RECONSTRUCTION BY HEIGHT                    ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : tallest first, insert at index k  Source : LeetCode 406
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ people[i] = [h, k]: height h, and exactly k people in front with
 *    height >= h. Rebuild the queue.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        [[7,0],[4,4],[7,1],[5,0],[6,1],[5,2]]
 *        → [[5,0],[7,0],[5,2],[6,1],[4,4],[7,1]]
 *
 *  How to identify  (WHY TALLEST FIRST?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : each person's rule counts only TALLER (or equal) people
 *  ✔ Reason  : place the tallest people first. A shorter person added
 *    later is INVISIBLE to them (doesn't change their k). So when we
 *    insert person [h, k], everyone already placed is >= h, and we
 *    just put them at index k.
 *    Sort: height DESC, and for equal height k ASC.
 *
 *        sorted: [7,0] [7,1] [6,1] [5,0] [5,2] [4,4]
 *
 *        insert   at index   queue after
 *        ──────   ────────   ──────────────────────────────────
 *        [7,0]       0       [7,0]
 *        [7,1]       1       [7,0] [7,1]
 *        [6,1]       1       [7,0] [6,1] [7,1]
 *        [5,0]       0       [5,0] [7,0] [6,1] [7,1]
 *        [5,2]       2       [5,0] [7,0] [5,2] [6,1] [7,1]
 *        [4,4]       4       [5,0] [7,0] [5,2] [6,1] [4,4] [7,1] ✔
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME      SPACE
 *   ───────────────────────────────  ────────  ──────
 *   1. sort + insert into a vector   O(n²)     O(n)
 *      (n <= 2000 so this is fine)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Sort (h desc, k asc) + insert at k
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

vector<vector<int>> reconstructQueue(vector<vector<int>> p) {
    sort(p.begin(), p.end(), [](auto& a, auto& b) {
        return a[0] != b[0] ? a[0] > b[0] : a[1] < b[1];
    });
    vector<vector<int>> q;
    for (auto& x : p) q.insert(q.begin() + x[1], x);
    return q;
}

int main() {

    auto q = reconstructQueue({{7, 0}, {4, 4}, {7, 1}, {5, 0}, {6, 1}, {5, 2}});
    for (auto& x : q) cout << "[" << x[0] << "," << x[1] << "] ";
    cout << endl;   // [5,0] [7,0] [5,2] [6,1] [4,4] [7,1]

    return 0;
}
