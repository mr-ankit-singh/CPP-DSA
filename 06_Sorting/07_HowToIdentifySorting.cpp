/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                  07.  HOW TO IDENTIFY A SORTING PATTERN                   ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Signals  →  what to do
 *  ────────────────────────────────────────────────────────────────────────────
 *   SIGNAL IN THE QUESTION                       DO THIS
 *   ───────────────────────────────────────────  ──────────────────────
 *   order of input doesn't matter for answer     sort first, then scan
 *   pairs / closest values / differences         sort → neighbours
 *   duplicates, grouping                         sort → equal together
 *   two-sum style on unsorted data, O(1) space   sort + two pointers
 *   kth largest / smallest                       quickselect / heap
 *   "custom order", "form the largest number"    comparator
 *   values in a small range (0..1000, letters)   counting sort
 *   linear time required, integers               radix / bucket
 *   count pairs i < j with a condition on        merge sort counting
 *   values (inversions, reverse pairs)
 *   intervals                                    sort by start / end
 *   "minimum swaps / flips to sort"              cycle / simulation
 *
 *
 *  Before you sort, ask
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Do I lose information I need? (original INDEXES) → sort
 *    pairs {value, index} or sort an index array
 *  ✔ Do I need stability? → stable_sort
 *  ✔ Is n log n allowed? n = 10⁶ is fine; 10⁷+ → maybe counting
 *  ✔ Is the comparator a strict weak ordering (no <=)?
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   TEMPLATES                                                               ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   NEED                         CODE
 *   ───────────────────────────  ──────────────────────────────────
 *   sort with index              vector<pair<int,int>> p; p={v,i}
 *   descending                   sort(v.rbegin(), v.rend())
 *   custom                       sort(b, e, [](auto& a, auto& b){..})
 *   kth smallest (0-based)       nth_element(b, b + k, e); v[k]
 *   counting                     cnt[x]++, then write back
 *   merge-count skeleton         count pairs (i in L, j in R) BEFORE
 *                                merging; L and R are each sorted
 */


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Sort pairs {value, index} ->  keep the original positions
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {

    vector<int> v = {40, 10, 30, 20};
    vector<pair<int, int>> p;
    for (int i = 0; i < (int)v.size(); i++) p.push_back({v[i], i});
    sort(p.begin(), p.end());
    for (auto& [val, idx] : p) cout << val << "@" << idx << " ";
    cout << endl;                           // 10@1 20@3 30@2 40@0

    return 0;
}
