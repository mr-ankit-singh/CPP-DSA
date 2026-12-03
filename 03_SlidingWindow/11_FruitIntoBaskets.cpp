/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                          11.  FRUIT INTO BASKETS                          ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Variable window, ≤ 2 types  Source : LeetCode 904
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ fruits[i] = type of tree i in a row. You have 2 baskets, each
 *    holds ONE type (unlimited amount). Start anywhere, pick one fruit
 *    from every tree moving right, stop when a 3rd type appears.
 *    Return the max fruits you can pick.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        fruits = [1, 2, 3, 2, 2]
 *
 *        1 [2 3 2 2]      types {2, 3} → 4 fruits
 *        Output : 4
 *
 *  How to identify  (WHY SLIDING WINDOW?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : story problem that means "longest subarray with at most
 *    2 distinct values"
 *  ✔ Reason  : distinct count only grows with window size → variable
 *    window, hash map of counts; shrink while map.size() > 2.
 *  ✔ Lesson  : always translate the story into "window + rule"
 *
 *        r  fruit  counts          size>2?  action        best
 *        ─  ─────  ──────────────  ───────  ────────────  ────
 *        0  1      {1:1}           no                     1
 *        1  2      {1:1, 2:1}      no                     2
 *        2  3      {1:1,2:1,3:1}   YES      drop 1        2
 *        3  2      {2:2, 3:1}      no                     3
 *        4  2      {2:3, 3:1}      no                     4 ✔
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME      SPACE
 *   ───────────────────────────────  ────────  ──────
 *   1. every start, extend           O(n²)     O(1)
 *   2. sliding window + map  (best)  O(n)      O(1)  (at most 3 keys)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Brute force ->  from each start, extend while ≤ 2 types
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <set>
#include <algorithm>
using namespace std;

int main() {

    vector<int> f = {1, 2, 3, 2, 2};
    int best = 0;
    for (int i = 0; i < (int)f.size(); i++) {
        set<int> types;
        for (int j = i; j < (int)f.size(); j++) {
            types.insert(f[j]);
            if (types.size() > 2) break;
            best = max(best, j - i + 1);
        }
    }
    cout << best << endl;                   // 4

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Sliding window (BEST) ->  map of counts, shrink while > 2 types
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <unordered_map>
#include <algorithm>
using namespace std;

int totalFruit(const vector<int>& f) {
    unordered_map<int, int> cnt;
    int l = 0, best = 0;
    for (int r = 0; r < (int)f.size(); r++) {
        cnt[f[r]]++;
        while (cnt.size() > 2) {
            if (--cnt[f[l]] == 0) cnt.erase(f[l]);
            l++;
        }
        best = max(best, r - l + 1);
    }
    return best;
}

int main() {

    cout << totalFruit({1, 2, 1}) << endl;                      // 3
    cout << totalFruit({1, 2, 3, 2, 2}) << endl;                // 4
    cout << totalFruit({3, 3, 3, 1, 2, 1, 1, 2, 3, 3, 4}) << endl;  // 5

    return 0;
}
