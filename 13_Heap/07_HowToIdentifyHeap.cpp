/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                      HOW TO IDENTIFY A HEAP QUESTION                      ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  The one-line test
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ "Do I need the BIGGEST or SMALLEST item AGAIN AND AGAIN, while
 *     items keep being ADDED or REMOVED?"
 *        YES → HEAP
 *        NO, only once → sort / nth_element / a simple loop is enough
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  5 SIGNALS THAT SCREAM "HEAP"                                        ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ SIGNAL 1 — the word K
 *        "kth largest", "k smallest", "top k", "k closest", "k most
 *        frequent"  → we only care about K items, not all N
 *
 *  ✔ SIGNAL 2 — repeated min / max
 *        "pick the 2 smallest, combine, put back, repeat"
 *        "always take the most / least ..."  → after every step the
 *        data changes, and we need the min / max again
 *
 *  ✔ SIGNAL 3 — many sorted lists
 *        "k sorted arrays / lists / rows" → compare only the heads
 *
 *  ✔ SIGNAL 4 — stream / online data
 *        "numbers arrive one by one", "after each insert tell me ..."
 *        → we can't sort again after every new number
 *
 *  ✔ SIGNAL 5 — shortest / cheapest with weights
 *        "minimum cost path", "shortest time", weights >= 0
 *        → Dijkstra / Prim with a min-heap
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  KEYWORD → PATTERN TABLE                                             ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   KEYWORD IN THE QUESTION            PATTERN            HEAP
 *   ─────────────────────────────────  ─────────────────  ──────────────
 *   kth largest / top k largest        Top-K              min-heap of k
 *   kth smallest / k smallest          Top-K              max-heap of k
 *   k closest / k nearest              Top-K              max-heap of k
 *   k most frequent                    Top-K + map        min-heap of k
 *   nearly sorted / k-sorted           sliding heap       min-heap k+1
 *   merge k sorted ...                 K-way merge        min-heap of k
 *   kth smallest in sorted matrix      K-way merge        min-heap
 *   median / middle of stream          Two heaps          max + min
 *   combine smallest repeatedly        Greedy             min-heap
 *   most frequent first / cooldown     Greedy             max-heap
 *   rooms / machines needed            Intervals          min-heap ends
 *   shortest path, weights >= 0        Dijkstra           min-heap
 *   minimum spanning tree              Prim               min-heap
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  DECISION FLOW                                                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *            Need min / max of a changing collection?
 *                     │
 *          ┌──── NO ──┴── YES ────┐
 *          ▼                      ▼
 *     sort once /            Only top K matter?
 *     nth_element                 │
 *                       ┌── YES ──┴── NO ───┐
 *                       ▼                   ▼
 *                 heap of size K      Need BOTH min and max,
 *                 O(N log K)          or delete any element?
 *                                           │
 *                                 ┌── YES ──┴── NO ───┐
 *                                 ▼                   ▼
 *                           multiset / set      full heap
 *                           (or two heaps)      (priority_queue)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   4)  MIN-HEAP OR MAX-HEAP?  (the most asked doubt)                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ RULE: the heap TOP must be the element you want to THROW OUT
 *    (or use) NEXT.
 *
 *   WANT                           KICK OUT        SO USE
 *   ─────────────────────────────  ──────────────  ──────────────
 *   k LARGEST                      the smallest    MIN-heap size k
 *   k SMALLEST                     the biggest     MAX-heap size k
 *   k CLOSEST                      the farthest    MAX-heap size k
 *   process smallest next          (use it)        MIN-heap
 *   process biggest next           (use it)        MAX-heap
 *
 *  ✔ Memory trick: "OPPOSITE heap for top-K, SAME heap for greedy"
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   5)  HEAP vs OTHER TOOLS  (when heap is NOT the answer)                  ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   SITUATION                               BETTER TOOL
 *   ──────────────────────────────────────  ─────────────────────────
 *   kth element once, array given           nth_element  O(N) avg
 *   max of every sliding window             monotonic deque O(N)
 *   need sorted order of everything         sort O(N log N)
 *   min + max + delete any                  multiset
 *   all edges weight 1                      plain BFS (queue)
 *   negative edge weights                   Bellman-Ford (not heap)
 *   k very close to N                       just sort
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   6)  COMPLEXITY YOU SHOULD SAY IN AN INTERVIEW                           ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   PATTERN          TIME                 SPACE
 *   ───────────────  ───────────────────  ──────────
 *   Top-K            O(N log K)           O(K)
 *   K-way merge      O(N log K)           O(K)
 *   Two heaps        O(log N) per insert  O(N)
 *   Greedy + heap    O(N log N)           O(N)
 *   Dijkstra         O((V + E) log V)     O(V + E)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   7)  TEMPLATES  (below, one block per pattern)                           ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   Top-K  →  K-way merge  →  Two heaps  →  Greedy combine  →
 *   Intervals  →  Dijkstra
 */


/*
┌── Template ───────────────────────────────────────────────────────────────┐
│  PATTERN 1: Top-K ->  keep a heap of size K
│  ✔ k largest → min-heap. Push, and if size > k, pop.
│  ✔ At the end: top() = kth largest, heap = the k largest
│  ✔ Why heap? We throw out the smallest again and again → a heap
│    gives that smallest in O(1) and removes it in O(log K)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <queue>
#include <vector>
#include <functional>
using namespace std;

int main() {

    vector<int> nums = {7, 2, 9, 4, 11, 5};
    int k = 3;

    priority_queue<int, vector<int>, greater<int>> pq;    // min-heap
    for (int x : nums) {
        pq.push(x);
        if ((int)pq.size() > k) pq.pop();
    }

    cout << "kth largest = " << pq.top() << endl;    // kth largest = 7

    return 0;
}


/*
┌── Template ───────────────────────────────────────────────────────────────┐
│  PATTERN 2: K-way merge ->  min-heap of {value, list, index}
│  ✔ Push the first element of every list
│  ✔ Pop the smallest, then push the NEXT element of the same list
│  ✔ Why heap? We need the smallest of K heads again and again
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <queue>
#include <vector>
#include <tuple>
#include <functional>
using namespace std;

int main() {

    vector<vector<int>> lists = {{1, 4, 7}, {2, 5}, {3, 6, 9}};
    using T = tuple<int, int, int>;         // {value, list, index}
    priority_queue<T, vector<T>, greater<T>> pq;

    for (int i = 0; i < (int)lists.size(); i++)
        if (!lists[i].empty()) pq.push({lists[i][0], i, 0});

    while (!pq.empty()) {
        auto [val, li, idx] = pq.top();
        pq.pop();
        cout << val << " ";
        if (idx + 1 < (int)lists[li].size())
            pq.push({lists[li][idx + 1], li, idx + 1});
    }
    cout << endl;                           // 1 2 3 4 5 6 7 9

    return 0;
}


/*
┌── Template ───────────────────────────────────────────────────────────────┐
│  PATTERN 3: Two heaps ->  max-heap (small half) + min-heap (big half)
│  ✔ Keep sizes equal or left bigger by 1
│  ✔ Median = left.top() or average of both tops
│  ✔ Why heap? We need the biggest of the small half and the smallest
│    of the big half, after every insert
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <queue>
#include <vector>
#include <functional>
using namespace std;

int main() {

    priority_queue<int> left;                               // max-heap
    priority_queue<int, vector<int>, greater<int>> right;   // min-heap

    for (int x : {5, 15, 1, 3}) {
        left.push(x);
        right.push(left.top()); left.pop();         // balance values
        if (right.size() > left.size()) {           // balance sizes
            left.push(right.top()); right.pop();
        }
        double med = left.size() > right.size()
                         ? left.top()
                         : (left.top() + right.top()) / 2.0;
        cout << med << " ";
    }
    cout << endl;                           // 5 10 5 4

    return 0;
}


/*
┌── Template ───────────────────────────────────────────────────────────────┐
│  PATTERN 4: Greedy combine ->  pop 2 smallest, push the result back
│  ✔ Repeat until one item is left
│  ✔ Why heap? After each combine a NEW value comes in → sorting once
│    is not enough, we need the smallest again
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <queue>
#include <vector>
#include <functional>
using namespace std;

int main() {

    vector<int> ropes = {4, 3, 2, 6};
    priority_queue<int, vector<int>, greater<int>> pq(ropes.begin(),
                                                      ropes.end());
    int cost = 0;
    while (pq.size() > 1) {
        int a = pq.top(); pq.pop();
        int b = pq.top(); pq.pop();
        cost += a + b;
        pq.push(a + b);
    }
    cout << "total cost = " << cost << endl;    // total cost = 29

    return 0;
}


/*
┌── Template ───────────────────────────────────────────────────────────────┐
│  PATTERN 5: Intervals ->  sort by start, min-heap of END times
│  ✔ The top = the room / machine that becomes free first
│  ✔ Why heap? Each new meeting needs the EARLIEST ending one
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <queue>
#include <vector>
#include <algorithm>
#include <functional>
using namespace std;

int main() {

    vector<pair<int, int>> meet = {{0, 30}, {5, 10}, {15, 20}};
    sort(meet.begin(), meet.end());

    priority_queue<int, vector<int>, greater<int>> ends;
    for (auto [s, e] : meet) {
        if (!ends.empty() && ends.top() <= s) ends.pop();   // reuse room
        ends.push(e);
    }
    cout << "rooms = " << ends.size() << endl;   // rooms = 2

    return 0;
}


/*
┌── Template ───────────────────────────────────────────────────────────────┐
│  PATTERN 6: Dijkstra ->  min-heap of {distance, node}
│  ✔ Pop the closest unvisited node, relax its edges
│  ✔ Why heap? We always need the node with the SMALLEST distance,
│    and distances keep changing
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <queue>
#include <vector>
#include <climits>
#include <functional>
using namespace std;

int main() {

    int n = 4;
    vector<vector<pair<int, int>>> adj(n);  // {neighbour, weight}
    adj[0] = {{1, 4}, {2, 1}};
    adj[2] = {{1, 2}, {3, 5}};
    adj[1] = {{3, 1}};

    vector<int> dist(n, INT_MAX);
    using P = pair<int, int>;
    priority_queue<P, vector<P>, greater<P>> pq;
    dist[0] = 0;
    pq.push({0, 0});

    while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();
        if (d > dist[u]) continue;          // stale entry
        for (auto [v, w] : adj[u]) {
            if (d + w < dist[v]) {
                dist[v] = d + w;
                pq.push({dist[v], v});
            }
        }
    }
    for (int x : dist) cout << x << " ";    // 0 3 1 4
    cout << endl;

    return 0;
}
