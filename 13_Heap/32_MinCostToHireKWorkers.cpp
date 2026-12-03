/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                    32.  MINIMUM COST TO HIRE K WORKERS                    ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Sort + max-heap of size k   Source : LeetCode 857
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Worker i has quality[i] and minimum wage[i]. Hire EXACTLY k
 *    workers so that:
 *        1) pay is proportional to quality (same rate for all)
 *        2) every worker gets at least their minimum wage
 *    Return the minimum total pay.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        Input  : quality = [10, 20, 5],  wage = [70, 50, 30],  k = 2
 *        Output : 105.0
 *        hire worker 0 and 2 at rate 7 per quality → 70 + 35 = 105
 *
 *  How to identify  (WHY HEAP?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal : "choose exactly k" + "minimum total"
 *  ✔ Key math: if the group's rate is R (= max of wage/quality in the
 *    group), total pay = R * (sum of qualities).
 *  ✔ Reason : sort workers by ratio wage/quality. When worker i is the
 *    one with the BIGGEST ratio, the rate is fixed = ratio[i]. Now we
 *    want the k qualities with the SMALLEST sum among workers 0..i.
 *    That is "k smallest" → MAX-heap of size k (kick out the biggest
 *    quality). Keep a running sum.
 *  ✔ Which heap? k SMALLEST qualities → MAX-heap of size k
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME              SPACE
 *   ───────────────────────────────  ────────────────  ──────
 *   1. each worker as captain,       O(N^2 log N)      O(N)
 *      sort the others
 *   2. sort by ratio + max-heap      O(N log N)        O(N)
 *
 *  Dry run of approach 2
 *  ────────────────────────────────────────────────────────────────────────────
 *   ratio = wage / quality:  w0 = 70/10 = 7.0,  w1 = 50/20 = 2.5,
 *                            w2 = 30/5  = 6.0
 *   sorted by ratio:         w1 (2.5, q=20)  w2 (6.0, q=5)  w0 (7.0, q=10)
 *
 *   worker  ratio  heap (max first)  sum   size==k?  cost = ratio*sum
 *   ──────  ─────  ────────────────  ────  ────────  ────────────────
 *    w1     2.5    [20]              20    no
 *    w2     6.0    [20, 5]           25    yes       150.0
 *    w0     7.0    [20,10,5]→pop 20  15    yes       105.0  ◄ best
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Brute force ->  every worker as the "captain" (sets the rate)
│  ✔ Others with ratio <= captain's can join; pick k-1 smallest
│    qualities by sorting. Time O(N^2 log N).
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
#include <cfloat>
using namespace std;

double minCost(const vector<int>& q, const vector<int>& w, int k) {
    int n = q.size();
    double best = DBL_MAX;
    for (int c = 0; c < n; c++) {
        double rate = (double)w[c] / q[c];
        vector<int> others;
        for (int i = 0; i < n; i++)
            if (i != c && (double)w[i] / q[i] <= rate) others.push_back(q[i]);
        if ((int)others.size() < k - 1) continue;
        sort(others.begin(), others.end());
        double sum = q[c];
        for (int i = 0; i < k - 1; i++) sum += others[i];
        best = min(best, rate * sum);
    }
    return best;
}

int main() {

    cout << minCost({10, 20, 5}, {70, 50, 30}, 2) << endl;            // 105
    cout << minCost({3, 1, 10, 10, 1}, {4, 8, 2, 2, 7}, 3) << endl;
    // 30.6667

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Sort by ratio + max-heap of qualities (BEST) ->
│        add quality, pop the biggest if size > k, cost = ratio * sum
│  ✔ Time O(N log N), Space O(N)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <cfloat>
using namespace std;

double minCost(const vector<int>& q, const vector<int>& w, int k) {
    int n = q.size();
    vector<pair<double, int>> workers;      // {ratio, quality}
    for (int i = 0; i < n; i++) workers.push_back({(double)w[i] / q[i], q[i]});
    sort(workers.begin(), workers.end());

    priority_queue<int> pq;                 // max-heap of qualities
    long long sum = 0;
    double best = DBL_MAX;
    for (auto [ratio, qual] : workers) {
        pq.push(qual);
        sum += qual;
        if ((int)pq.size() > k) {           // drop the biggest quality
            sum -= pq.top();
            pq.pop();
        }
        if ((int)pq.size() == k) best = min(best, ratio * sum);
    }
    return best;
}

int main() {

    cout << minCost({10, 20, 5}, {70, 50, 30}, 2) << endl;            // 105
    cout << minCost({3, 1, 10, 10, 1}, {4, 8, 2, 2, 7}, 3) << endl;
    // 30.6667

    return 0;
}
