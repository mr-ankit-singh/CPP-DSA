/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                           18.  NEXT PERMUTATION                           ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Pivot + swap + reverse      Source : LeetCode 31
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Change the array into the NEXT bigger arrangement (dictionary
 *    order). If it is the biggest, make it the smallest. In place.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        [1, 2, 3] → [1, 3, 2]
 *        [3, 2, 1] → [1, 2, 3]      (wrap around)
 *        [1, 3, 5, 4, 2] → [1, 4, 2, 3, 5]
 *
 *  How to identify  (WHICH ARRAY TECHNIQUE?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal    : "next permutation", "next greater number with same
 *    digits"
 *  ✔ Technique : 3 steps
 *        1) from the RIGHT find the first i with a[i] < a[i+1] (PIVOT)
 *           everything right of i is decreasing (already the biggest)
 *        2) from the right find the first j with a[j] > a[i], swap
 *        3) reverse a[i+1 .. end]  (make the tail the smallest)
 *
 *        [1, 3, 5, 4, 2]
 *            ▲  └──┬──┘ decreasing tail
 *          pivot i = 1 (3 < 5)
 *
 *        step 2: rightmost bigger than 3 → 4   swap → [1, 4, 5, 3, 2]
 *        step 3: reverse tail [5,3,2] → [2,3,5]     → [1, 4, 2, 3, 5] ✔
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME          SPACE
 *   ───────────────────────────────  ────────────  ──────
 *   1. list all permutations, find   O(n! × n)     O(n!)
 *      the one after the current
 *   2. pivot + swap + reverse        O(n)          O(1)
 *   3. STL next_permutation          O(n)          O(1)
 */


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Pivot + swap + reverse (BEST) ->  the 3 steps above
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

void nextPerm(vector<int>& a) {
    int n = a.size(), i = n - 2;
    while (i >= 0 && a[i] >= a[i + 1]) i--;         // 1) pivot
    if (i >= 0) {
        int j = n - 1;
        while (a[j] <= a[i]) j--;                   // 2) next bigger
        swap(a[i], a[j]);
    }
    reverse(a.begin() + i + 1, a.end());            // 3) smallest tail
}

void show(const vector<int>& a) {
    for (int x : a) cout << x << " ";
    cout << endl;
}

int main() {

    vector<int> a = {1, 3, 5, 4, 2};
    nextPerm(a); show(a);                   // 1 4 2 3 5

    vector<int> b = {3, 2, 1};
    nextPerm(b); show(b);                   // 1 2 3

    vector<int> c = {1, 1, 5};
    nextPerm(c); show(c);                   // 1 5 1

    return 0;
}


/*
┌── Approach 3 ─────────────────────────────────────────────────────────────┐
│  STL ->  next_permutation(b, e) returns false when it wraps around
│  ✔ Also lists ALL permutations in order when the start is sorted
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {

    vector<int> a = {1, 2, 3};
    do {
        for (int x : a) cout << x;
        cout << " ";
    } while (next_permutation(a.begin(), a.end()));
    cout << endl;                           // 123 132 213 231 312 321

    return 0;
}
