/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                             03.  ★ MERGE SORT                             ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  The idea  (divide and conquer)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ SPLIT the array in two halves, sort each half (recursively),
 *    then MERGE the two sorted halves into one sorted array.
 *
 *  Recursion tree for [5, 2, 4, 1, 3, 6]
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *                     [5 2 4 1 3 6]                 split
 *                    /             \
 *               [5 2 4]           [1 3 6]
 *               /     \           /     \
 *            [5 2]    [4]      [1 3]    [6]
 *            /   \             /   \
 *          [5]   [2]         [1]   [3]              single = sorted
 *            \   /             \   /
 *            [2 5]    [4]      [1 3]    [6]         merge
 *               \     /           \     /
 *               [2 4 5]           [1 3 6]
 *                    \             /
 *                     [1 2 3 4 5 6]
 *
 *  The merge step  (two pointers)
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        L = [2 4 5]   R = [1 3 6]
 *
 *        i   j   compare     take   output
 *        ─   ─   ─────────   ────   ───────────
 *        0   0   2 vs 1      1      1
 *        0   1   2 vs 3      2      1 2
 *        1   1   4 vs 3      3      1 2 3
 *        1   2   4 vs 6      4      1 2 3 4
 *        2   2   5 vs 6      5      1 2 3 4 5
 *        -   2   L empty     6      1 2 3 4 5 6
 *
 *  ✔ On a tie take from L first (<=) → STABLE
 *
 *  Why O(n log n)?
 *  ────────────────────────────────────────────────────────────────────────────
 *        levels of the tree = log₂ n
 *        each level merges n elements in total → O(n) per level
 *        total = O(n log n) in EVERY case (best = worst)
 *        extra memory O(n) for the temporary array
 *
 *  ✔ Merge sort is the base of: count inversions (01_Array/26), reverse
 *    pairs (17), count smaller after self (18), external sorting of
 *    huge files, sorting linked lists
 */


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Merge sort (top-down) ->  recursive split + merge with a buffer
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

void mergeHalves(vector<int>& a, int lo, int mid, int hi, vector<int>& tmp) {
    int i = lo, j = mid + 1, k = lo;
    while (i <= mid && j <= hi) tmp[k++] = (a[i] <= a[j]) ? a[i++] : a[j++];
    while (i <= mid) tmp[k++] = a[i++];
    while (j <= hi) tmp[k++] = a[j++];
    for (int t = lo; t <= hi; t++) a[t] = tmp[t];
}

void mergeSort(vector<int>& a, int lo, int hi, vector<int>& tmp) {
    if (lo >= hi) return;                   // 0 or 1 element
    int mid = lo + (hi - lo) / 2;
    mergeSort(a, lo, mid, tmp);
    mergeSort(a, mid + 1, hi, tmp);
    mergeHalves(a, lo, mid, hi, tmp);
}

int main() {

    vector<int> a = {5, 2, 4, 1, 3, 6}, tmp(a.size());
    mergeSort(a, 0, a.size() - 1, tmp);
    for (int x : a) cout << x << " ";
    cout << endl;                           // 1 2 3 4 5 6

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Bottom-up merge sort ->  merge runs of size 1, 2, 4, ... (no recursion)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {

    vector<int> a = {5, 2, 4, 1, 3, 6, 0}, tmp(a.size());
    int n = a.size();
    for (int width = 1; width < n; width *= 2) {
        for (int lo = 0; lo < n - width; lo += 2 * width) {
            int mid = lo + width - 1, hi = min(lo + 2 * width - 1, n - 1);
            merge(a.begin() + lo, a.begin() + mid + 1,          // std::merge
                  a.begin() + mid + 1, a.begin() + hi + 1, tmp.begin() + lo);
            copy(tmp.begin() + lo, tmp.begin() + hi + 1, a.begin() + lo);
        }
        cout << "width " << width << ": ";
        for (int x : a) cout << x << " ";
        cout << endl;
    }
    // width 1: 2 5 1 4 3 6 0
    // width 2: 1 2 4 5 0 3 6
    // width 4: 0 1 2 3 4 5 6

    return 0;
}
