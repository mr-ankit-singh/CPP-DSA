/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                    07.  MERGE SORTED ARRAY  (in place)                    ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Two arrays, fill from back  Source : LeetCode 88
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ nums1 has m real numbers + n empty slots (0) at the end. nums2
 *    has n numbers. Both sorted. Merge nums2 INTO nums1, sorted.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        nums1 = [1, 2, 3, 0, 0, 0], m = 3
 *        nums2 = [2, 5, 6],          n = 3
 *        result: [1, 2, 2, 3, 5, 6]
 *
 *  How to identify  (WHY TWO POINTERS?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "two sorted arrays", "merge", "in place"
 *  ✔ Reason  : normal merge from the FRONT would overwrite nums1
 *    values we still need. The empty space is at the BACK → fill from
 *    the back, placing the BIGGER of the two current ends each time.
 *    Nothing useful is ever overwritten.
 *
 *        i = last real of nums1, j = last of nums2, k = last slot
 *
 *        nums1: [1, 2, 3, _, _, _]     nums2: [2, 5, 6]
 *                      i        k                   j
 *        6 > 3 → put 6 at k     → [1, 2, 3, _, _, 6]
 *        5 > 3 → put 5          → [1, 2, 3, _, 5, 6]
 *        3 > 2 → put 3          → [1, 2, 3, 3, 5, 6]   (i moves)
 *        2 vs 2 → put nums2's 2 → [1, 2, 2, 3, 5, 6]   ✔ j done
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME              SPACE
 *   ───────────────────────────────  ────────────────  ──────
 *   1. copy nums2 in, then sort      O((m+n) log)      O(1)
 *   2. merge from the back  (best)   O(m + n)          O(1)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Copy + sort ->  simple, but ignores that both are sorted
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {

    vector<int> a = {1, 2, 3, 0, 0, 0}, b = {2, 5, 6};
    int m = 3;
    for (int i = 0; i < (int)b.size(); i++) a[m + i] = b[i];
    sort(a.begin(), a.end());
    for (int x : a) cout << x << " ";       // 1 2 2 3 5 6
    cout << endl;

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Merge from the back (BEST) ->  bigger end goes to slot k
│  ✔ Only nums2 leftovers need copying (nums1's are already in place)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

void merge(vector<int>& a, int m, const vector<int>& b, int n) {
    int i = m - 1, j = n - 1, k = m + n - 1;
    while (j >= 0) {
        if (i >= 0 && a[i] > b[j]) a[k--] = a[i--];
        else a[k--] = b[j--];
    }
}

int main() {

    vector<int> a = {1, 2, 3, 0, 0, 0};
    merge(a, 3, {2, 5, 6}, 3);
    for (int x : a) cout << x << " ";       // 1 2 2 3 5 6
    cout << endl;

    vector<int> c = {4, 5, 6, 0, 0, 0};
    merge(c, 3, {1, 2, 3}, 3);
    for (int x : c) cout << x << " ";       // 1 2 3 4 5 6
    cout << endl;

    return 0;
}
