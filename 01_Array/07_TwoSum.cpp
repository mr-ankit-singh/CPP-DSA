/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                               07.  TWO SUM                                ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Hash map lookup             Source : LeetCode 1
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Return the INDEXES of the two numbers that add up to target.
 *    Exactly one answer exists; don't use the same element twice.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        nums = [2, 7, 11, 15],  target = 9
 *
 *        index:   0    1    2     3
 *               ┌────┬────┬────┬────┐
 *               │ 2  │ 7  │ 11 │ 15 │       2 + 7 = 9  → [0, 1]
 *               └────┴────┴────┴────┘
 *                 ▲    ▲
 *
 *  How to identify  (WHICH ARRAY TECHNIQUE?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal    : "two numbers that add up to", array NOT sorted,
 *    need INDEXES
 *  ✔ Brute     : for every i, search j → O(n²). The repeated work is
 *    "search for target - a[i]".
 *  ✔ Technique : remember every value we passed in a HASH MAP
 *    (value → index). For a[i], ask: "is (target - a[i]) already in
 *    the map?" → O(1).
 *  ✔ Why not sort + two pointers? Sorting loses the original indexes
 *    (possible with pairs, but O(n log n)). If the array IS sorted →
 *    two pointers (02_TwoPointers/04).
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME          SPACE
 *   ───────────────────────────────  ────────────  ──────
 *   1. two loops                     O(n²)         O(1)
 *   2. sort pairs + two pointers     O(n log n)    O(n)
 *   3. one-pass hash map  (best)     O(n)          O(n)
 *
 *  Dry run of approach 3   (target = 9)
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *   i   a[i]   need = 9 - a[i]   in map?    map after
 *   ─   ────   ───────────────   ───────    ─────────────
 *   0    2           7           no         {2:0}
 *   1    7           2           YES (0)    → answer [0, 1] ✔
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Brute force ->  every pair (i, j)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

vector<int> twoSum(const vector<int>& a, int target) {
    for (int i = 0; i < (int)a.size(); i++)
        for (int j = i + 1; j < (int)a.size(); j++)
            if (a[i] + a[j] == target) return {i, j};
    return {};
}

int main() {

    auto r = twoSum({2, 7, 11, 15}, 9);
    cout << r[0] << " " << r[1] << endl;    // 0 1

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Sort {value, index} + two pointers ->  keeps original indexes
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

vector<int> twoSum(const vector<int>& a, int target) {
    vector<pair<int, int>> v;               // {value, index}
    for (int i = 0; i < (int)a.size(); i++) v.push_back({a[i], i});
    sort(v.begin(), v.end());
    int l = 0, r = v.size() - 1;
    while (l < r) {
        int s = v[l].first + v[r].first;
        if (s == target) return {min(v[l].second, v[r].second),
                                 max(v[l].second, v[r].second)};
        if (s < target) l++; else r--;
    }
    return {};
}

int main() {

    auto r = twoSum({3, 2, 4}, 6);
    cout << r[0] << " " << r[1] << endl;    // 1 2

    return 0;
}


/*
┌── Approach 3 ─────────────────────────────────────────────────────────────┐
│  One-pass hash map (BEST) ->  check partner first, then store self
│  ✔ Checking BEFORE storing avoids using the same element twice
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <unordered_map>
using namespace std;

vector<int> twoSum(const vector<int>& a, int target) {
    unordered_map<int, int> pos;
    for (int i = 0; i < (int)a.size(); i++) {
        auto it = pos.find(target - a[i]);
        if (it != pos.end()) return {it->second, i};
        pos[a[i]] = i;
    }
    return {};
}

int main() {

    auto r1 = twoSum({2, 7, 11, 15}, 9);
    auto r2 = twoSum({3, 3}, 6);
    cout << r1[0] << " " << r1[1] << endl;  // 0 1
    cout << r2[0] << " " << r2[1] << endl;  // 0 1

    return 0;
}
