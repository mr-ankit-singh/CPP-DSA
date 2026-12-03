/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                           26.  COUNT INVERSIONS                           ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Merge sort counting         Source : GFG "Inversion count"
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ An inversion is a pair (i, j) with i < j and a[i] > a[j].
 *    Count all inversions. (It measures how "unsorted" the array is.)
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        [2, 4, 1, 3, 5]
 *
 *        inversions:  (2,1)  (4,1)  (4,3)      → 3
 *
 *  How to identify  (WHICH ARRAY TECHNIQUE?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal    : "pairs i < j with a[i] > a[j]", "how many swaps to
 *    sort" (bubble sort swaps = inversions), n up to 10^5
 *  ✔ Brute     : check all pairs → O(n²) → too slow for 10^5
 *  ✔ Technique : MERGE SORT. While merging two SORTED halves, if a
 *    right element R is taken before left element L, then R is
 *    smaller than L AND all remaining left elements → add
 *    (number left in the left half) in one step.
 *
 *        merging  left = [2, 4]   right = [1, 3, 5]
 *
 *        compare 2 vs 1 → take 1 → 1 is smaller than 2 AND 4  → +2
 *        compare 2 vs 3 → take 2
 *        compare 4 vs 3 → take 3 → 3 is smaller than 4        → +1
 *        take 4, take 5                                total  = 3 ✔
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME          SPACE
 *   ───────────────────────────────  ────────────  ──────
 *   1. all pairs                     O(n²)         O(1)
 *   2. merge sort counting  (best)   O(n log n)    O(n)
 *   3. Fenwick tree (see 11_Tree/07)    O(n log n)    O(n)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Brute force ->  every pair i < j
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {

    vector<int> a = {2, 4, 1, 3, 5};
    long long inv = 0;
    for (int i = 0; i < (int)a.size(); i++)
        for (int j = i + 1; j < (int)a.size(); j++)
            if (a[i] > a[j]) inv++;
    cout << inv << endl;                    // 3

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Merge sort counting (BEST) ->  when right wins, add (mid - i + 1)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

long long mergeCount(vector<int>& a, int l, int r) {
    if (l >= r) return 0;
    int m = (l + r) / 2;
    long long cnt = mergeCount(a, l, m) + mergeCount(a, m + 1, r);
    vector<int> tmp;
    int i = l, j = m + 1;
    while (i <= m && j <= r) {
        if (a[i] <= a[j]) tmp.push_back(a[i++]);
        else {
            cnt += m - i + 1;               // a[j] < all of a[i..m]
            tmp.push_back(a[j++]);
        }
    }
    while (i <= m) tmp.push_back(a[i++]);
    while (j <= r) tmp.push_back(a[j++]);
    for (int k = l; k <= r; k++) a[k] = tmp[k - l];
    return cnt;
}

int main() {

    vector<int> a = {2, 4, 1, 3, 5};
    cout << mergeCount(a, 0, a.size() - 1) << endl;     // 3

    vector<int> b = {5, 4, 3, 2, 1};        // fully reversed: n(n-1)/2
    cout << mergeCount(b, 0, b.size() - 1) << endl;     // 10

    return 0;
}
