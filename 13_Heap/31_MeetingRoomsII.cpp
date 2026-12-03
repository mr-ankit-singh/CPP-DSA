/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                  31.  MEETING ROOMS II  (MINIMUM ROOMS)                   ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Intervals + min-heap        Source : LeetCode 253
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Given meeting times [start, end), find the minimum number of
 *    rooms needed so that no two meetings in one room overlap
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        Input  : [[0, 30], [5, 10], [15, 20]]
 *        Output : 2
 *
 *        time  0    5    10   15   20        30
 *              [============ 0-30 ============)     room 1
 *                   [=5-10=)  [=15-20)               room 2
 *
 *  How to identify  (WHY HEAP?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal : "minimum rooms / machines / platforms" with intervals
 *  ✔ Reason : go through meetings by START time. For a new meeting we
 *    only care about the room that becomes free FIRST (smallest end
 *    time). If it is free → reuse it, else open a new room.
 *    "Smallest end time, again and again" → MIN-heap of end times.
 *    The heap size at the end = rooms used.
 *  ✔ Which heap? earliest end next → MIN-heap of end times
 *  ✔ Same question: "minimum platforms at a railway station"
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME              SPACE
 *   ───────────────────────────────  ────────────────  ──────
 *   1. check every start point       O(N^2)            O(1)
 *   2. sort + min-heap of ends       O(N log N)        O(N)
 *   3. sort starts & ends, 2 ptrs    O(N log N)        O(N)
 *
 *  Dry run of approach 2   (sorted: [0,30] [5,10] [15,20])
 *  ────────────────────────────────────────────────────────────────────────────
 *   meeting   heap top (earliest end)   free?    heap after
 *   ───────   ───────────────────────   ──────   ──────────
 *   [0,30]    (empty)                   -        [30]
 *   [5,10]    30                        no       [10, 30]
 *   [15,20]   10                        yes→pop  [20, 30]
 *   rooms = heap size = 2  ✔
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Brute force ->  at each meeting's start, count meetings running
│  ✔ Max count over all starts = answer. Time O(N^2).
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int minRooms(const vector<pair<int, int>>& m) {
    int best = 0;
    for (auto [t, e0] : m) {
        int running = 0;
        for (auto [s, e] : m)
            if (s <= t && t < e) running++;
        best = max(best, running);
    }
    return best;
}

int main() {

    cout << minRooms({{0, 30}, {5, 10}, {15, 20}}) << endl;   // 2
    cout << minRooms({{7, 10}, {2, 4}}) << endl;              // 1

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Sort + min-heap of end times (heap answer) ->
│        if top <= start: reuse (pop), then push this end
│  ✔ Time O(N log N), Space O(N)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <functional>
using namespace std;

int minRooms(vector<pair<int, int>> m) {
    sort(m.begin(), m.end());               // by start time
    priority_queue<int, vector<int>, greater<int>> ends;
    for (auto [s, e] : m) {
        if (!ends.empty() && ends.top() <= s) ends.pop();   // reuse
        ends.push(e);
    }
    return ends.size();
}

int main() {

    cout << minRooms({{0, 30}, {5, 10}, {15, 20}}) << endl;   // 2
    cout << minRooms({{7, 10}, {2, 4}}) << endl;              // 1
    cout << minRooms({{1, 5}, {2, 6}, {3, 7}, {6, 8}}) << endl;   // 3

    return 0;
}


/*
┌── Approach 3 ─────────────────────────────────────────────────────────────┐
│  Two pointers (no heap) ->  sort starts and ends separately
│  ✔ A start before the next end → one more room; else reuse
│  ✔ Time O(N log N)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int minRooms(const vector<pair<int, int>>& m) {
    vector<int> st, en;
    for (auto [s, e] : m) { st.push_back(s); en.push_back(e); }
    sort(st.begin(), st.end());
    sort(en.begin(), en.end());

    int rooms = 0, j = 0;
    for (int i = 0; i < (int)st.size(); i++) {
        if (st[i] < en[j]) rooms++;         // no room is free
        else j++;                           // one meeting ended
    }
    return rooms;
}

int main() {

    cout << minRooms({{0, 30}, {5, 10}, {15, 20}}) << endl;   // 2
    cout << minRooms({{1, 5}, {2, 6}, {3, 7}, {6, 8}}) << endl;   // 3

    return 0;
}
