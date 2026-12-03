/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                    04.  ★ QUICK SORT  (+ QUICKSELECT)                     ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  The idea
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Pick a PIVOT. PARTITION: smaller items to its left, bigger to its
 *    right. Now the pivot is in its FINAL place. Sort both sides the
 *    same way. (Merge sort works after the split, quick sort works
 *    BEFORE the split.)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  LOMUTO PARTITION  (pivot = last element)                            ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        i = boundary: a[lo..i-1] < pivot
 *        for j = lo..hi-1: if a[j] < pivot → swap a[i], a[j], i++
 *        finally swap a[i] with the pivot
 *
 *        a = [5, 2, 4, 1, 3]   pivot = 3
 *
 *        j   a[j]   < 3?   action            array           i
 *        ─   ────   ────   ───────────────   ─────────────   ─
 *        0    5     no     -                 5 2 4 1 3       0
 *        1    2     yes    swap a0,a1        2 5 4 1 3       1
 *        2    4     no     -                 2 5 4 1 3       1
 *        3    1     yes    swap a1,a3        2 1 4 5 3       2
 *        end         put pivot at i=2        2 1 [3] 5 4
 *                                            └<3┘    └>3┘
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  PIVOT CHOICE  —  the worst case                                     ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        sorted input + "last element" pivot:
 *        [1 2 3 4 5] → pivot 5 → left has 4, right has 0
 *                    → pivot 4 → left 3 ... → n levels → O(n²) ✘
 *
 *        fix: RANDOM pivot (or median of three) → expected O(n log n)
 *
 *        balanced splits:   log n levels × O(n) work = O(n log n)
 *        always 1-sided:      n   levels × O(n) work = O(n²)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  HOARE PARTITION  (two pointers from both ends)                      ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        i moves right while a[i] < pivot, j moves left while
 *        a[j] > pivot, then swap a[i], a[j]. Fewer swaps than Lomuto
 *        and handles many duplicates better.
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   4)  QUICKSELECT  —  kth smallest in O(n) average                        ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        after one partition the pivot sits at index p (final place)
 *            k == p → done
 *            k <  p → only search the LEFT part
 *            k >  p → only search the RIGHT part
 *        one side per step → n + n/2 + n/4 + ... = O(n) on average
 *        (std::nth_element does this)
 */


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Quick sort, Lomuto partition, random pivot
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <cstdlib>
#include <algorithm>
using namespace std;

int partitionLomuto(vector<int>& a, int lo, int hi) {
    swap(a[lo + rand() % (hi - lo + 1)], a[hi]);    // random pivot to the end
    int pivot = a[hi], i = lo;
    for (int j = lo; j < hi; j++)
        if (a[j] < pivot) swap(a[i++], a[j]);
    swap(a[i], a[hi]);
    return i;                               // pivot's final index
}

void quickSort(vector<int>& a, int lo, int hi) {
    if (lo >= hi) return;
    int p = partitionLomuto(a, lo, hi);
    quickSort(a, lo, p - 1);
    quickSort(a, p + 1, hi);
}

int main() {

    vector<int> a = {5, 2, 4, 1, 3, 9, 7, 7, 0};
    quickSort(a, 0, a.size() - 1);
    for (int x : a) cout << x << " ";
    cout << endl;                           // 0 1 2 3 4 5 7 7 9

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Hoare partition ->  two pointers moving towards each other
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

void quickSortHoare(vector<int>& a, int lo, int hi) {
    if (lo >= hi) return;
    int pivot = a[lo + (hi - lo) / 2];
    int i = lo - 1, j = hi + 1;
    while (true) {
        do i++; while (a[i] < pivot);
        do j--; while (a[j] > pivot);
        if (i >= j) break;
        swap(a[i], a[j]);
    }
    quickSortHoare(a, lo, j);               // Hoare: split at j
    quickSortHoare(a, j + 1, hi);
}

int main() {

    vector<int> a = {3, 3, 3, 1, 2, 3, 3, 0};
    quickSortHoare(a, 0, a.size() - 1);
    for (int x : a) cout << x << " ";
    cout << endl;                           // 0 1 2 3 3 3 3 3

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Quickselect ->  kth smallest without sorting everything
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int kthSmallest(vector<int> a, int k) {     // k is 0-based
    int lo = 0, hi = a.size() - 1;
    while (true) {
        int pivot = a[hi], i = lo;
        for (int j = lo; j < hi; j++)
            if (a[j] < pivot) swap(a[i++], a[j]);
        swap(a[i], a[hi]);
        if (i == k) return a[i];
        if (k < i) hi = i - 1; else lo = i + 1;
    }
}

int main() {

    vector<int> a = {7, 10, 4, 3, 20, 15};
    cout << kthSmallest(a, 2) << endl;      // 7   (sorted: 3 4 7 10 15 20)
    nth_element(a.begin(), a.begin() + 2, a.end());
    cout << a[2] << endl;                   // 7   (STL version)

    return 0;
}
