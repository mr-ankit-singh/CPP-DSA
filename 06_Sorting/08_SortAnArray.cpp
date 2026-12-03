/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                  08.  SORT AN ARRAY  (no built-in sort)                   ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : choose an O(n log n) or O(n + k) sort  Source : LC 912
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Sort nums ascending in O(n log n) WITHOUT std::sort.
 *    -5·10⁴ <= nums[i] <= 5·10⁴, n up to 5·10⁴.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        [5, 2, 3, 1]          → [1, 2, 3, 5]
 *        [5, 1, 1, 2, 0, 0]    → [0, 0, 1, 1, 2, 5]
 *
 *  How to identify  (WHICH SORT?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "implement sorting yourself"
 *  ✔ Reason  : bubble / insertion are O(n²) → too slow for 5·10⁴.
 *    Options:
 *        merge sort (03)  safe O(n log n), O(n) memory
 *        heap sort        O(n log n), O(1) memory (below)
 *        quick sort (04)  needs a RANDOM pivot, else sorted / equal
 *                         inputs hit O(n²)
 *        counting sort    values in a range of 10⁵ → O(n + k)! (below)
 *
 *  Heap sort in one picture
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        1. build a MAX-heap in the array        [5 2 3 1] → [5 2 3 1]
 *        2. swap root (max) with the last item   [1 2 3 | 5]
 *        3. sift the new root down, heap size-1  [3 2 1 | 5]
 *        4. repeat                               [1 2 | 3 5] → ...
 *                                                → [1 2 3 5]
 *
 *  Counting sort with an OFFSET (negatives)
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        index = value + 50000     (-50000 → 0,  50000 → 100000)
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME         SPACE
 *   ───────────────────────────────  ───────────  ──────────
 *   1. heap sort                     O(n log n)   O(1)
 *   2. counting sort with offset     O(n + k)     O(k), k = 10⁵
 *   (merge sort: file 03, quick sort: file 04)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Heap sort ->  build max-heap, move the max to the end, repeat
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

void siftDown(vector<int>& a, int i, int n) {
    while (true) {
        int big = i, l = 2 * i + 1, r = 2 * i + 2;
        if (l < n && a[l] > a[big]) big = l;
        if (r < n && a[r] > a[big]) big = r;
        if (big == i) return;
        swap(a[i], a[big]);
        i = big;
    }
}

void heapSort(vector<int>& a) {
    int n = a.size();
    for (int i = n / 2 - 1; i >= 0; i--) siftDown(a, i, n);    // build heap
    for (int end = n - 1; end > 0; end--) {
        swap(a[0], a[end]);                 // max goes to its final place
        siftDown(a, 0, end);
    }
}

int main() {

    vector<int> a = {5, 1, 1, 2, 0, 0};
    heapSort(a);
    for (int x : a) cout << x << " ";
    cout << endl;                           // 0 0 1 1 2 5

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Counting sort with offset ->  O(n + k) for a known value range
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

vector<int> sortArray(const vector<int>& a) {
    const int OFF = 50000;
    vector<int> cnt(2 * OFF + 1, 0);
    for (int x : a) cnt[x + OFF]++;
    vector<int> res;
    for (int i = 0; i < (int)cnt.size(); i++)
        while (cnt[i]--) res.push_back(i - OFF);
    return res;
}

int main() {

    for (int x : sortArray({5, 2, 3, 1})) cout << x << " ";
    cout << endl;                           // 1 2 3 5
    for (int x : sortArray({-3, 50000, -50000, 0, -3})) cout << x << " ";
    cout << endl;                           // -50000 -3 -3 0 50000

    return 0;
}
