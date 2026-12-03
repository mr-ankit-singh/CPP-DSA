/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                        24.  FIRST MISSING POSITIVE                        ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Index as a hash (cyclic sort) Source : LeetCode 41
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Unsorted array. Return the SMALLEST positive integer that is NOT
 *    in it. Must be O(n) time and O(1) extra space.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        [1, 2, 0]          → 3
 *        [3, 4, -1, 1]      → 2
 *        [7, 8, 9, 11, 12]  → 1
 *
 *  How to identify  (WHICH ARRAY TECHNIQUE?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal    : "smallest missing positive" + "O(1) space"
 *  ✔ Key fact  : the answer is ALWAYS in 1..n+1 (n numbers can fill at
 *    most 1..n)
 *  ✔ Technique : use the array itself as a hash set: put each value v
 *    (1 <= v <= n) at index v-1 by swapping (CYCLIC SORT). Then the
 *    first index i with a[i] != i+1 → answer i+1.
 *
 *        [3, 4, -1, 1]
 *
 *        i=0: 3 → swap with index 2  → [-1, 4, 3, 1]
 *             -1 out of range, move on
 *        i=1: 4 → swap with index 3  → [-1, 1, 3, 4]
 *             1 → swap with index 0  → [1, -1, 3, 4]
 *        i=2, i=3 already in place
 *
 *        index :  0   1   2   3
 *        value :  1  -1   3   4
 *                     ▲ a[1] != 2  → answer 2 ✔
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME          SPACE
 *   ───────────────────────────────  ────────────  ──────
 *   1. sort, then scan               O(n log n)    O(1)
 *   2. hash set, try 1, 2, 3, ...    O(n)          O(n)
 *   3. cyclic sort in place  (best)  O(n)          O(1)
 */


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Hash set ->  check 1, 2, 3, ... until one is missing
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <unordered_set>
using namespace std;

int firstMissing(const vector<int>& a) {
    unordered_set<int> s(a.begin(), a.end());
    int x = 1;
    while (s.count(x)) x++;
    return x;
}

int main() {

    cout << firstMissing({3, 4, -1, 1}) << endl;    // 2
    cout << firstMissing({1, 2, 0}) << endl;        // 3

    return 0;
}


/*
┌── Approach 3 ─────────────────────────────────────────────────────────────┐
│  Cyclic sort (BEST) ->  swap a[i] into index a[i]-1 while possible
│  ✔ Each swap puts one number in its final place → at most n swaps
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int firstMissing(vector<int> a) {
    int n = a.size();
    for (int i = 0; i < n; i++)
        while (a[i] >= 1 && a[i] <= n && a[a[i] - 1] != a[i])
            swap(a[i], a[a[i] - 1]);
    for (int i = 0; i < n; i++)
        if (a[i] != i + 1) return i + 1;
    return n + 1;
}

int main() {

    cout << firstMissing({1, 2, 0}) << endl;            // 3
    cout << firstMissing({3, 4, -1, 1}) << endl;        // 2
    cout << firstMissing({7, 8, 9, 11, 12}) << endl;    // 1
    cout << firstMissing({1, 1}) << endl;               // 2

    return 0;
}
