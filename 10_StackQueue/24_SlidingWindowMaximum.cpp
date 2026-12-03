/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                       24.  ★ SLIDING WINDOW MAXIMUM                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Monotonic DECREASING deque  Source : LeetCode 239 (Hard)
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ For every window of size k, return the maximum
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        nums = [1, 3, -1, -3, 5, 3, 6, 7],  k = 3
 *
 *        window              max
 *        ──────────────────  ───
 *        [1  3  -1] -3  5  3  6  7     3
 *         1 [3  -1  -3] 5  3  6  7     3
 *         1  3 [-1  -3  5] 3  6  7     5
 *         1  3  -1 [-3  5  3] 6  7     5
 *         1  3  -1  -3 [5  3  6] 7     6
 *         1  3  -1  -3  5 [3  6  7]    7
 *
 *  How to identify  (WHY MONOTONIC DEQUE?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "max / min of EVERY window of size k"
 *  ✔ Heap gives O(n log k), deque gives O(n)
 *  ✔ Reason  : if a NEW element is bigger than an older one, the old
 *    one can never be the max again (the new one stays longer in the
 *    window AND is bigger) → throw it away from the BACK.
 *    The deque stays DECREASING → the FRONT is always the max.
 *    The front leaves when it falls out of the window (index <= i-k).
 *
 *        back side: remove smaller (useless) values
 *        front side: remove expired index, read the answer
 *
 *          front                       back
 *            ↓                          ↓
 *          ┌────┬────┬────┐
 *          │ 5  │ 3  │ 1  │  ← new 4 pops 1, 3 → [5, 4]
 *          └────┴────┴────┘
 *
 *  Deque state step by step  (store INDEXES, shown as values)
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        i  val  pop back (smaller)  pop front (expired)  deque     max
 *        ─  ───  ──────────────────  ───────────────────  ────────  ───
 *        0   1   -                   -                    [1]        -
 *        1   3   1                   -                    [3]        -
 *        2  -1   -                   -                    [3,-1]     3
 *        3  -3   -                   -                    [3,-1,-3]  3
 *        4   5   -3, -1, 3           -                    [5]        5
 *        5   3   -                   -                    [5,3]      5
 *        6   6   3, 5                -                    [6]        6
 *        7   7   6                   -                    [7]        7
 *
 *        (front expiry example: [9,1,2,3], k=2 → at i=2, index 0
 *         (value 9) leaves from the front)
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME         SPACE
 *   ───────────────────────────────  ───────────  ──────
 *   1. scan each window              O(n × k)     O(1)
 *   2. max-heap {value, index},      O(n log n)   O(n)
 *      lazy delete expired
 *   3. monotonic deque  (best)       O(n)         O(k)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Brute force ->  max of each window directly
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {

    vector<int> a = {1, 3, -1, -3, 5, 3, 6, 7};
    int k = 3;
    for (int i = 0; i + k <= (int)a.size(); i++)
        cout << *max_element(a.begin() + i, a.begin() + i + k) << " ";
    cout << endl;                           // 3 3 5 5 6 7

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Max-heap with lazy delete ->  top too old? pop it
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <queue>
using namespace std;

int main() {

    vector<int> a = {1, 3, -1, -3, 5, 3, 6, 7};
    int k = 3;
    priority_queue<pair<int, int>> pq;      // {value, index}
    for (int i = 0; i < (int)a.size(); i++) {
        pq.push({a[i], i});
        while (pq.top().second <= i - k) pq.pop();      // expired
        if (i >= k - 1) cout << pq.top().first << " ";
    }
    cout << endl;                           // 3 3 5 5 6 7

    return 0;
}


/*
┌── Approach 3 ─────────────────────────────────────────────────────────────┐
│  Monotonic decreasing deque (BEST) ->  front = window max
│  ✔ Each index is pushed once and popped at most once → O(n)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <deque>
using namespace std;

vector<int> maxSlidingWindow(const vector<int>& a, int k) {
    deque<int> dq;                          // indexes, values decreasing
    vector<int> res;
    for (int i = 0; i < (int)a.size(); i++) {
        while (!dq.empty() && a[dq.back()] <= a[i]) dq.pop_back();
        dq.push_back(i);
        if (dq.front() <= i - k) dq.pop_front();        // out of window
        if (i >= k - 1) res.push_back(a[dq.front()]);
    }
    return res;
}

int main() {

    for (int x : maxSlidingWindow({1, 3, -1, -3, 5, 3, 6, 7}, 3))
        cout << x << " ";
    cout << endl;                           // 3 3 5 5 6 7

    for (int x : maxSlidingWindow({9, 1, 2, 3}, 2)) cout << x << " ";
    cout << endl;                           // 9 2 3

    return 0;
}
