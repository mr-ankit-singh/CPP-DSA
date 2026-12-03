/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║              ★ MONOTONIC DEQUE  —  MAX / MIN OF EVERY WINDOW              ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  What is it?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ A deque of INDEXES whose values stay sorted (decreasing for max,
 *    increasing for min). It is a monotonic stack that can ALSO drop
 *    old elements from the FRONT when they leave the window.
 *
 *        BACK (like a monotonic stack): pop smaller values before push
 *        FRONT: pop indexes that fell out of the window
 *        FRONT element = max of the current window
 *
 *        front                          back
 *          ▼                              ▼
 *        [ biggest  ...  ...   smallest ]
 *          ▲ answer                       ▲ new elements enter here
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  SLIDING WINDOW MAXIMUM  —  full trace  (k = 3)                      ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        a     = [1, 3, -1, -3, 5, 3, 6, 7]
 *        index =  0  1   2   3  4  5  6  7
 *
 *   i  a[i]  pop front (old)  pop back (smaller)  deque (values)  max
 *   ─  ────  ───────────────  ──────────────────  ──────────────  ───
 *   0    1                                         [1]
 *   1    3                     1                   [3]
 *   2   -1                                         [3, -1]          3
 *   3   -3                                         [3, -1, -3]      3
 *   4    5   3 (index 1 left)  -3, -1              [5]              5
 *   5    3                                         [5, 3]           5
 *   6    6                     3, 5                [6]              6
 *   7    7                     6                   [7]              7
 *
 *        answer: [3, 3, 5, 5, 6, 7]  ✔
 *
 *  ✔ Why pop smaller values from the back? A smaller value that came
 *    EARLIER can never be the max again: the new bigger value is in
 *    every future window that the old one is in, and leaves LATER.
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  COMPLEXITY                                                          ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   APPROACH                         TIME          SPACE
 *   ───────────────────────────────  ────────────  ──────
 *   scan every window                O(n × k)      O(1)
 *   max-heap with lazy removal       O(n log n)    O(n)   (13_Heap/34)
 *   multiset of the window           O(n log k)    O(k)
 *   monotonic deque                  O(n)          O(k)
 *
 *  ✔ Each index enters and leaves the deque at most once → O(n)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  OTHER USES                                                          ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ window MIN → increasing deque
 *  ✔ shortest subarray with sum >= k (with negatives) → deque of
 *    prefix sums (file 25)
 *  ✔ DP speed-up: dp[i] = max(dp[j]) + x for j in a sliding range
 *    ("jump game VI", "constrained subsequence sum")
 */


/*
┌── Template ───────────────────────────────────────────────────────────────┐
│  Window MAX ->  decreasing deque of indexes, print each step
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <deque>
using namespace std;

int main() {

    vector<int> a = {1, 3, -1, -3, 5, 3, 6, 7};
    int k = 3;
    deque<int> dq;
    for (int i = 0; i < (int)a.size(); i++) {
        if (!dq.empty() && dq.front() <= i - k) dq.pop_front();   // old
        while (!dq.empty() && a[dq.back()] <= a[i]) dq.pop_back(); // smaller
        dq.push_back(i);
        if (i >= k - 1) cout << a[dq.front()] << " ";
    }
    cout << endl;                           // 3 3 5 5 6 7

    return 0;
}


/*
┌── Template ───────────────────────────────────────────────────────────────┐
│  Window MIN ->  increasing deque
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <deque>
using namespace std;

int main() {

    vector<int> a = {1, 3, -1, -3, 5, 3, 6, 7};
    int k = 3;
    deque<int> dq;
    for (int i = 0; i < (int)a.size(); i++) {
        if (!dq.empty() && dq.front() <= i - k) dq.pop_front();
        while (!dq.empty() && a[dq.back()] >= a[i]) dq.pop_back();
        dq.push_back(i);
        if (i >= k - 1) cout << a[dq.front()] << " ";
    }
    cout << endl;                           // -1 -3 -3 -3 3 3

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Deque used for DP ->  jump game VI: dp[i] = a[i] + max(dp[i-k..i-1])
│  ✔ The deque gives the max of the last k dp values in O(1)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <deque>
using namespace std;

int main() {

    vector<int> a = {1, -1, -2, 4, -7, 3};
    int k = 2, n = a.size();
    vector<int> dp(n);
    deque<int> dq;                          // indexes, dp decreasing
    dp[0] = a[0];
    dq.push_back(0);
    for (int i = 1; i < n; i++) {
        if (dq.front() < i - k) dq.pop_front();
        dp[i] = a[i] + dp[dq.front()];
        while (!dq.empty() && dp[dq.back()] <= dp[i]) dq.pop_back();
        dq.push_back(i);
    }
    cout << dp[n - 1] << endl;              // 7  (1 → -1 → 4 → 3)

    return 0;
}
