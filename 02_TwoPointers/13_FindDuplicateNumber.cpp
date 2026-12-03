/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                      13.  FIND THE DUPLICATE NUMBER                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Floyd on an array           Source : LeetCode 287
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ n + 1 numbers, each in 1..n → at least one value repeats. Find
 *    it WITHOUT changing the array and with O(1) extra space.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        [1, 3, 4, 2, 2]    → 2
 *        [3, 1, 3, 4, 2]    → 3
 *
 *  How to identify  (WHY TWO POINTERS?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : values in 1..n + "don't modify" + "O(1) space"
 *  ✔ Reason  : treat the array as a LINKED LIST: index i points to
 *    index a[i]. Two indexes point to the same place (the duplicate)
 *    → this creates a CYCLE, and the duplicate is the cycle's START.
 *    → Floyd slow / fast, exactly like file 12.
 *
 *        a = [1, 3, 4, 2, 2]
 *        index:  0 ──► 1 ──► 3 ──► 2 ──► 4
 *                                  ▲     │
 *                                  └─────┘   a[4] = 2 → back to 2
 *        cycle starts at 2 → duplicate = 2 ✔
 *
 *  ✔ Other O(1)-space idea: binary search on the VALUE with counting
 *    (how many numbers <= mid? more than mid → duplicate is <= mid)
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME          SPACE
 *   ───────────────────────────────  ────────────  ──────
 *   1. hash set                      O(n)          O(n)
 *   2. sort a copy                   O(n log n)    O(n)
 *   3. binary search on value        O(n log n)    O(1)
 *   4. Floyd cycle  (best)           O(n)          O(1)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Hash set ->  first value seen twice
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <unordered_set>
using namespace std;

int main() {

    vector<int> a = {3, 1, 3, 4, 2};
    unordered_set<int> seen;
    for (int x : a)
        if (!seen.insert(x).second) { cout << x << endl; break; }   // 3

    return 0;
}


/*
┌── Approach 3 ─────────────────────────────────────────────────────────────┐
│  Binary search on value ->  count(<= mid) > mid → answer in [lo, mid]
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int findDuplicate(const vector<int>& a) {
    int lo = 1, hi = a.size() - 1;
    while (lo < hi) {
        int mid = (lo + hi) / 2, cnt = 0;
        for (int x : a) if (x <= mid) cnt++;
        if (cnt > mid) hi = mid;            // too many small numbers
        else lo = mid + 1;
    }
    return lo;
}

int main() {

    cout << findDuplicate({1, 3, 4, 2, 2}) << endl;     // 2
    cout << findDuplicate({3, 1, 3, 4, 2}) << endl;     // 3

    return 0;
}


/*
┌── Approach 4 ─────────────────────────────────────────────────────────────┐
│  Floyd (BEST) ->  slow = a[slow], fast = a[a[fast]], then find start
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int findDuplicate(const vector<int>& a) {
    int slow = a[0], fast = a[a[0]];
    while (slow != fast) {                  // meet inside the cycle
        slow = a[slow];
        fast = a[a[fast]];
    }
    slow = 0;
    while (slow != fast) {                  // walk to the cycle start
        slow = a[slow];
        fast = a[fast];
    }
    return slow;
}

int main() {

    cout << findDuplicate({1, 3, 4, 2, 2}) << endl;     // 2
    cout << findDuplicate({3, 1, 3, 4, 2}) << endl;     // 3
    cout << findDuplicate({2, 2, 2, 2, 2}) << endl;     // 2

    return 0;
}
