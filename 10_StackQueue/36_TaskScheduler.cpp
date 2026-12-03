/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                           36.  ★ TASK SCHEDULER                           ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Max-heap + cooldown QUEUE  /  math  Source : LeetCode 621
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ tasks = letters, each takes 1 unit of time. The SAME task needs
 *    at least n units gap between two runs (CPU can stay idle).
 *    Return the minimum total time to finish all tasks.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        tasks = [A A A B B B],  n = 2    → 8
 *
 *        time:  0   1   2      3   4   5      6   7
 *               A   B   idle   A   B   idle   A   B
 *               └── gap 2 ──┘
 *
 *  How to identify  (WHY HEAP + QUEUE?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "same item needs a COOLDOWN before reuse"
 *  ✔ Greedy  : at every time unit run the task with the MOST copies
 *    left (it is the hardest to fit) → MAX-HEAP of counts
 *  ✔ A task that just ran must WAIT n units → put {count, readyTime}
 *    into a QUEUE. Tasks become ready in the same order they ran →
 *    FIFO → the front is always the next one to come back.
 *
 *        heap (ready now)  ──run──►  queue (cooling down)
 *              ▲                          │
 *              └──── readyTime == t ──────┘
 *
 *  Simulation  (A:3, B:3, n = 2)
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        t  heap before  run    queue after {cnt,ready}   back to heap
 *        ─  ───────────  ─────  ────────────────────────  ────────────
 *        0  [3,3]        A→2    [{2,3}]                   -
 *        1  [3]          B→2    [{2,3}, {2,4}]            -
 *        2  []           idle   [{2,3}, {2,4}]            -
 *        3  []           -      ...                       A(2) ready
 *           [2]          A→1    [{2,4}, {1,6}]
 *        4  [2]  (B back) B→1   [{1,6}, {1,7}]
 *        5  []           idle
 *        6  [1]  (A back) A→0   [{1,7}]
 *        7  [1]  (B back) B→0   []                        done → 8 ✔
 *
 *  Math shortcut  (the most frequent task decides the frame)
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        maxFreq = 3 (A),  countMax = 2 (A and B both have 3)
 *
 *        ┌───┬───┬───┐┌───┬───┬───┐┌───┬───┐
 *        │ A │ B │ _ ││ A │ B │ _ ││ A │ B │
 *        └───┴───┴───┘└───┴───┴───┘└───┴───┘
 *         (maxFreq-1) blocks of size (n+1)   + last row of countMax
 *
 *        time = (3 - 1) × (2 + 1) + 2 = 8
 *        answer = max(time, tasks.size())   ← no idle needed if many
 *                                              different tasks
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME            SPACE
 *   ───────────────────────────────  ──────────────  ──────
 *   1. heap + cooldown queue         O(total time)   O(26)
 *      (simulation)
 *   2. math formula (best)           O(n)            O(26)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Max-heap + cooldown queue ->  simulate time unit by unit
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <queue>
using namespace std;

int leastInterval(const vector<char>& tasks, int n) {
    int cnt[26] = {0};
    for (char c : tasks) cnt[c - 'A']++;
    priority_queue<int> heap;               // counts of READY tasks
    for (int c : cnt) if (c > 0) heap.push(c);
    queue<pair<int, int>> cool;             // {count left, ready time}
    int t = 0;
    while (!heap.empty() || !cool.empty()) {
        if (!cool.empty() && cool.front().second == t) {
            heap.push(cool.front().first);  // cooldown finished
            cool.pop();
        }
        if (!heap.empty()) {
            int c = heap.top() - 1;         // run the most frequent
            heap.pop();
            if (c > 0) cool.push({c, t + n + 1});
        }                                   // else: idle
        t++;
    }
    return t;
}

int main() {

    cout << leastInterval({'A', 'A', 'A', 'B', 'B', 'B'}, 2) << endl;   // 8
    cout << leastInterval({'A', 'A', 'A', 'B', 'B', 'B'}, 0) << endl;   // 6
    cout << leastInterval({'A', 'C', 'A', 'B', 'D', 'B'}, 1) << endl;   // 6

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Math formula (BEST) ->  max((maxFreq-1)×(n+1) + countMax, size)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int leastInterval(const vector<char>& tasks, int n) {
    int cnt[26] = {0}, maxFreq = 0, countMax = 0;
    for (char c : tasks) maxFreq = max(maxFreq, ++cnt[c - 'A']);
    for (int c : cnt) if (c == maxFreq) countMax++;
    int frame = (maxFreq - 1) * (n + 1) + countMax;
    return max(frame, (int)tasks.size());
}

int main() {

    cout << leastInterval({'A', 'A', 'A', 'B', 'B', 'B'}, 2) << endl;   // 8
    cout << leastInterval({'A', 'A', 'A', 'A', 'A', 'A', 'B', 'C', 'D',
                           'E', 'F', 'G'}, 2) << endl;                  // 16
    cout << leastInterval({'A', 'C', 'A', 'B', 'D', 'B'}, 1) << endl;   // 6

    return 0;
}
