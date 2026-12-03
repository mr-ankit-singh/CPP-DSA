/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                  13.  CONNECT N ROPES WITH MINIMUM COST                   ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Greedy combine              Source : GFG "Minimum cost
 *                                                  of ropes"
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Joining two ropes of length a and b costs (a + b), and gives one
 *    rope of length a + b. Join ALL ropes into one with MIN total cost.
 *  ✔ Same idea as Huffman coding (zip compression)
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        Input  : [4, 3, 2, 6]
 *        Output : 29
 *        2+3 = 5   (cost 5)     [4, 5, 6]
 *        4+5 = 9   (cost 9)     [6, 9]
 *        6+9 = 15  (cost 15)    [15]       total = 5 + 9 + 15 = 29
 *
 *  How to identify  (WHY HEAP?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal : "combine two, put the result back, repeat, minimise"
 *  ✔ Reason : a rope joined early is paid for AGAIN in every later
 *    join. So always join the two SHORTEST ropes (greedy). After each
 *    join a NEW rope is added → we need the 2 smallest again. A
 *    min-heap does this in O(log N).
 *  ✔ Which heap? we use the smallest next → MIN-heap
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME            SPACE
 *   ───────────────────────────────  ──────────────  ──────
 *   1. sort again every turn         O(N^2 log N)    O(1)
 *   2. min-heap  (best)              O(N log N)      O(N)
 *
 *  Dry run of approach 2
 *  ────────────────────────────────────────────────────────────────────────────
 *   heap (min first)    pop a, b   cost += a+b   push a+b
 *   ──────────────────  ─────────  ───────────   ────────
 *   [2, 3, 4, 6]        2, 3       5             5
 *   [4, 5, 6]           4, 5       5+9  = 14     9
 *   [6, 9]              6, 9       14+15 = 29    15
 *   [15]                stop → 29  ✔
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Brute force ->  sort before every join
│  ✔ Time O(N^2 log N)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

long long minCost(vector<long long> r) {
    long long cost = 0;
    while (r.size() > 1) {
        sort(r.begin(), r.end());
        long long s = r[0] + r[1];
        cost += s;
        r.erase(r.begin(), r.begin() + 2);
        r.push_back(s);
    }
    return cost;
}

int main() {

    cout << minCost({4, 3, 2, 6}) << endl;            // 29
    cout << minCost({4, 2, 7, 6, 9}) << endl;         // 62

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Min-heap (BEST) ->  pop two smallest, add cost, push the sum
│  ✔ Time O(N log N), Space O(N)
│  ✔ Use long long: costs can get big
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <queue>
#include <functional>
using namespace std;

long long minCost(const vector<long long>& r) {
    priority_queue<long long, vector<long long>, greater<long long>>
        pq(r.begin(), r.end());
    long long cost = 0;
    while (pq.size() > 1) {
        long long a = pq.top(); pq.pop();
        long long b = pq.top(); pq.pop();
        cost += a + b;
        pq.push(a + b);
    }
    return cost;
}

int main() {

    cout << minCost({4, 3, 2, 6}) << endl;            // 29
    cout << minCost({4, 2, 7, 6, 9}) << endl;         // 62
    cout << minCost({10}) << endl;                    // 0

    return 0;
}
