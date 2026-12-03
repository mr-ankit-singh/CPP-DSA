/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                        30.  NUMBER OF RECENT CALLS                        ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Queue as a time window  Source : LeetCode 933
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ ping(t) is called with STRICTLY increasing t (milliseconds).
 *    Return how many pings happened in the range [t - 3000, t].
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        ping(1)    → 1      window [-2999, 1]    : 1
 *        ping(100)  → 2      window [-2900, 100]  : 1 100
 *        ping(3001) → 3      window [1, 3001]     : 1 100 3001
 *        ping(3002) → 3      window [2, 3002]     : 100 3001 3002
 *
 *  How to identify  (WHY QUEUE?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "how many events in the LAST X seconds" + times come in
 *    increasing order (rate limiter, hit counter, logs)
 *  ✔ Reason  : old events expire in the SAME order they arrived →
 *    oldest at the front = FIFO. New ping → push back; then pop from
 *    the front while it is older than t - 3000. Size = answer.
 *
 *  Timeline for ping(3002)
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        time:  1      100            3001  3002
 *               │       │               │     │
 *        ───────●───────●───────────────●─────●──────►
 *                 ├──────── window [2, 3002] ────┤
 *               ✘ expired (1 < 2)
 *
 *        queue before: [1, 100, 3001, 3002]
 *        pop 1         [100, 3001, 3002]     → size 3 ✔
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME per ping    SPACE
 *   ───────────────────────────────  ───────────────  ──────────
 *   1. store all, count each time    O(n)             O(n)
 *   2. queue, pop expired (best)     O(1) amortized   O(window)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Brute force ->  keep every ping, count the ones in the window
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

class RecentCounter {
    vector<int> all;
public:
    int ping(int t) {
        all.push_back(t);
        int c = 0;
        for (int x : all) if (x >= t - 3000) c++;
        return c;
    }
};

int main() {

    RecentCounter rc;
    for (int t : {1, 100, 3001, 3002}) cout << rc.ping(t) << " ";
    cout << endl;                           // 1 2 3 3

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Queue (BEST) ->  push t, pop the front while it is too old
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <queue>
using namespace std;

class RecentCounter {
    queue<int> q;
public:
    int ping(int t) {
        q.push(t);
        while (q.front() < t - 3000) q.pop();           // expired
        return q.size();
    }
};

int main() {

    RecentCounter rc;
    for (int t : {1, 100, 3001, 3002, 7000}) cout << rc.ping(t) << " ";
    cout << endl;                           // 1 2 3 3 1

    return 0;
}
