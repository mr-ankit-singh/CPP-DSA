/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                18.  ★ COUNT OF SMALLER NUMBERS AFTER SELF                 ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : merge sort carrying original indexes  Source : LC 315 (Hard)
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ counts[i] = how many elements to the RIGHT of nums[i] are smaller
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        [5, 2, 6, 1]   → [2, 1, 1, 0]
 *        5: 2, 1 smaller → 2      2: 1 → 1      6: 1 → 1      1: → 0
 *
 *  How to identify  (WHY MERGE SORT?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "for each element, count smaller ones to its right"
 *    (inversions, but PER ELEMENT)
 *  ✔ Reason  : sort (value, original index) pairs with merge sort.
 *    While merging L and R: when we take an element x from L, every
 *    element already taken from R is smaller than x AND was to its
 *    right in the original array → add that number to counts[x.index].
 *
 *        merge L = [2 5]  R = [1 6]   (pairs show value/index)
 *
 *        compare      take       taken from R so far   counts update
 *        ─────────    ────────   ───────────────────   ─────────────
 *        2 vs 1       R: 1/3              1
 *        2 vs 6       L: 2/1              1             counts[1] += 1
 *        5 vs 6       L: 5/0              1             counts[0] += 1
 *        - vs 6       R: 6/2              2
 *
 *        plus counts from the lower levels:
 *          [5 | 2] → 5 passes 2 → counts[0] += 1
 *          [6 | 1] → 6 passes 1 → counts[2] += 1
 *        total: counts = [2, 1, 1, 0] ✔
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME         SPACE
 *   ───────────────────────────────  ───────────  ──────
 *   1. scan right for each i         O(n²)        O(1)
 *   2. merge sort with indexes       O(n log n)   O(n)
 *   (Fenwick tree over compressed values: also O(n log n))
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Brute force ->  for each i scan everything to its right
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

vector<int> countSmaller(const vector<int>& a) {
    int n = a.size();
    vector<int> res(n, 0);
    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++)
            if (a[j] < a[i]) res[i]++;
    return res;
}

int main() {

    for (int x : countSmaller({5, 2, 6, 1})) cout << x << " ";
    cout << endl;                           // 2 1 1 0

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Merge sort of indexes (BEST) ->  count R-elements taken before each L
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

vector<int> vals, idx, tmp, cnt;

void sortCount(int lo, int hi) {
    if (lo >= hi) return;
    int mid = (lo + hi) / 2;
    sortCount(lo, mid);
    sortCount(mid + 1, hi);
    int i = lo, j = mid + 1, k = lo, takenRight = 0;
    while (i <= mid || j <= hi) {
        if (j > hi || (i <= mid && vals[idx[i]] <= vals[idx[j]])) {
            cnt[idx[i]] += takenRight;      // smaller right elements passed
            tmp[k++] = idx[i++];
        } else {
            takenRight++;
            tmp[k++] = idx[j++];
        }
    }
    for (int t = lo; t <= hi; t++) idx[t] = tmp[t];
}

vector<int> countSmaller(const vector<int>& a) {
    int n = a.size();
    vals = a;
    idx.resize(n); tmp.resize(n); cnt.assign(n, 0);
    for (int i = 0; i < n; i++) idx[i] = i;
    sortCount(0, n - 1);
    return cnt;
}

int main() {

    for (int x : countSmaller({5, 2, 6, 1})) cout << x << " ";
    cout << endl;                           // 2 1 1 0
    for (int x : countSmaller({-1, -1})) cout << x << " ";
    cout << endl;                           // 0 0

    return 0;
}
