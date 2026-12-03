/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                         12.  RELATIVE SORT ARRAY                          ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : rank map comparator / counting sort  Source : LC 1122
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Sort arr1 so that items appearing in arr2 come first, in arr2's
 *    order. Items not in arr2 go at the end in ascending order.
 *    (arr2 is distinct, every arr2 item is in arr1, values <= 1000)
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        arr1 = [2,3,1,3,2,4,6,7,9,2,19]
 *        arr2 = [2,1,4,3,9,6]
 *        → [2,2,2,1,4,3,3,9,6,7,19]
 *
 *  How to identify  (WHY RANK / COUNTING?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "sort by a GIVEN order"
 *  ✔ Way 1: rank[v] = position of v in arr2 (others: 1000 + v so they
 *    come after, in ascending order). Sort by rank.
 *
 *        value : 2  1  4  3  9  6  |  7      19
 *        rank  : 0  1  2  3  4  5  |  1007   1019
 *
 *  ✔ Way 2 (values small): count[v] for arr1. Output arr2's values
 *    with their counts, then the rest from 0 to 1000.
 *
 *        count: 1:1 2:3 3:2 4:1 6:1 7:1 9:1 19:1
 *        arr2 order: 2 2 2 | 1 | 4 | 3 3 | 9 | 6   then 7 19
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME                SPACE
 *   ───────────────────────────────  ──────────────────  ──────
 *   1. rank map + sort               O(n log n)          O(m)
 *   2. counting sort                 O(n + m + 1000)     O(1000)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Rank map + comparator
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <unordered_map>
#include <algorithm>
using namespace std;

vector<int> relativeSortArray(vector<int> a1, const vector<int>& a2) {
    unordered_map<int, int> rank;
    for (int i = 0; i < (int)a2.size(); i++) rank[a2[i]] = i;
    auto key = [&](int v) { return rank.count(v) ? rank[v] : 1000 + v; };
    sort(a1.begin(), a1.end(), [&](int x, int y) { return key(x) < key(y); });
    return a1;
}

int main() {

    for (int x : relativeSortArray({2, 3, 1, 3, 2, 4, 6, 7, 9, 2, 19},
                                   {2, 1, 4, 3, 9, 6}))
        cout << x << " ";
    cout << endl;                           // 2 2 2 1 4 3 3 9 6 7 19

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Counting sort (BEST for small values)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

vector<int> relativeSortArray(const vector<int>& a1, const vector<int>& a2) {
    vector<int> cnt(1001, 0), res;
    for (int x : a1) cnt[x]++;
    for (int v : a2)
        while (cnt[v]-- > 0) res.push_back(v);
    for (int v = 0; v <= 1000; v++)
        while (cnt[v]-- > 0) res.push_back(v);  // arr2 values are now -1
    return res;
}

int main() {

    for (int x : relativeSortArray({2, 3, 1, 3, 2, 4, 6, 7, 9, 2, 19},
                                   {2, 1, 4, 3, 9, 6}))
        cout << x << " ";
    cout << endl;                           // 2 2 2 1 4 3 3 9 6 7 19

    return 0;
}
