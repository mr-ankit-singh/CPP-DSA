/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║               25.  ★ SHORTEST SUBARRAY WITH SUM AT LEAST K                ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Prefix sum + monotonic INCREASING deque  Source : LC 862
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Shortest non-empty subarray with sum >= k. Array can have
 *    NEGATIVE numbers. Return -1 if none.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        nums = [2, -1, 2],  k = 3     → 3   (whole array)
 *        nums = [1, 2],      k = 4     → -1
 *        nums = [84, -37, 32, 40, 95], k = 167 → 3  (32+40+95)
 *
 *  How to identify  (WHY MONOTONIC DEQUE?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "shortest subarray with sum >= k" + NEGATIVES allowed
 *    → sliding window FAILS (adding an element can make sum smaller)
 *  ✔ Use prefix sums P:  sum(i..j-1) = P[j] - P[i]
 *    We want, for each j, the LARGEST i with P[i] <= P[j] - k
 *  ✔ Two rules on a deque of indexes (P increasing):
 *        FRONT: while P[j] - P[front] >= k → answer j - front, pop it
 *               (any later j gives a LONGER length for this front)
 *        BACK : while P[back] >= P[j] → pop it
 *               (j is later AND smaller → always a better start)
 *
 *  Deque state  (nums = [2, -1, 2], k = 3)
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        P = [0, 2, 1, 3]      (P[0] = 0)
 *
 *        j  P[j]  front check (P[j]-P[f] >= 3)  back pop     deque
 *        ─  ────  ─────────────────────────────  ──────────   ─────────
 *        0   0    -                              -            [0]
 *        1   2    2-0 = 2 no                     -            [0, 1]
 *        2   1    1-0 = 1 no                     P[1]=2 >= 1  [0, 2]
 *        3   3    3-0 = 3 YES → len 3, pop 0     -
 *                 3-1 = 2 no                                  [2, 3]
 *
 *        best = 3 ✔
 *
 *        P values in the deque:  0 → 1 → 3   (always increasing)
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME         SPACE
 *   ───────────────────────────────  ───────────  ──────
 *   1. every pair with prefix sums   O(n²)        O(n)
 *   2. prefix + monotonic deque      O(n)         O(n)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Brute force ->  every start, extend until sum >= k
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <climits>
using namespace std;

int shortest(const vector<int>& a, int k) {
    int best = INT_MAX;
    for (int i = 0; i < (int)a.size(); i++) {
        long long sum = 0;
        for (int j = i; j < (int)a.size(); j++) {
            sum += a[j];
            if (sum >= k) {
                best = min(best, j - i + 1);
                break;
            }
        }
    }
    return best == INT_MAX ? -1 : best;
}

int main() {

    cout << shortest({2, -1, 2}, 3) << " " << shortest({1, 2}, 4) << " "
         << shortest({84, -37, 32, 40, 95}, 167) << endl;   // 3 -1 3

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Prefix sums + increasing deque (BEST)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <deque>
#include <climits>
using namespace std;

int shortestSubarray(const vector<int>& a, int k) {
    int n = a.size(), best = INT_MAX;
    vector<long long> P(n + 1, 0);
    for (int i = 0; i < n; i++) P[i + 1] = P[i] + a[i];
    deque<int> dq;
    for (int j = 0; j <= n; j++) {
        while (!dq.empty() && P[j] - P[dq.front()] >= k) {
            best = min(best, j - dq.front());
            dq.pop_front();                 // never better later
        }
        while (!dq.empty() && P[dq.back()] >= P[j]) dq.pop_back();
        dq.push_back(j);
    }
    return best == INT_MAX ? -1 : best;
}

int main() {

    cout << shortestSubarray({2, -1, 2}, 3) << endl;                // 3
    cout << shortestSubarray({1, 2}, 4) << endl;                    // -1
    cout << shortestSubarray({84, -37, 32, 40, 95}, 167) << endl;   // 3
    cout << shortestSubarray({1}, 1) << endl;                       // 1

    return 0;
}
