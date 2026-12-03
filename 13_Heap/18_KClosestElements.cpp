/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                     18.  FIND K CLOSEST ELEMENTS TO X                     ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Top-K (+ when NOT heap)     Source : LeetCode 658
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Given a SORTED array, k and x, return the k numbers closest to x,
 *    in ascending order
 *  ✔ Tie (same distance) → the SMALLER number wins
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        Input  : arr = [1, 2, 3, 4, 5],  k = 4,  x = 3
 *        Output : [1, 2, 3, 4]
 *        distance from 3 :  2  1  0  1  2  → 5 and 1 tie, 1 wins
 *
 *  How to identify  (WHY HEAP?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal : "k closest" → the word K
 *  ✔ Reason : keep k numbers with the smallest distance |a - x|.
 *    Kick out the FARTHEST one each time → MAX-heap of {dist, value}.
 *    For a tie, the bigger value has "worse" priority and is kicked
 *    first — a pair {dist, value} does that automatically.
 *  ✔ Which heap? k CLOSEST → MAX-heap of size k
 *  ⚠ BUT the array is SORTED. Sorted input = think binary search /
 *    two pointers first. Heap ignores the sorted order. So here the
 *    heap is OK, but NOT the best.
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME              SPACE
 *   ───────────────────────────────  ────────────────  ──────
 *   1. sort by distance              O(N log N)        O(N)
 *   2. max-heap of size k            O(N log k)        O(k)
 *   3. two pointers (shrink window)  O(N - k)          O(1)
 *   4. binary search window (best)   O(log(N-k) + k)   O(1)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Sort by distance ->  stable sort by |a - x|, take k, sort again
│  ✔ Time O(N log N)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
#include <cstdlib>
using namespace std;

vector<int> kClosest(vector<int> a, int k, int x) {
    stable_sort(a.begin(), a.end(), [x](int p, int q) {
        return abs(p - x) < abs(q - x);     // tie keeps smaller first
    });
    vector<int> res(a.begin(), a.begin() + k);
    sort(res.begin(), res.end());
    return res;
}

int main() {

    for (int v : kClosest({1, 2, 3, 4, 5}, 4, 3)) cout << v << " ";
    cout << endl;                           // 1 2 3 4

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Max-heap of size k ->  heap of {|a-x|, a}
│  ✔ Time O(N log k)
│  ✔ Tie: same distance → bigger a is on top → popped first  ✔
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <cstdlib>
using namespace std;

vector<int> kClosest(const vector<int>& a, int k, int x) {
    priority_queue<pair<int, int>> pq;      // {dist, value}
    for (int v : a) {
        pq.push({abs(v - x), v});
        if ((int)pq.size() > k) pq.pop();
    }
    vector<int> res;
    while (!pq.empty()) {
        res.push_back(pq.top().second);
        pq.pop();
    }
    sort(res.begin(), res.end());
    return res;
}

int main() {

    for (int v : kClosest({1, 2, 3, 4, 5}, 4, 3)) cout << v << " ";
    cout << endl;                           // 1 2 3 4

    for (int v : kClosest({1, 1, 2, 3, 4, 5}, 4, -1)) cout << v << " ";
    cout << endl;                           // 1 1 2 3

    return 0;
}


/*
┌── Approach 3 ─────────────────────────────────────────────────────────────┐
│  Two pointers ->  window [l, r], drop the farther end until size k
│  ✔ Time O(N - k), uses the sorted order
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

vector<int> kClosest(const vector<int>& a, int k, int x) {
    int l = 0, r = a.size() - 1;
    while (r - l + 1 > k) {
        if (x - a[l] <= a[r] - x) r--;      // right end is farther
        else l++;
    }
    return vector<int>(a.begin() + l, a.begin() + r + 1);
}

int main() {

    for (int v : kClosest({1, 2, 3, 4, 5}, 4, 3)) cout << v << " ";
    cout << endl;                           // 1 2 3 4

    return 0;
}


/*
┌── Approach 4 ─────────────────────────────────────────────────────────────┐
│  Binary search the window start (BEST) ->  O(log(N-k) + k)
│  ✔ Compare x - a[mid] with a[mid+k] - x to move the window
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

vector<int> kClosest(const vector<int>& a, int k, int x) {
    int lo = 0, hi = a.size() - k;
    while (lo < hi) {
        int mid = (lo + hi) / 2;
        if (x - a[mid] > a[mid + k] - x) lo = mid + 1;
        else hi = mid;
    }
    return vector<int>(a.begin() + lo, a.begin() + lo + k);
}

int main() {

    for (int v : kClosest({1, 2, 3, 4, 5}, 4, 3)) cout << v << " ";
    cout << endl;                           // 1 2 3 4

    for (int v : kClosest({1, 1, 2, 3, 4, 5}, 4, -1)) cout << v << " ";
    cout << endl;                           // 1 1 2 3

    return 0;
}
