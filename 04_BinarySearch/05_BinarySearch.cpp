/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                            05.  BINARY SEARCH                             ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Classic                     Source : LeetCode 704
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Sorted array (ascending, unique). Return the index of target, or
 *    -1. Must be O(log n).
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        nums = [-1, 0, 3, 5, 9, 12],  target = 9   → 4
 *
 *        index :  0   1   2   3   4   5
 *        nums  : -1   0   3   5   9  12
 *                 lo      mid          hi     3 < 9 → lo = 3
 *                             lo  mid  hi     9 == 9 → found at 4 ✔
 *
 *  How to identify  (WHY BINARY SEARCH?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "sorted" + "O(log n)" + find a value
 *  ✔ Reason  : comparing with the middle tells which HALF can hold the
 *    target; the other half is thrown away → log2(n) steps.
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME        SPACE
 *   ───────────────────────────────  ──────────  ──────────
 *   1. linear scan                   O(n)        O(1)
 *   2. iterative binary search       O(log n)    O(1)
 *   3. recursive binary search       O(log n)    O(log n)
 *   4. STL lower_bound               O(log n)    O(1)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Linear scan ->  ignores the sorted order
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {

    vector<int> a = {-1, 0, 3, 5, 9, 12};
    int t = 9, ans = -1;
    for (int i = 0; i < (int)a.size(); i++) if (a[i] == t) { ans = i; break; }
    cout << ans << endl;                    // 4

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Iterative (BEST) ->  closed interval, mid = lo + (hi - lo) / 2
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int search(const vector<int>& a, int t) {
    int lo = 0, hi = a.size() - 1;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        if (a[mid] == t) return mid;
        if (a[mid] < t) lo = mid + 1;
        else hi = mid - 1;
    }
    return -1;
}

int main() {

    cout << search({-1, 0, 3, 5, 9, 12}, 9) << endl;    // 4
    cout << search({-1, 0, 3, 5, 9, 12}, 2) << endl;    // -1
    cout << search({5}, 5) << endl;                     // 0

    return 0;
}


/*
┌── Approach 3 ─────────────────────────────────────────────────────────────┐
│  Recursive ->  search the left or the right half
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int search(const vector<int>& a, int lo, int hi, int t) {
    if (lo > hi) return -1;
    int mid = lo + (hi - lo) / 2;
    if (a[mid] == t) return mid;
    if (a[mid] < t) return search(a, mid + 1, hi, t);
    return search(a, lo, mid - 1, t);
}

int main() {

    vector<int> a = {-1, 0, 3, 5, 9, 12};
    cout << search(a, 0, a.size() - 1, 9) << endl;      // 4

    return 0;
}


/*
┌── Approach 4 ─────────────────────────────────────────────────────────────┐
│  STL ->  lower_bound, then check the value
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {

    vector<int> a = {-1, 0, 3, 5, 9, 12};
    int t = 9;
    auto it = lower_bound(a.begin(), a.end(), t);
    cout << ((it != a.end() && *it == t) ? int(it - a.begin()) : -1)
         << endl;                           // 4

    return 0;
}
