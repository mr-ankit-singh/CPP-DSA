/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                    HOW TO IDENTIFY THE ARRAY TECHNIQUE                    ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Step 1: read the CONSTRAINTS first
 *  ────────────────────────────────────────────────────────────────────────────
 *   n            YOU MAY USE           SO THINK
 *   ───────────  ────────────────────  ─────────────────────────────────
 *   <= 20        O(2^n)                try all subsets / backtracking
 *   <= 1000      O(n²)                 double loop is OK
 *   <= 10^5      O(n log n)            sort, binary search, heap
 *   <= 10^7      O(n)                  hashing, prefix, two pointers,
 *                                      sliding window, Kadane
 *
 *  Step 2: write the BRUTE FORCE, then ask "what is repeated?"
 *  ────────────────────────────────────────────────────────────────────────────
 *   REPEATED WORK IN BRUTE FORCE           REMOVE IT WITH
 *   ─────────────────────────────────────  ──────────────────────────────
 *   searching for a value again and again  hash map / set   (O(1) look)
 *   adding the same range again and again  prefix sum       (O(1) range)
 *   recomputing a window from scratch      sliding window   (add/remove)
 *   checking all pairs in a SORTED array   two pointers
 *   trying every answer value 1..max       binary search on the answer
 *   restarting a sum that went negative    Kadane
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  KEYWORD → TECHNIQUE TABLE                                           ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   KEYWORD IN THE QUESTION            TECHNIQUE              FILE / FOLDER
 *   ─────────────────────────────────  ─────────────────────  ─────────────
 *   two numbers sum to target          hash map               07
 *   duplicate / appears twice          hash set               08
 *   anagram / same letters             count array [26]       09, 10
 *   longest consecutive run            hash set + start check 12
 *   product of all except self         prefix × suffix        11
 *   maximum subarray sum               Kadane                 13
 *   buy once, sell once                running minimum        14
 *   subarray sum = k (negatives ok)    prefix sum + hash map  15
 *   more than n/2 times                Boyer-Moore            16
 *   rotate by k in place               reversal               17
 *   next bigger arrangement            next permutation       18
 *   overlapping intervals              sort + merge           19
 *   matrix in place                    markers / transpose    20-22
 *   smallest missing positive          index as a hash        24
 *   pairs i<j with a[i] > a[j]         merge sort             26
 *   sorted array + pair / triplet      TWO POINTERS           folder
 *   longest / shortest subarray with   SLIDING WINDOW         folder
 *   a condition (all positive)
 *   sorted / "minimum possible max"    BINARY SEARCH          folder
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  DECISION FLOW                                                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *                      Array question
 *                            │
 *                 Is the array SORTED (or can I sort)?
 *               ┌──── YES ───┴─── NO ────┐
 *               ▼                        ▼
 *       pair / triplet?            need lookups of values?
 *       → two pointers             → HASH MAP / SET
 *       find a value / bound?            │
 *       → binary search            contiguous subarray?
 *                                 ┌── YES ─┴── NO ──┐
 *                                 ▼                 ▼
 *                     all positive + window?   counting / grouping
 *                     → sliding window         → hash map / sort
 *                     sum = k with negatives?
 *                     → prefix + hash map
 *                     max sum? → Kadane
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  COMMON MISTAKES                                                     ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ⚠ int overflow in sums / products → use long long
 *  ⚠ Sliding window on arrays WITH negatives → wrong (use prefix+hash)
 *  ⚠ Sorting when the question needs ORIGINAL indexes → store pairs
 *  ⚠ unique() without sort → only removes ADJACENT duplicates
 *  ⚠ Modifying the vector while iterating with a range-for
 *  ⚠ Off-by-one in prefix sums: pre has n+1 values, sum = pre[r+1]-pre[l]
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   4)  TEMPLATES  (below)                                                  ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   hash map lookup  →  frequency count  →  prefix + hash  →  Kadane
 */


/*
┌── Template ───────────────────────────────────────────────────────────────┐
│  PATTERN 1: hash map lookup ->  "have I seen the partner already?"
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <unordered_set>
using namespace std;

int main() {

    vector<int> a = {8, 3, 5, 1};
    int target = 6;
    unordered_set<int> seen;
    for (int x : a) {
        if (seen.count(target - x)) cout << target - x << "+" << x << endl;
        seen.insert(x);
    }
    // 5+1

    return 0;
}


/*
┌── Template ───────────────────────────────────────────────────────────────┐
│  PATTERN 2: frequency count ->  count array / map, then read it
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <unordered_map>
using namespace std;

int main() {

    vector<int> a = {3, 1, 3, 2, 3};
    unordered_map<int, int> f;
    for (int x : a) f[x]++;
    cout << "3 appears " << f[3] << " times" << endl;   // 3 appears 3 times

    return 0;
}


/*
┌── Template ───────────────────────────────────────────────────────────────┐
│  PATTERN 3: prefix sum + hash map ->  count subarrays with sum k
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <unordered_map>
using namespace std;

int main() {

    vector<int> a = {1, -1, 2, 1, -2, 3};
    int k = 2, sum = 0, ans = 0;
    unordered_map<int, int> seen = {{0, 1}};    // empty prefix
    for (int x : a) {
        sum += x;
        if (seen.count(sum - k)) ans += seen[sum - k];
        seen[sum]++;
    }
    cout << ans << endl;                    // 4

    return 0;
}


/*
┌── Template ───────────────────────────────────────────────────────────────┐
│  PATTERN 4: Kadane ->  extend or restart
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {

    vector<int> a = {5, -9, 6, -2, 3};
    int cur = 0, best = a[0];
    for (int x : a) {
        cur = max(x, cur + x);
        best = max(best, cur);
    }
    cout << best << endl;                   // 7

    return 0;
}
