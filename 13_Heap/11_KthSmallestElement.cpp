/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                   11.  KTH SMALLEST ELEMENT IN AN ARRAY                   ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Top-K                       Source : GFG "Kth smallest"
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Given an array and k, return the kth SMALLEST element
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        Input  : arr = [7, 10, 4, 3, 20, 15],  k = 3
 *        Output : 7        (sorted: 3 4 7 10 15 20 → 3rd is 7)
 *
 *  How to identify  (WHY HEAP?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal : "kth smallest" → the word K
 *  ✔ Reason : keep only the k smallest numbers seen so far. When a new
 *    number comes, we must compare it with the BIGGEST of those k and
 *    throw the biggest out. "Biggest again and again" → MAX-heap.
 *  ✔ Which heap? k SMALLEST → kick out big ones → MAX-heap of size k
 *  ✔ It is the mirror image of file 10
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME            SPACE
 *   ───────────────────────────────  ──────────────  ──────
 *   1. sort, take a[k-1]             O(N log N)      O(1)
 *   2. min-heap of all, pop k-1      O(N + k log N)  O(N)
 *   3. max-heap of size k  (best)    O(N log k)      O(k)
 *
 *  Dry run of approach 3  (k = 3)
 *  ────────────────────────────────────────────────────────────────────────────
 *   num   heap after push (max first)   pop?    heap
 *   ────  ────────────────────────────  ──────  ──────────
 *    7    [7]                                   [7]
 *   10    [10, 7]                               [10, 7]
 *    4    [10, 7, 4]                            [10, 7, 4]
 *    3    [10, 7, 4, 3]                 10      [7, 4, 3]
 *   20    [20, 7, 4, 3]                 20      [7, 4, 3]
 *   15    [15, 7, 4, 3]                 15      [7, 4, 3]
 *                                          top = 7  ✔
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Brute force ->  sort, answer = a[k - 1]
│  ✔ Time O(N log N)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int kthSmallest(vector<int> a, int k) {
    sort(a.begin(), a.end());
    return a[k - 1];
}

int main() {

    cout << kthSmallest({7, 10, 4, 3, 20, 15}, 3) << endl;    // 7
    cout << kthSmallest({7, 10, 4, 20, 15}, 4) << endl;       // 15

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Min-heap of all ->  build O(N), pop k-1 times
│  ✔ Time O(N + k log N), Space O(N)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <queue>
#include <functional>
using namespace std;

int kthSmallest(const vector<int>& a, int k) {
    priority_queue<int, vector<int>, greater<int>> pq(a.begin(), a.end());
    for (int i = 0; i < k - 1; i++) pq.pop();
    return pq.top();
}

int main() {

    cout << kthSmallest({7, 10, 4, 3, 20, 15}, 3) << endl;    // 7
    cout << kthSmallest({7, 10, 4, 20, 15}, 4) << endl;       // 15

    return 0;
}


/*
┌── Approach 3 ─────────────────────────────────────────────────────────────┐
│  Max-heap of size k (BEST) ->  push, pop the biggest when size > k
│  ✔ Time O(N log k), Space O(k)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <queue>
using namespace std;

int kthSmallest(const vector<int>& a, int k) {
    priority_queue<int> pq;                 // max-heap
    for (int x : a) {
        pq.push(x);
        if ((int)pq.size() > k) pq.pop();   // throw out the biggest
    }
    return pq.top();
}

int main() {

    cout << kthSmallest({7, 10, 4, 3, 20, 15}, 3) << endl;    // 7
    cout << kthSmallest({7, 10, 4, 20, 15}, 4) << endl;       // 15

    return 0;
}
