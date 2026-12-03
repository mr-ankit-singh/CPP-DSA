/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                 09.  ★ KTH LARGEST ELEMENT  (quickselect)                 ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : partition, keep only the side with index k  Source : LC 215
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Return the kth largest element (not distinct: duplicates count)
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        [3, 2, 1, 5, 6, 4],          k = 2   → 5
 *        [3, 2, 3, 1, 2, 4, 5, 5, 6], k = 4   → 4
 *
 *  How to identify  (WHY QUICKSELECT?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "kth largest / smallest", "median", "top k" — we don't
 *    need the whole array sorted
 *  ✔ Reason  : kth largest = index n - k in ascending order. One
 *    partition puts the pivot at its FINAL index p. If p is our target
 *    → done; else recurse into ONE side only.
 *
 *        a = [3 2 1 5 6 4], target = 6 - 2 = 4
 *
 *        partition (pivot 4):   3 2 1 [4] 6 5      p = 3 < 4 → go right
 *        right part [6 5], pivot 5:  [5] 6          p = 4 == target ✔
 *        answer 5
 *
 *        work: n + n/2 + n/4 + ... ≈ 2n → O(n) average
 *        (random pivot avoids the O(n²) worst case on sorted input)
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME            SPACE
 *   ───────────────────────────────  ──────────────  ──────
 *   1. sort                          O(n log n)      O(1)
 *   2. min-heap of size k (13_Heap/10)  O(n log k)      O(k)
 *   3. quickselect, random pivot     O(n) average    O(1)
 *   4. nth_element (STL)             O(n) average    O(1)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Sort descending ->  take index k - 1
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int findKthLargest(vector<int> a, int k) {
    sort(a.rbegin(), a.rend());
    return a[k - 1];
}

int main() {

    cout << findKthLargest({3, 2, 1, 5, 6, 4}, 2) << " "
         << findKthLargest({3, 2, 3, 1, 2, 4, 5, 5, 6}, 4) << endl;    // 5 4

    return 0;
}


/*
┌── Approach 3 ─────────────────────────────────────────────────────────────┐
│  Quickselect (BEST by hand) ->  random pivot, one side per step
│  ✔ three-way split (<, ==, >) handles many duplicates
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <cstdlib>
using namespace std;

int findKthLargest(vector<int> a, int k) {
    int target = a.size() - k;              // index in ascending order
    int lo = 0, hi = a.size() - 1;
    while (true) {
        int pivot = a[lo + rand() % (hi - lo + 1)];
        // [lo,lt) < pivot,  [lt,i) == pivot,  (gt,hi] > pivot
        int lt = lo, i = lo, gt = hi;
        while (i <= gt) {
            if (a[i] < pivot) swap(a[lt++], a[i++]);
            else if (a[i] > pivot) swap(a[i], a[gt--]);
            else i++;
        }
        if (target < lt) hi = lt - 1;
        else if (target > gt) lo = gt + 1;
        else return pivot;                  // target inside the == block
    }
}

int main() {

    cout << findKthLargest({3, 2, 1, 5, 6, 4}, 2) << " "
         << findKthLargest({3, 2, 3, 1, 2, 4, 5, 5, 6}, 4) << " "
         << findKthLargest({7, 7, 7, 7}, 3) << endl;    // 5 4 7

    return 0;
}


/*
┌── Approach 4 ─────────────────────────────────────────────────────────────┐
│  nth_element ->  the STL quickselect
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int findKthLargest(vector<int> a, int k) {
    nth_element(a.begin(), a.begin() + (k - 1), a.end(), greater<int>());
    return a[k - 1];
}

int main() {

    cout << findKthLargest({3, 2, 1, 5, 6, 4}, 2) << " "
         << findKthLargest({3, 2, 3, 1, 2, 4, 5, 5, 6}, 4) << endl;    // 5 4

    return 0;
}
