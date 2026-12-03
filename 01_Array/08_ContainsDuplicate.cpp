/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                          08.  CONTAINS DUPLICATE                          ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Hash set                    Source : LeetCode 217
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Return true if any value appears at least TWICE
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        [1, 2, 3, 1]   → true        (1 twice)
 *        [1, 2, 3, 4]   → false
 *
 *  How to identify  (WHICH ARRAY TECHNIQUE?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal    : "duplicate", "appears twice", "seen before"
 *  ✔ Technique : walk once, keep a HASH SET of seen values. Already in
 *    the set → duplicate. (Or sort: duplicates become NEIGHBOURS.)
 *
 *        hash set while walking [1, 2, 3, 1]:
 *
 *        1 → {1}        2 → {1,2}       3 → {1,2,3}
 *        1 → already in set → true ✔
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME          SPACE
 *   ───────────────────────────────  ────────────  ──────
 *   1. two loops                     O(n²)         O(1)
 *   2. sort, compare neighbours      O(n log n)    O(1)
 *   3. hash set  (best)              O(n)          O(n)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Brute force ->  compare every pair
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

bool hasDup(const vector<int>& a) {
    for (int i = 0; i < (int)a.size(); i++)
        for (int j = i + 1; j < (int)a.size(); j++)
            if (a[i] == a[j]) return true;
    return false;
}

int main() {

    cout << boolalpha << hasDup({1, 2, 3, 1}) << " "
         << hasDup({1, 2, 3, 4}) << endl;   // true false

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Sort ->  equal values end up next to each other
│  ✔ O(1) extra space (if we may change the array)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

bool hasDup(vector<int> a) {
    sort(a.begin(), a.end());
    for (int i = 1; i < (int)a.size(); i++)
        if (a[i] == a[i - 1]) return true;
    return false;
}

int main() {

    cout << boolalpha << hasDup({1, 2, 3, 1}) << " "
         << hasDup({1, 2, 3, 4}) << endl;   // true false

    return 0;
}


/*
┌── Approach 3 ─────────────────────────────────────────────────────────────┐
│  Hash set (BEST) ->  insert().second is false if already present
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <unordered_set>
using namespace std;

bool hasDup(const vector<int>& a) {
    unordered_set<int> seen;
    for (int x : a)
        if (!seen.insert(x).second) return true;    // already there
    return false;
}

int main() {

    cout << boolalpha << hasDup({1, 2, 3, 1}) << " "
         << hasDup({1, 2, 3, 4}) << endl;   // true false

    return 0;
}
