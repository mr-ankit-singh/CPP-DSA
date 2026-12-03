/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║           31.  FIRST NEGATIVE NUMBER IN EVERY WINDOW OF SIZE K            ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Queue of useful indexes  Source : GFG (classic)
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ For every window of size k, print the FIRST negative number in
 *    it (0 if the window has no negative)
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        a = [12, -1, -7, 8, -15, 30, 16, 28],  k = 3
 *
 *        window               first negative
 *        ───────────────────  ──────────────
 *        [12  -1  -7]               -1
 *        [-1  -7   8]               -1
 *        [-7   8 -15]               -7
 *        [ 8 -15  30]              -15
 *        [-15 30  16]              -15
 *        [30  16  28]                0
 *
 *  How to identify  (WHY QUEUE?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "for every window, the FIRST element with property X"
 *  ✔ Reason  : only negatives matter → keep their INDEXES in a queue,
 *    in arrival order. The front is the oldest negative = the first
 *    one in the window. When it slides out (index <= i - k), pop it.
 *    (Same shape as sliding window maximum, but no back-pops needed:
 *    every negative stays useful until it expires.)
 *
 *  Queue state step by step  (indexes, shown as idx:value)
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        i  val  push?   pop expired (idx <= i-3)  queue           ans
 *        ─  ───  ─────   ────────────────────────  ──────────────  ───
 *        0   12  no      -                         []               -
 *        1   -1  yes     -                         [1:-1]           -
 *        2   -7  yes     -                         [1:-1, 2:-7]     -1
 *        3    8  no      -                         [1:-1, 2:-7]     -1
 *        4  -15  yes     pop 1                     [2:-7, 4:-15]    -7
 *        5   30  no      pop 2                     [4:-15]         -15
 *        6   16  no      -                         [4:-15]         -15
 *        7   28  no      pop 4                     []                0
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME      SPACE
 *   ───────────────────────────────  ────────  ──────
 *   1. scan each window              O(n × k)  O(1)
 *   2. queue of negative indexes     O(n)      O(k)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Brute force ->  for each window scan left to right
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
        cout << ans << " ";
    }
    cout << endl;                           // -1 -1 -7 -15 -15 0

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Queue of negative indexes (BEST) ->  front = first negative
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <queue>
using namespace std;

vector<int> firstNegative(const vector<int>& a, int k) {
    queue<int> q;                           // indexes of negatives
    vector<int> res;
    for (int i = 0; i < (int)a.size(); i++) {
        if (a[i] < 0) q.push(i);
        if (!q.empty() && q.front() <= i - k) q.pop();  // slid out
        if (i >= k - 1) res.push_back(q.empty() ? 0 : a[q.front()]);
    }
    return res;
}

int main() {

    for (int x : firstNegative({12, -1, -7, 8, -15, 30, 16, 28}, 3))
        cout << x << " ";
    cout << endl;                           // -1 -1 -7 -15 -15 0

    for (int x : firstNegative({-8, 2, 3, -6, 10}, 2)) cout << x << " ";
    cout << endl;                           // -8 0 -6 -6

    return 0;
}
