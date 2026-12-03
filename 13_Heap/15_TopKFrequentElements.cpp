/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                       15.  TOP K FREQUENT ELEMENTS                        ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Top-K + hash map            Source : LeetCode 347
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Return the k numbers that appear MOST often (any order)
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        Input  : nums = [1, 1, 1, 2, 2, 3],  k = 2
 *        Output : [1, 2]          (1 → 3 times, 2 → 2 times)
 *
 *  How to identify  (WHY HEAP?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal : "k most frequent" → the word K + a ranking
 *  ✔ Reason : Step 1 count with a map. Step 2 is now "top k by
 *    frequency" = same as file 14, but on {freq, number} pairs. A MIN-heap
 *    of size k keeps the k most frequent and kicks out the least
 *    frequent one.
 *  ✔ Which heap? k MOST → kick out the least → MIN-heap of pairs
 *  ✔ Put frequency in .first so the pair compares by frequency
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME              SPACE
 *   ───────────────────────────────  ────────────────  ──────
 *   1. map + sort all pairs          O(N log N)        O(N)
 *   2. map + min-heap of size k      O(N log k)        O(N)
 *   3. map + bucket sort (no heap)   O(N)              O(N)
 *
 *  Dry run of approach 2  (k = 2)
 *  ────────────────────────────────────────────────────────────────────────────
 *   count : {1:3, 2:2, 3:1}
 *
 *   pair {freq,num}   heap (min first)          pop
 *   ───────────────   ───────────────────────   ─────
 *   {3,1}             [{3,1}]
 *   {2,2}             [{2,2}, {3,1}]
 *   {1,3}             [{1,3}, {2,2}, {3,1}]     {1,3}
 *   answer → 2, 1  ✔
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  map + sort ->  count, move to vector of {freq, num}, sort desc
│  ✔ Time O(N log N)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <unordered_map>
#include <algorithm>
#include <functional>
using namespace std;

vector<int> topK(const vector<int>& nums, int k) {
    unordered_map<int, int> cnt;
    for (int x : nums) cnt[x]++;
    vector<pair<int, int>> v;               // {freq, num}
    for (auto [num, f] : cnt) v.push_back({f, num});
    sort(v.begin(), v.end(), greater<pair<int, int>>());
    vector<int> res;
    for (int i = 0; i < k; i++) res.push_back(v[i].second);
    return res;
}

int main() {

    for (int x : topK({1, 1, 1, 2, 2, 3}, 2)) cout << x << " ";
    cout << endl;                           // 1 2

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  map + min-heap of size k (BEST heap answer) ->  heap of {freq, num}
│  ✔ Time O(N log k), Space O(N) for the map
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <queue>
#include <unordered_map>
#include <functional>
using namespace std;

vector<int> topK(const vector<int>& nums, int k) {
    unordered_map<int, int> cnt;
    for (int x : nums) cnt[x]++;

    using P = pair<int, int>;               // {freq, num}
    priority_queue<P, vector<P>, greater<P>> pq;
    for (auto [num, f] : cnt) {
        pq.push({f, num});
        if ((int)pq.size() > k) pq.pop();   // drop least frequent
    }

    vector<int> res;
    while (!pq.empty()) {
        res.push_back(pq.top().second);
        pq.pop();
    }
    return res;                             // least → most frequent
}

int main() {

    for (int x : topK({1, 1, 1, 2, 2, 3}, 2)) cout << x << " ";
    cout << endl;                           // 2 1

    // most searched words → ids
    for (int x : topK({4, 4, 7, 7, 7, 9, 4, 4, 1}, 2)) cout << x << " ";
    cout << endl;                           // 7 4

    return 0;
}


/*
┌── Approach 3 ─────────────────────────────────────────────────────────────┐
│  Bucket sort (when NOT to use heap) ->  bucket[freq] = list of nums
│  ✔ Frequency is at most N, so use it as an index → O(N)
│  ✔ Heap is still the general answer (works for any "score")
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <unordered_map>
using namespace std;

vector<int> topK(const vector<int>& nums, int k) {
    unordered_map<int, int> cnt;
    for (int x : nums) cnt[x]++;
    vector<vector<int>> bucket(nums.size() + 1);
    for (auto [num, f] : cnt) bucket[f].push_back(num);

    vector<int> res;
    for (int f = nums.size(); f >= 1 && (int)res.size() < k; f--)
        for (int num : bucket[f])
            if ((int)res.size() < k) res.push_back(num);
    return res;
}

int main() {

    for (int x : topK({1, 1, 1, 2, 2, 3}, 2)) cout << x << " ";
    cout << endl;                           // 1 2

    return 0;
}
