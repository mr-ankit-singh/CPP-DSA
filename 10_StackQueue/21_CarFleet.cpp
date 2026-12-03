/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                              21.  CAR FLEET                               ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Sort + monotonic stack of arrival times  Source : LC 853
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ n cars on a one-lane road drive towards target. Car i starts at
 *    position[i] with speed[i]. A car can't pass the car ahead; when
 *    it catches up, they move together as ONE FLEET (at the slower
 *    speed). How many fleets reach the target?
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        target = 12
 *        position = [10, 8, 0, 5, 3]
 *        speed    = [ 2, 4, 1, 1, 3]        → 3 fleets
 *
 *        time to reach target alone = (target - pos) / speed
 *
 *        pos   speed   time
 *        ───   ─────   ────
 *        10      2     1.0
 *         8      4     1.0     catches 10 → same fleet
 *         5      1     7.0
 *         3      3     3.0     catches 5  → same fleet
 *         0      1    12.0
 *
 *  How to identify  (WHY STACK?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "cars / objects that MERGE when they catch up the one
 *    ahead" → process from the FRONT car (closest to target) backwards
 *  ✔ Reason  : a car behind joins the fleet ahead if its time <= the
 *    fleet's time (it would arrive earlier, but it is blocked). If its
 *    time is BIGGER, it can never catch up → it starts a NEW fleet.
 *    Stack keeps the fleet times → they only INCREASE as we walk
 *    back (each new fleet is slower than every fleet ahead of it)
 *
 *  Road picture (sorted by position, target on the right)
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        0 ─────── 3 ── 5 ───── 8 ── 10 ── 12 (target)
 *        t=12      t=3  t=7     t=1  t=1
 *        ════      ═════════    ════════
 *        fleet 3   fleet 2      fleet 1
 *
 *  Stack state (walk from pos 10 down to pos 0)
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        pos  time   compare with top          stack (times)
 *        ───  ────   ────────────────────────  ─────────────
 *        10   1.0    empty → new fleet         [1]
 *         8   1.0    1 <= 1 → joins (skip)     [1]
 *         5   7.0    7 > 1  → new fleet        [1, 7]
 *         3   3.0    3 <= 7 → joins (skip)     [1, 7]
 *         0  12.0    12 > 7 → new fleet        [1, 7, 12]
 *
 *        fleets = stack size = 3 ✔
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME         SPACE
 *   ───────────────────────────────  ───────────  ──────
 *   1. sort + stack of times         O(n log n)   O(n)
 *   2. sort + one variable (slowest  O(n log n)   O(n)
 *      fleet time so far)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Sort by position (desc) + stack of fleet times
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int carFleet(int target, vector<int> pos, vector<int> speed) {
    int n = pos.size();
    vector<pair<int, double>> cars;         // {position, time}
    for (int i = 0; i < n; i++)
        cars.push_back({pos[i], (double)(target - pos[i]) / speed[i]});
    sort(cars.rbegin(), cars.rend());       // closest to target first
    vector<double> st;
    for (auto& [p, t] : cars) {
        if (st.empty() || t > st.back()) st.push_back(t);   // new fleet
        // else: catches the fleet ahead → merges, nothing pushed
    }
    return st.size();
}

int main() {

    cout << carFleet(12, {10, 8, 0, 5, 3}, {2, 4, 1, 1, 3}) << endl;  // 3
    cout << carFleet(10, {3}, {3}) << endl;                           // 1
    cout << carFleet(100, {0, 2, 4}, {4, 2, 1}) << endl;              // 1

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Only the top matters ->  keep the slowest time so far, count fleets
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int carFleet(int target, vector<int> pos, vector<int> speed) {
    vector<int> idx(pos.size());
    for (int i = 0; i < (int)idx.size(); i++) idx[i] = i;
    sort(idx.begin(), idx.end(), [&](int a, int b) { return pos[a] > pos[b]; });
    int fleets = 0;
    double slowest = 0;
    for (int i : idx) {
        double t = (double)(target - pos[i]) / speed[i];
        if (t > slowest) {
            fleets++;
            slowest = t;
        }
    }
    return fleets;
}

int main() {

    cout << carFleet(12, {10, 8, 0, 5, 3}, {2, 4, 1, 1, 3}) << endl;  // 3
    cout << carFleet(100, {0, 2, 4}, {4, 2, 1}) << endl;              // 1

    return 0;
}
