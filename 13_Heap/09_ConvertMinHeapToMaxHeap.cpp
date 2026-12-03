/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                     09.  CONVERT MIN-HEAP TO MAX-HEAP                     ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Heap basics (build heap)    Source : GFG "Convert min
 *                                                  heap to max heap"
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Given an array that is a MIN-heap, rearrange it into a MAX-heap
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        Input  : [3, 5, 9, 6, 8, 20, 10, 12, 18, 9]
 *        Output : [20, 18, 10, 12, 9, 9, 3, 5, 6, 8]   (one valid answer)
 *
 *  How to identify  (WHY HEAP?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal : output must satisfy the max-heap rule
 *  ✔ Reason : the min-heap order does not help at all. We just treat
 *    it as a random array and run BUILD HEAP (heapifyDown from N/2-1
 *    down to 0). Build heap is O(N), cheaper than sorting.
 *  ✔ Trap  : many people "reverse" the array. That does NOT give a
 *    heap in general.
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME         SPACE
 *   ───────────────────────────────  ───────────  ──────────
 *   1. sort descending               O(N log N)   O(1)
 *      (a sorted desc array is
 *       always a max-heap)
 *   2. build heap (heapifyDown)      O(N)         O(1)
 *   3. STL make_heap()               O(N)         O(1)
 *
 *  Dry run (small)
 *  ────────────────────────────────────────────────────────────────────────────
 *        min-heap [1, 2, 3, 4]          last non-leaf = 4/2-1 = 1
 *
 *            1                 1                   4
 *          /   \             /   \               /   \
 *         2     3    ──►    4     3     ──►     2     3
 *        /                 /                   /
 *       4                 2                   1
 *    heapifyDown(1):    2 < 4 swap   heapifyDown(0): 1 sinks
 *    result [4, 2, 3, 1]
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Sort descending ->  sort(a.begin(), a.end(), greater<int>());
│  ✔ A sorted descending array is ALWAYS a valid max-heap
│  ✔ Time O(N log N) → works, but slower than needed
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
#include <functional>
using namespace std;

int main() {

    vector<int> a = {3, 5, 9, 6, 8, 20, 10, 12, 18, 9};
    sort(a.begin(), a.end(), greater<int>());

    for (int x : a) cout << x << " ";       // 20 18 12 10 9 9 8 6 5 3
    cout << endl;
    cout << boolalpha << is_heap(a.begin(), a.end()) << endl;  // true

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Build heap ->  heapifyDown(i) for i = N/2-1 down to 0
│  ✔ Time O(N), Space O(1)  → the best answer
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

void heapifyDown(vector<int>& a, int i, int n) {
    while (true) {
        int big = i, l = 2 * i + 1, r = 2 * i + 2;
        if (l < n && a[l] > a[big]) big = l;
        if (r < n && a[r] > a[big]) big = r;
        if (big == i) break;
        swap(a[i], a[big]);
        i = big;
    }
}

void convertToMaxHeap(vector<int>& a) {
    int n = a.size();
    for (int i = n / 2 - 1; i >= 0; i--) heapifyDown(a, i, n);
}

int main() {

    vector<int> a = {3, 5, 9, 6, 8, 20, 10, 12, 18, 9};
    convertToMaxHeap(a);

    for (int x : a) cout << x << " ";       // 20 18 10 12 9 9 3 5 6 8
    cout << endl;
    cout << boolalpha << is_heap(a.begin(), a.end()) << endl;  // true

    vector<int> b = {1, 2, 3, 4};
    convertToMaxHeap(b);
    for (int x : b) cout << x << " ";       // 4 2 3 1
    cout << endl;

    return 0;
}


/*
┌── Approach 3 ─────────────────────────────────────────────────────────────┐
│  STL ->  make_heap(a.begin(), a.end());
│  ✔ Same O(N) build heap, already written for you
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {

    vector<int> a = {3, 5, 9, 6, 8, 20, 10, 12, 18, 9};
    make_heap(a.begin(), a.end());

    cout << a[0] << endl;                   // 20
    cout << boolalpha << is_heap(a.begin(), a.end()) << endl;  // true

    return 0;
}
