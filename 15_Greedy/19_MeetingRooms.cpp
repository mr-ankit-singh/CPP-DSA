/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║             19.  MEETING ROOMS  (can one person attend all?)              ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : sort by start, compare neighbours  Source : LeetCode 252
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Given meeting times [start, end), can one person attend ALL of
 *    them? (a meeting may start exactly when another ends)
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        [[0,30],[5,10],[15,20]]   → false
 *        [[7,10],[2,4]]            → true
 *
 *  How to identify  (WHY SORT BY START?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "any two overlap?"
 *  ✔ Reason  : after sorting by start, if ANY two meetings overlap,
 *    then two NEIGHBOURS overlap (a later meeting starts even later).
 *    So only check  v[i].start < v[i-1].end.
 *
 *        time  0    5    10   15   20        30
 *              [=============================)   [0,30)
 *                   [====)                       [5,10)  5 < 30 ✘
 *                             [====)             [15,20)
 *        → false
 *
 *  ✔ Follow-up "how many rooms?" → 13_Heap/31 (min-heap of end times)
 *    or the sweep line from file 03 / file 20
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME         SPACE
 *   ───────────────────────────────  ───────────  ──────
 *   1. check every pair              O(n²)        O(1)
 *   2. sort by start, neighbours     O(n log n)   O(1)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Every pair ->  overlap test from file 03
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

bool canAttendMeetings(const vector<vector<int>>& v) {
    for (int i = 0; i < (int)v.size(); i++)
        for (int j = i + 1; j < (int)v.size(); j++)
            if (v[i][0] < v[j][1] && v[j][0] < v[i][1]) return false;
    return true;
}

int main() {

    cout << canAttendMeetings({{0, 30}, {5, 10}, {15, 20}})
         << canAttendMeetings({{7, 10}, {2, 4}}) << endl;   // 01

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Sort by start (BEST) ->  only neighbours can clash first
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

bool canAttendMeetings(vector<vector<int>> v) {
    sort(v.begin(), v.end());
    for (int i = 1; i < (int)v.size(); i++)
        if (v[i][0] < v[i - 1][1]) return false;
    return true;
}

int main() {

    cout << canAttendMeetings({{0, 30}, {5, 10}, {15, 20}})
         << canAttendMeetings({{7, 10}, {2, 4}})
         << canAttendMeetings({{1, 5}, {5, 8}}) << endl;    // 011

    return 0;
}
