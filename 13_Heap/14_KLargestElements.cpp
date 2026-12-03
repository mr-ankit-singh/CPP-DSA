/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                          14.  K LARGEST ELEMENTS                          ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Top-K                       Source : GFG "k largest
 *                                                  elements"
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Return the k largest elements of the array in DESCENDING order
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        Input  : arr = [12, 5, 787, 1, 23],  k = 2
 *        Output : [787, 23]
 *
 *  How to identify  (WHY HEAP?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal : "k largest" → the word K
 *  ✔ Reason : we need only k items, not a full sort. A MIN-heap of
 *    size k always holds the k biggest seen so far; its top is the
 *    weakest member, which gets kicked out when a bigger one comes.
 *  ✔ Which heap? k LARGEST → MIN-heap of size k
 *  ✔ When k is close to N, plain sort is just as good
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME              SPACE
 *   ───────────────────────────────  ────────────────  ──────
 *   1. sort descending, take k       O(N log N)        O(1)
 *   2. min-heap of size k  (best)    O(N log k)        O(k)
 *   3. STL partial_sort              O(N log k)        O(1)
 *
 *  Dry run of approach 2  (k = 2)
 *  ────────────────────────────────────────────────────────────────────────────
 *   num    heap (min first)    action
 *   ────   ────────────────    ────────────────
 *    12    [12]
 *     5    [5, 12]
 *   787    [12, 787]           pop 5
 *     1    [12, 787]           pop 1
 *    23    [23, 787]           pop 12
 *   pop all → 23, 787 → reverse → [787, 23]  ✔
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Brute force ->  sort descending, take first k
│  ✔ Time O(N log N)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
#include <functional>
using namespace std;

vector<int> kLargest(vector<int> a, int k) {
    sort(a.begin(), a.end(), greater<int>());
    return vector<int>(a.begin(), a.begin() + k);
}

int main() {

    for (int x : kLargest({12, 5, 787, 1, 23}, 2)) cout << x << " ";
    cout << endl;                           // 787 23

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Min-heap of size k (BEST) ->  keep k biggest, then empty the heap
│  ✔ Time O(N log k), Space O(k)
│  ✔ Heap gives ascending order when popped → reverse at the end
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <functional>
using namespace std;

vector<int> kLargest(const vector<int>& a, int k) {
    priority_queue<int, vector<int>, greater<int>> pq;
    for (int x : a) {
        pq.push(x);
        if ((int)pq.size() > k) pq.pop();
    }
    vector<int> res;
    while (!pq.empty()) {
        res.push_back(pq.top());
        pq.pop();
    }
    reverse(res.begin(), res.end());        // descending
    return res;
}

int main() {

    for (int x : kLargest({12, 5, 787, 1, 23}, 2)) cout << x << " ";
    cout << endl;                           // 787 23

    for (int x : kLargest({1, 23, 12, 9, 30, 2, 50}, 3)) cout << x << " ";
    cout << endl;                           // 50 30 23

    return 0;
}


/*
┌── Approach 3 ─────────────────────────────────────────────────────────────┐
│  STL partial_sort ->  partial_sort(b, b + k, e, greater<int>());
│  ✔ Inside it uses a HEAP of size k. Only the first k get sorted.
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
#include <functional>
using namespace std;

int main() {

    vector<int> a = {1, 23, 12, 9, 30, 2, 50};
    int k = 3;
    partial_sort(a.begin(), a.begin() + k, a.end(), greater<int>());

    for (int i = 0; i < k; i++) cout << a[i] << " ";    // 50 30 23
    cout << endl;

    return 0;
}
