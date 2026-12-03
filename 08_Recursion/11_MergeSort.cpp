/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                              11.  MERGE SORT                              ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Divide and conquer          Source : classic / LeetCode 912
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Sort an array in O(n log n) using divide and conquer
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        [38, 27, 43, 3, 9, 82, 10]  →  [3, 9, 10, 27, 38, 43, 82]
 *
 *  How to identify  (WHY RECURSION?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "sort", "O(n log n)", or any problem where you can solve
 *    two HALVES separately and COMBINE them (count inversions, etc.)
 *  ✔ Reason  : a 1-element array is already sorted (base case). Two
 *    sorted halves can be MERGED in O(n) with two pointers. So:
 *        sort(left half), sort(right half), merge them.
 *
 *  Recursion tree (DIVIDE going down, MERGE coming up)
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *                       [38 27 43 3 9 82 10]
 *                      /                    \
 *               [38 27 43 3]            [9 82 10]
 *               /          \            /       \
 *           [38 27]      [43 3]      [9 82]     [10]
 *           /    \       /    \      /    \       │
 *        [38]   [27]  [43]   [3]   [9]   [82]   [10]     ◄ base
 *           \    /       \    /      \    /       │
 *           [27 38]      [3 43]      [9 82]     [10]     ◄ merge
 *               \          /            \       /
 *              [3 27 38 43]            [9 10 82]
 *                      \                    /
 *                    [3 9 10 27 38 43 82]  ✔
 *
 *  The merge step (two pointers)
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        L = [3 27 38 43]   R = [9 10 82]
 *             ▲                  ▲
 *        3 < 9  → take 3     result: 3
 *        27 > 9 → take 9     result: 3 9
 *        27 > 10→ take 10    result: 3 9 10
 *        27 < 82→ take 27, 38, 43, then the rest of R (82)
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME          SPACE
 *   ───────────────────────────────  ────────────  ──────
 *   1. merge sort (recursive)        O(n log n)    O(n)
 *   2. bottom-up merge sort          O(n log n)    O(n)
 *      (sizes 1, 2, 4, ... no recursion)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Recursive merge sort ->  sort halves, merge with a temp array
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

void merge(vector<int>& a, int l, int m, int r) {
    vector<int> tmp;
    int i = l, j = m + 1;
    while (i <= m && j <= r) tmp.push_back(a[i] <= a[j] ? a[i++] : a[j++]);
    while (i <= m) tmp.push_back(a[i++]);
    while (j <= r) tmp.push_back(a[j++]);
    for (int k = l; k <= r; k++) a[k] = tmp[k - l];
}

void mergeSort(vector<int>& a, int l, int r) {
    if (l >= r) return;                     // 0 or 1 element
    int m = l + (r - l) / 2;
    mergeSort(a, l, m);                     // left half
    mergeSort(a, m + 1, r);                 // right half
    merge(a, l, m, r);                      // combine
}

int main() {

    vector<int> a = {38, 27, 43, 3, 9, 82, 10};
    mergeSort(a, 0, a.size() - 1);
    for (int x : a) cout << x << " ";       // 3 9 10 27 38 43 82
    cout << endl;

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Watch it ->  print every merge with its depth
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
using namespace std;

void mergeSort(vector<int>& a, int l, int r, int d) {
    if (l >= r) return;
    int m = (l + r) / 2;
    mergeSort(a, l, m, d + 1);
    mergeSort(a, m + 1, r, d + 1);
    vector<int> tmp;
    int i = l, j = m + 1;
    while (i <= m && j <= r) tmp.push_back(a[i] <= a[j] ? a[i++] : a[j++]);
    while (i <= m) tmp.push_back(a[i++]);
    while (j <= r) tmp.push_back(a[j++]);
    for (int k = l; k <= r; k++) a[k] = tmp[k - l];
    cout << string(d * 2, ' ') << "merged [";
    for (int k = l; k <= r; k++) cout << a[k] << (k < r ? " " : "");
    cout << "]" << endl;
}

int main() {

    vector<int> a = {38, 27, 43, 3};
    mergeSort(a, 0, 3, 0);
    //   merged [27 38]
    //   merged [3 43]
    // merged [3 27 38 43]

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Bottom-up merge sort ->  merge runs of size 1, 2, 4, ... (no stack)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {

    vector<int> a = {38, 27, 43, 3, 9, 82, 10};
    int n = a.size();
    for (int size = 1; size < n; size *= 2) {
        for (int l = 0; l + size < n; l += 2 * size) {
            int m = l + size - 1, r = min(l + 2 * size - 1, n - 1);
            inplace_merge(a.begin() + l, a.begin() + m + 1, a.begin() + r + 1);
        }
    }
    for (int x : a) cout << x << " ";       // 3 9 10 27 38 43 82
    cout << endl;

    return 0;
}
