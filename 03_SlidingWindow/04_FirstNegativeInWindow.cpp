/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║           04.  FIRST NEGATIVE NUMBER IN EVERY WINDOW OF SIZE K            ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Fixed window + queue        Source : GFG
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ For every window of size k, print the FIRST negative number in
 *    it (0 if the window has none)
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        a = [12, -1, -7, 8, -15, 30, 16, 28],  k = 3
 *
 *        [12  -1  -7]                       → -1
 *            [-1  -7   8]                   → -1
 *                [-7   8  -15]              → -7
 *                    [ 8  -15  30]          → -15
 *                        [-15  30  16]      → -15
 *                             [30  16  28]  → 0
 *
 *  How to identify  (WHY SLIDING WINDOW?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "every window of size k", fixed size
 *  ✔ Reason  : we must not rescan k elements per window. Keep a QUEUE
 *    of the INDEXES of negatives inside the window (in order). The
 *    front is the first negative. When the front falls out of the
 *    window (index <= r - k), pop it.
 *
 *        r   a[r]   queue (indexes)   window full?   answer
 *        ─   ────   ───────────────   ────────────   ──────
 *        0    12    []                no
 *        1    -1    [1]               no
 *        2    -7    [1, 2]            yes            -1
 *        3     8    [1, 2]            yes            -1
 *        4   -15    [2, 4] (1 left)   yes            -7
 *        5    30    [4]   (2 left)    yes            -15
 *        6    16    [4]               yes            -15
 *        7    28    []    (4 left)    yes            0
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME        SPACE
 *   ───────────────────────────────  ──────────  ──────
 *   1. scan each window              O(n × k)    O(1)
 *   2. window + queue of negatives   O(n)        O(k)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Brute force ->  for every window, scan until a negative is found
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {

    vector<int> a = {12, -1, -7, 8, -15, 30, 16, 28};
    int k = 3;
    for (int i = 0; i + k <= (int)a.size(); i++) {
        int ans = 0;
        for (int j = i; j < i + k; j++)
            if (a[j] < 0) { ans = a[j]; break; }
        cout << ans << " ";                 // -1 -1 -7 -15 -15 0
    }
    cout << endl;

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Window + queue (BEST) ->  queue holds indexes of negatives
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <deque>
using namespace std;

int main() {

    vector<int> a = {12, -1, -7, 8, -15, 30, 16, 28};
    int k = 3;
    deque<int> q;
    for (int r = 0; r < (int)a.size(); r++) {
        if (a[r] < 0) q.push_back(r);
        if (!q.empty() && q.front() <= r - k) q.pop_front();   // left out
        if (r >= k - 1) cout << (q.empty() ? 0 : a[q.front()]) << " ";
    }
    cout << endl;                           // -1 -1 -7 -15 -15 0

    return 0;
}
