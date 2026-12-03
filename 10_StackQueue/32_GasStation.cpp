/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║             32.  ★ GAS STATION  (circular tour / petrol pump)             ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Circular queue window → greedy  Source : LC 134 / GFG
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ n stations in a CIRCLE. At station i you get gas[i] fuel, and
 *    going to station i+1 costs cost[i]. Tank starts empty. Return the
 *    start index from which you can complete the full circle (unique
 *    if it exists), else -1.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        gas  = [1, 2, 3, 4, 5]
 *        cost = [3, 4, 5, 1, 2]       → 3
 *        gain = gas - cost = [-2, -2, -2, 3, 3]
 *
 *                   ┌── 3 (+3) ──► 4 (+3) ──┐
 *                   │                       ▼
 *                 2 (-2)                  0 (-2)
 *                   ▲                       │
 *                   └────── 1 (-2) ◄────────┘
 *
 *        start 3: tank 3 → 6 → 4 → 2 → 0  never negative ✔
 *
 *  How to identify  (WHY QUEUE → GREEDY?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "circular route, can we complete it, from where?"
 *  ✔ Queue view: put stations in a queue while the tank stays >= 0
 *    (push at the back). If the tank goes NEGATIVE, pop stations from
 *    the FRONT (move the start forward) until it is fine again.
 *  ✔ Greedy shortcut: if starting at s you get stuck at i, then NO
 *    station between s and i can be the start either (you reached
 *    each of them with tank >= 0, starting there gives LESS fuel).
 *    → empty the whole queue: start = i + 1, tank = 0.
 *  ✔ Total gain < 0 → impossible, answer -1.
 *
 *  Greedy trace  (gain = [-2, -2, -2, 3, 3])
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        i  gain  tank (from start)  tank < 0 ?          start   total
 *        ─  ────  ─────────────────  ──────────────────  ─────   ─────
 *        0   -2   -2                 yes → start = 1      1       -2
 *        1   -2   -2                 yes → start = 2      2       -4
 *        2   -2   -2                 yes → start = 3      3       -6
 *        3    3    3                 no                   3       -3
 *        4    3    6                 no                   3        0
 *
 *        total = 0 >= 0 → answer start = 3 ✔
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME      SPACE
 *   ───────────────────────────────  ────────  ──────
 *   1. try every start, simulate     O(n²)     O(1)
 *   2. one pass greedy (best)        O(n)      O(1)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Brute force ->  try every start, drive n steps around the circle
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int canComplete(const vector<int>& gas, const vector<int>& cost) {
    int n = gas.size();
    for (int s = 0; s < n; s++) {
        int tank = 0, steps = 0;
        while (steps < n) {
            int i = (s + steps) % n;        // circular index
            tank += gas[i] - cost[i];
            if (tank < 0) break;
            steps++;
        }
        if (steps == n) return s;
    }
    return -1;
}

int main() {

    cout << canComplete({1, 2, 3, 4, 5}, {3, 4, 5, 1, 2}) << endl;  // 3
    cout << canComplete({2, 3, 4}, {3, 4, 3}) << endl;              // -1

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  One pass greedy (BEST) ->  stuck at i? start again from i + 1
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int canCompleteCircuit(const vector<int>& gas, const vector<int>& cost) {
    int total = 0, tank = 0, start = 0;
    for (int i = 0; i < (int)gas.size(); i++) {
        int gain = gas[i] - cost[i];
        total += gain;
        tank += gain;
        if (tank < 0) {                     // can't pass i from start
            start = i + 1;
            tank = 0;
        }
    }
    return total < 0 ? -1 : start;
}

int main() {

    cout << canCompleteCircuit({1, 2, 3, 4, 5}, {3, 4, 5, 1, 2}) << endl; // 3
    cout << canCompleteCircuit({2, 3, 4}, {3, 4, 3}) << endl;             // -1
    cout << canCompleteCircuit({4, 6, 7, 4}, {6, 5, 3, 5}) << endl;       // 1

    return 0;
}
