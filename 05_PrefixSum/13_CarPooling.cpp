/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                             13.  CAR POOLING                              ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : difference array (+p at pickup, -p at drop)  Source : LC 1094
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ A car with `capacity` seats drives east only. trips[i] =
 *    [passengers, from, to] (drop off AT `to`). Can it do all trips?
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        trips = [[2,1,5],[3,3,7]],  capacity 4   → false
 *        trips = [[2,1,5],[3,3,7]],  capacity 5   → true
 *
 *  How to identify  (WHY DIFFERENCE ARRAY?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : many "add p over a range", then check every point
 *  ✔ Reason  : passengers in the car at km x = running sum of
 *    changes. +p at `from`, -p at `to` (they leave at `to`).
 *    Then walk the km line and keep a running load.
 *
 *        km      0   1   2   3   4   5   6   7
 *        change      +2      +3      -2      -3
 *        load    0   2   2   5   5   3   3   0
 *                            ↑ 5 people at km 3..4
 *
 *        capacity 4 → overflow → false;  capacity 5 → fine → true
 *
 *        car load
 *          5 │         ████████
 *          4 │                            capacity 4 line
 *          3 │         ████████████████
 *          2 │   ██████████████████
 *            └───────────────────────────
 *             0   1   2   3   4   5   6   7
 *
 *  Approaches  (L = max location = 1000)
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME            SPACE
 *   ───────────────────────────────  ──────────────  ──────
 *   1. add to every km of each trip  O(n × L)        O(L)
 *   2. difference array  (best)      O(n + L)        O(L)
 *   3. sort events (sweep line)      O(n log n)      O(n)
 */


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Difference array (BEST) ->  +p / -p, then running sum
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

bool carPooling(const vector<vector<int>>& trips, int capacity) {
    vector<int> diff(1001, 0);
    for (auto& t : trips) {
        diff[t[1]] += t[0];                 // pick up
        diff[t[2]] -= t[0];                 // drop off at `to`
    }
    int load = 0;
    for (int km = 0; km <= 1000; km++) {
        load += diff[km];
        if (load > capacity) return false;
    }
    return true;
}

int main() {

    cout << carPooling({{2, 1, 5}, {3, 3, 7}}, 4)
         << carPooling({{2, 1, 5}, {3, 3, 7}}, 5)
         << carPooling({{2, 1, 5}, {3, 5, 7}}, 3) << endl;     // 011

    return 0;
}


/*
┌── Approach 3 ─────────────────────────────────────────────────────────────┐
│  Sweep line ->  sort (location, change) events
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

bool carPooling(const vector<vector<int>>& trips, int capacity) {
    vector<pair<int, int>> ev;
    for (auto& t : trips) {
        ev.push_back({t[1], t[0]});
        ev.push_back({t[2], -t[0]});
    }
    sort(ev.begin(), ev.end());             // drop-offs (-) first at a tie
    int load = 0;
    for (auto& [loc, d] : ev) {
        load += d;
        if (load > capacity) return false;
    }
    return true;
}

int main() {

    cout << carPooling({{2, 1, 5}, {3, 3, 7}}, 4)
         << carPooling({{2, 1, 5}, {3, 3, 7}}, 5)
         << carPooling({{2, 1, 5}, {3, 5, 7}}, 3) << endl;     // 011

    return 0;
}
