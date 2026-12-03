/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                   10.  KTH LARGEST ELEMENT IN AN ARRAY                    ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Top-K                       Source : LeetCode 215
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Given an array and k, return the kth LARGEST element
 *    (in sorted order, not the kth distinct one)
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        Input  : nums = [3, 2, 1, 5, 6, 4],  k = 2
 *        Output : 5        (sorted desc: 6 5 4 3 2 1 → 2nd is 5)
 *
 *  How to identify  (WHY HEAP?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal : "kth largest" → the word K
 *  ✔ Reason : we don't need the whole array sorted, only the top k.
 *    Keep a MIN-heap of size k. Its top is the SMALLEST of the k
 *    biggest = the kth largest. Every new number bigger than the top
 *    kicks the top out.
 *  ✔ Which heap? k LARGEST → kick out small ones → MIN-heap
 *  ✔ Bonus: works on a stream too (we never need all N at once)
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME            SPACE
 *   ───────────────────────────────  ──────────────  ──────
 *   1. sort, take a[n-k]             O(N log N)      O(1)
 *   2. max-heap of all, pop k-1      O(N + k log N)  O(N)
 *   3. min-heap of size k  (best)    O(N log k)      O(k)
 *   4. nth_element (quickselect)     O(N) average    O(1)
 *
 *  Dry run of approach 3  (k = 2)
 *  ────────────────────────────────────────────────────────────────────────────
 *   num   push → heap (min on left)   size > k?  pop    heap
 *   ────  ──────────────────────────  ─────────  ─────  ─────────
 *    3    [3]                         no                [3]
 *    2    [2, 3]                      no                [2, 3]
 *    1    [1, 2, 3]                   yes        1      [2, 3]
 *    5    [2, 3, 5]                   yes        2      [3, 5]
 *    6    [3, 5, 6]                   yes        3      [5, 6]
 *    4    [4, 5, 6]                   yes        4      [5, 6]
 *                                                   top = 5  ✔
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Brute force ->  sort, answer = a[n - k]
│  ✔ Time O(N log N). Simple, but sorts things we don't need.
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int kthLargest(vector<int> a, int k) {
    sort(a.begin(), a.end());
    return a[a.size() - k];
}

int main() {

    cout << kthLargest({3, 2, 1, 5, 6, 4}, 2) << endl;            // 5
    cout << kthLargest({3, 2, 3, 1, 2, 4, 5, 5, 6}, 4) << endl;   // 4

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Max-heap of all ->  build heap O(N), pop k-1 times
│  ✔ Time O(N + k log N), Space O(N)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <queue>
using namespace std;

int kthLargest(const vector<int>& a, int k) {
    priority_queue<int> pq(a.begin(), a.end());     // O(N)
    for (int i = 0; i < k - 1; i++) pq.pop();
    return pq.top();
}

int main() {

    cout << kthLargest({3, 2, 1, 5, 6, 4}, 2) << endl;            // 5
    cout << kthLargest({3, 2, 3, 1, 2, 4, 5, 5, 6}, 4) << endl;   // 4

    return 0;
}


/*
┌── Approach 3 ─────────────────────────────────────────────────────────────┐
│  Min-heap of size k (BEST heap answer) ->  push, pop when size > k
│  ✔ Time O(N log k), Space O(k)
│  ✔ This is the answer interviewers expect for "heap"
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <queue>
#include <functional>
using namespace std;

int kthLargest(const vector<int>& a, int k) {
    priority_queue<int, vector<int>, greater<int>> pq;
    for (int x : a) {
        pq.push(x);
        if ((int)pq.size() > k) pq.pop();
    }
    return pq.top();
}

int main() {

    cout << kthLargest({3, 2, 1, 5, 6, 4}, 2) << endl;            // 5
    cout << kthLargest({3, 2, 3, 1, 2, 4, 5, 5, 6}, 4) << endl;   // 4

    return 0;
}


/*
┌── Approach 4 ─────────────────────────────────────────────────────────────┐
│  nth_element (when NOT to use heap) ->  quickselect, O(N) average
│  ✔ If the whole array is given and you need ONE answer, this is
│    faster than a heap. A heap wins for streams / many queries.
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
#include <functional>
using namespace std;

int kthLargest(vector<int> a, int k) {
    nth_element(a.begin(), a.begin() + k - 1, a.end(), greater<int>());
    return a[k - 1];
}

int main() {

    cout << kthLargest({3, 2, 1, 5, 6, 4}, 2) << endl;            // 5
    cout << kthLargest({3, 2, 3, 1, 2, 4, 5, 5, 6}, 4) << endl;   // 4

    return 0;
}
