/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                        34.  SLIDING WINDOW MAXIMUM                        ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Heap with lazy removal      Source : LeetCode 239
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ For every window of size k (moving 1 step), return its maximum
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        Input  : nums = [1, 3, -1, -3, 5, 3, 6, 7],  k = 3
 *        Output : [3, 3, 5, 5, 6, 7]
 *
 *        [1  3  -1] -3  5  3  6  7     max 3
 *         1 [3  -1  -3] 5  3  6  7     max 3
 *         1  3 [-1  -3  5] 3  6  7     max 5
 *         1  3  -1 [-3  5  3] 6  7     max 5
 *         1  3  -1  -3 [5  3  6] 7     max 6
 *         1  3  -1  -3  5 [3  6  7]    max 7
 *
 *  How to identify  (WHY HEAP?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal : "maximum" + window keeps moving (add one, remove one)
 *  ✔ Reason : max of a changing group → MAX-heap. Store {value, index}.
 *    When the top's index is OUTSIDE the window, it is old → pop it
 *    (lazy removal). We don't need to remove other old items until
 *    they reach the top.
 *  ✔ Which heap? MAX-heap of {value, index}
 *  ⚠ The monotonic DEQUE is better here: O(N). This is a classic
 *    "heap works, but there is a better tool" question.
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME              SPACE
 *   ───────────────────────────────  ────────────────  ──────
 *   1. scan every window             O(N * k)          O(1)
 *   2. max-heap {value, index}       O(N log N)        O(N)
 *   3. monotonic deque  (best)       O(N)              O(k)
 *
 *  Dry run of approach 2  (k = 3)
 *  ────────────────────────────────────────────────────────────────────────────
 *   i  push      top (val,idx)   top outside window?   answer
 *   ─  ────────  ─────────────   ───────────────────   ──────
 *   2  (-1,2)    (3,1)           no                    3
 *   3  (-3,3)    (3,1)           no (window 1..3)      3
 *   4  (5,4)     (5,4)           no                    5
 *   5  (3,5)     (5,4)           no                    5
 *   6  (6,6)     (6,6)           no                    6
 *   7  (7,7)     (7,7)           no                    7
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Brute force ->  for each window, scan k elements
│  ✔ Time O(N * k)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

vector<int> maxWindow(const vector<int>& a, int k) {
    vector<int> res;
    for (int i = 0; i + k <= (int)a.size(); i++)
        res.push_back(*max_element(a.begin() + i, a.begin() + i + k));
    return res;
}

int main() {

    for (int x : maxWindow({1, 3, -1, -3, 5, 3, 6, 7}, 3)) cout << x << " ";
    cout << endl;                           // 3 3 5 5 6 7

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Max-heap with lazy removal (heap answer) ->
│        push {a[i], i}; pop while top index <= i - k
│  ✔ Time O(N log N)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <queue>
using namespace std;

vector<int> maxWindow(const vector<int>& a, int k) {
    priority_queue<pair<int, int>> pq;      // {value, index}
    vector<int> res;
    for (int i = 0; i < (int)a.size(); i++) {
        pq.push({a[i], i});
        while (pq.top().second <= i - k) pq.pop();  // old max
        if (i >= k - 1) res.push_back(pq.top().first);
    }
    return res;
}

int main() {

    for (int x : maxWindow({1, 3, -1, -3, 5, 3, 6, 7}, 3)) cout << x << " ";
    cout << endl;                           // 3 3 5 5 6 7

    for (int x : maxWindow({9, 8, 7, 6, 5}, 2)) cout << x << " ";
    cout << endl;                           // 9 8 7 6

    return 0;
}


/*
┌── Approach 3 ─────────────────────────────────────────────────────────────┐
│  Monotonic deque (BEST, not a heap) ->  keep indexes, values decreasing
│  ✔ Front = max of window. Each index enters and leaves once → O(N)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <deque>
using namespace std;

vector<int> maxWindow(const vector<int>& a, int k) {
    deque<int> dq;                          // indexes
    vector<int> res;
    for (int i = 0; i < (int)a.size(); i++) {
        if (!dq.empty() && dq.front() <= i - k) dq.pop_front();
        while (!dq.empty() && a[dq.back()] <= a[i]) dq.pop_back();
        dq.push_back(i);
        if (i >= k - 1) res.push_back(a[dq.front()]);
    }
    return res;
}

int main() {

    for (int x : maxWindow({1, 3, -1, -3, 5, 3, 6, 7}, 3)) cout << x << " ";
    cout << endl;                           // 3 3 5 5 6 7

    return 0;
}
