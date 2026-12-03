/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                        15.  SUBARRAY SUM EQUALS K                         ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Prefix sum + hash map       Source : LeetCode 560
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Count the contiguous subarrays whose sum is exactly k.
 *    Values can be NEGATIVE.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        a = [1, 2, 3],  k = 3
 *
 *        [1, 2] = 3  ✔        [3] = 3  ✔        → Output : 2
 *
 *  How to identify  (WHICH ARRAY TECHNIQUE?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal    : "subarray sum = k", NEGATIVES allowed, "count"
 *  ✔ Why not sliding window? With negatives, adding an element can
 *    make the sum smaller → the window can't decide to grow or shrink
 *  ✔ Technique : sum(l..r) = pre[r] - pre[l-1] = k
 *                ⇔ pre[l-1] = pre[r] - k
 *    While walking, keep a HASH MAP of how many times each prefix sum
 *    appeared. At each r, add count[pre[r] - k] to the answer.
 *  ✔ Start the map with {0: 1}: the empty prefix (subarray from 0)
 *
 *        a       :      1    2    3
 *        prefix  :  0   1    3    6
 *
 *        r   prefix   need = prefix - 3   count[need]   ans   map after
 *        ─   ──────   ─────────────────   ───────────   ───   ─────────────
 *        0     1            -2                 0          0   {0:1,1:1}
 *        1     3             0                 1          1   +{3:1}
 *        2     6             3                 1          2   +{6:1}  ✔
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME      SPACE
 *   ───────────────────────────────  ────────  ──────
 *   1. all subarrays, running sum    O(n²)     O(1)
 *   2. prefix sum + hash map         O(n)      O(n)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Brute force ->  fix start, extend end, count sum == k
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {

    vector<int> a = {1, 2, 3};
    int k = 3, count = 0;
    for (int i = 0; i < (int)a.size(); i++) {
        int sum = 0;
        for (int j = i; j < (int)a.size(); j++) {
            sum += a[j];
            if (sum == k) count++;
        }
    }
    cout << count << endl;                  // 2

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Prefix sum + hash map (BEST) ->  ans += seen[sum - k]; seen[sum]++
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <unordered_map>
using namespace std;

int subarraySum(const vector<int>& a, int k) {
    unordered_map<long long, int> seen = {{0, 1}};
    long long sum = 0;
    int ans = 0;
    for (int x : a) {
        sum += x;
        auto it = seen.find(sum - k);
        if (it != seen.end()) ans += it->second;
        seen[sum]++;
    }
    return ans;
}

int main() {

    cout << subarraySum({1, 2, 3}, 3) << endl;          // 2
    cout << subarraySum({1, 1, 1}, 2) << endl;          // 2
    cout << subarraySum({3, 4, -7, 3, 1, 3}, 7) << endl;    // 3

    return 0;
}
