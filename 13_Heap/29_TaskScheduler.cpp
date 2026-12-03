/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                            29.  TASK SCHEDULER                            ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Greedy + max-heap + queue   Source : LeetCode 621
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Tasks are letters. Each task takes 1 unit of time. The SAME task
 *    must wait n units before it runs again (CPU can stay idle).
 *    Return the minimum total time to finish all tasks.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        Input  : tasks = [A, A, A, B, B, B],  n = 2
 *        Output : 8
 *        A B idle A B idle A B
 *
 *  How to identify  (WHY HEAP?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal : "schedule", "cooldown", "most frequent first"
 *  ✔ Reason : greedy idea → at every moment run the task with the
 *    MOST copies left (it is the hardest to fit, so start it early).
 *    Counts change after every run → we need the max AGAIN → MAX-heap
 *    of counts. Tasks in cooldown wait in a normal QUEUE with the time
 *    they become free, then go back into the heap.
 *  ✔ Which heap? run the most frequent next → MAX-heap of counts
 *  ✔ Real-world: CPU scheduling, rate-limited API calls
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME              SPACE
 *   ───────────────────────────────  ────────────────  ──────
 *   1. max-heap + cooldown queue     O(T log 26)       O(26)
 *   2. math formula  (no heap)       O(T)              O(26)
 *        T = number of tasks
 *
 *  Dry run of approach 1   (A:3, B:3, n = 2)
 *  ────────────────────────────────────────────────────────────────────────────
 *   time  heap (counts)  run   cooldown queue {count, freeAt}
 *   ────  ─────────────  ────  ──────────────────────────────
 *    1    [3, 3]         A     {2, 4}
 *    2    [3]            B     {2, 4} {2, 5}
 *    3    []             idle  {2, 4} {2, 5}
 *    4    [2]  ◄ A back  A     {2, 5} {1, 7}
 *    5    [2]  ◄ B back  B     {1, 7} {1, 8}
 *    6    []             idle
 *    7    [1]            A
 *    8    [1]            B     done → 8  ✔
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Max-heap + cooldown queue (heap answer) ->
│        pop max, run it, put (count-1, time+n+1) in the queue
│  ✔ Each unit of time: release ready tasks from queue to heap
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <queue>
using namespace std;

int leastInterval(const vector<char>& tasks, int n) {
    vector<int> cnt(26, 0);
    for (char c : tasks) cnt[c - 'A']++;

    priority_queue<int> pq;
    for (int c : cnt) if (c > 0) pq.push(c);

    queue<pair<int, int>> cool;             // {count left, free at}
    int time = 0;
    while (!pq.empty() || !cool.empty()) {
        time++;
        if (!cool.empty() && cool.front().second == time) {
            pq.push(cool.front().first);    // cooldown over
            cool.pop();
        }
        if (!pq.empty()) {
            int c = pq.top() - 1;           // run one copy
            pq.pop();
            if (c > 0) cool.push({c, time + n + 1});
        }                                   // else: CPU idle
    }
    return time;
}

int main() {

    cout << leastInterval({'A', 'A', 'A', 'B', 'B', 'B'}, 2) << endl;  // 8
    cout << leastInterval({'A', 'A', 'A', 'B', 'B', 'B'}, 0) << endl;  // 6
    cout << leastInterval({'A', 'A', 'A', 'A', 'B', 'C', 'D'}, 2)
         << endl;                                                     // 10

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Math formula (when NOT heap) ->  (maxCount-1) * (n+1) + numMax
│  ✔ Frame = rows of size n+1 built around the most frequent task
│  ✔ Answer = max(that, total tasks). Time O(T).
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int leastInterval(const vector<char>& tasks, int n) {
    vector<int> cnt(26, 0);
    for (char c : tasks) cnt[c - 'A']++;
    int mx = *max_element(cnt.begin(), cnt.end());
    int numMax = count(cnt.begin(), cnt.end(), mx);
    int frame = (mx - 1) * (n + 1) + numMax;
    return max(frame, (int)tasks.size());
}

int main() {

    cout << leastInterval({'A', 'A', 'A', 'B', 'B', 'B'}, 2) << endl;  // 8
    cout << leastInterval({'A', 'A', 'A', 'B', 'B', 'B'}, 0) << endl;  // 6
    cout << leastInterval({'A', 'A', 'A', 'A', 'B', 'C', 'D'}, 2)
         << endl;                                                     // 10

    return 0;
}
