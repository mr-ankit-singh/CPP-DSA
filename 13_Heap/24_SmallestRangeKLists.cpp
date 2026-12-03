/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║            24.  SMALLEST RANGE COVERING ELEMENTS FROM K LISTS             ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : K-way merge + track max     Source : LeetCode 632
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ k sorted lists. Find the smallest range [a, b] that contains at
 *    least ONE number from EACH list.
 *  ✔ Smaller range = smaller (b - a); tie → smaller a
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        Input  : [[4,10,15,24,26], [0,9,12,20], [5,18,22,30]]
 *        Output : [20, 24]
 *        20 from list 2,  22 from list 3,  24 from list 1
 *
 *  How to identify  (WHY HEAP?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal : "k sorted lists" + "one from each"
 *  ✔ Reason : keep ONE pointer in each list. The range is
 *    [min of pointers, max of pointers]. To make it smaller we must
 *    move the MIN pointer forward (moving the max only grows it).
 *    "Min of k pointers, again and again" → MIN-heap.
 *    The max we track with a simple variable (it only grows).
 *  ✔ Which heap? move the smallest next → MIN-heap {value, list, idx}
 *
 *  Approaches  (N = total elements)
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME              SPACE
 *   ───────────────────────────────  ────────────────  ──────
 *   1. merge all + sliding window    O(N log N)        O(N)
 *   2. min-heap + curMax  (best)     O(N log k)        O(k)
 *
 *  Dry run of approach 2
 *  ────────────────────────────────────────────────────────────────────────────
 *   heap (values)    min  max  range   best      move min's list
 *   ─────────────    ───  ───  ──────  ────────  ───────────────
 *   [0, 4, 5]          0    5  5       [0,5]     0 → 9
 *   [4, 5, 9]          4    9  5       [0,5]     4 → 10
 *   [5, 9, 10]         5   10  5       [0,5]     5 → 18
 *   [9, 10, 18]        9   18  9       [0,5]     9 → 12
 *   [10, 12, 18]      10   18  8       [0,5]     10 → 15
 *   [12, 15, 18]      12   18  6       [0,5]     12 → 20
 *   [15, 18, 20]      15   20  5       [0,5]     15 → 24
 *   [18, 20, 24]      18   24  6       [0,5]     18 → 22
 *   [20, 22, 24]      20   24  4       [20,24]   20 → (list ends) STOP
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Merge all + sliding window ->  sort {value, list}, shrink window
│  ✔ Window must contain all k list ids. Time O(N log N).
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>
using namespace std;

vector<int> smallestRange(const vector<vector<int>>& L) {
    vector<pair<int, int>> all;             // {value, list}
    for (int i = 0; i < (int)L.size(); i++)
        for (int x : L[i]) all.push_back({x, i});
    sort(all.begin(), all.end());

    vector<int> cnt(L.size(), 0);
    int covered = 0, l = 0, bestA = 0, bestB = INT_MAX;
    for (int r = 0; r < (int)all.size(); r++) {
        if (cnt[all[r].second]++ == 0) covered++;
        while (covered == (int)L.size()) {
            int a = all[l].first, b = all[r].first;
            if ((long long)b - a < (long long)bestB - bestA) {
                bestA = a; bestB = b;
            }
            if (--cnt[all[l].second] == 0) covered--;
            l++;
        }
    }
    return {bestA, bestB};
}

int main() {

    auto r = smallestRange({{4, 10, 15, 24, 26}, {0, 9, 12, 20},
                            {5, 18, 22, 30}});
    cout << r[0] << " " << r[1] << endl;    // 20 24

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Min-heap + current max (BEST) ->  pop min, push next of same list
│  ✔ Stop when any list runs out
│  ✔ Time O(N log k), Space O(k)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <queue>
#include <tuple>
#include <climits>
#include <functional>
using namespace std;

vector<int> smallestRange(const vector<vector<int>>& L) {
    using T = tuple<int, int, int>;         // {value, list, index}
    priority_queue<T, vector<T>, greater<T>> pq;
    int curMax = INT_MIN;
    for (int i = 0; i < (int)L.size(); i++) {
        pq.push({L[i][0], i, 0});
        curMax = max(curMax, L[i][0]);
    }

    int bestA = 0, bestB = INT_MAX;
    while (true) {
        auto [mn, li, idx] = pq.top();
        pq.pop();
        if ((long long)curMax - mn < (long long)bestB - bestA) {
            bestA = mn; bestB = curMax;
        }
        if (idx + 1 == (int)L[li].size()) break;  // a list is used up
        int nxt = L[li][idx + 1];
        pq.push({nxt, li, idx + 1});
        curMax = max(curMax, nxt);
    }
    return {bestA, bestB};
}

int main() {

    auto r = smallestRange({{4, 10, 15, 24, 26}, {0, 9, 12, 20},
                            {5, 18, 22, 30}});
    cout << r[0] << " " << r[1] << endl;    // 20 24

    auto s = smallestRange({{1, 2, 3}, {1, 2, 3}, {1, 2, 3}});
    cout << s[0] << " " << s[1] << endl;    // 1 1

    return 0;
}
