/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                   19.  KTH LARGEST ELEMENT IN A STREAM                    ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Top-K on a stream           Source : LeetCode 703
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Design a class: KthLargest(k, nums). Every add(val) adds a number
 *    and returns the CURRENT kth largest number.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        KthLargest(3, [4, 5, 8, 2])
 *        add(3) → 4      add(5) → 5      add(10) → 5
 *        add(9) → 8      add(4) → 8
 *
 *  How to identify  (WHY HEAP?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal : "stream" + "kth largest after each add"
 *  ✔ Reason : numbers keep arriving. Sorting after every add costs
 *    O(N log N) EACH time. A MIN-heap of size k keeps the k biggest;
 *    its top is the answer in O(1), and each add is O(log k).
 *  ✔ Which heap? k LARGEST → MIN-heap of size k
 *  ✔ Real-world: live leaderboard "who is 3rd right now?"
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME per add      SPACE
 *   ───────────────────────────────  ────────────────  ──────
 *   1. keep all, sort on each add    O(N log N)        O(N)
 *   2. min-heap of size k  (best)    O(log k)          O(k)
 *
 *  Dry run of approach 2  (k = 3)
 *  ────────────────────────────────────────────────────────────────────────────
 *   start [4, 5, 8, 2] → heap keeps 3 biggest → [4, 5, 8]
 *
 *   add    heap after (min first)     answer = top
 *   ────   ───────────────────────    ────────────
 *     3    [4, 5, 8]   (3 popped)     4
 *     5    [5, 5, 8]   (4 popped)     5
 *    10    [5, 8, 10]  (5 popped)     5
 *     9    [8, 9, 10]  (5 popped)     8
 *     4    [8, 9, 10]  (4 popped)     8
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Brute force ->  keep a vector, sort after every add
│  ✔ Time O(N log N) per add
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
#include <functional>
using namespace std;

class KthLargest {
    int k;
    vector<int> all;
public:
    KthLargest(int k, const vector<int>& nums) : k(k), all(nums) {}
    int add(int val) {
        all.push_back(val);
        sort(all.begin(), all.end(), greater<int>());
        return all[k - 1];
    }
};

int main() {

    KthLargest obj(3, {4, 5, 8, 2});
    for (int v : {3, 5, 10, 9, 4}) cout << obj.add(v) << " ";
    cout << endl;                           // 4 5 5 8 8

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Min-heap of size k (BEST) ->  push, pop if size > k, return top
│  ✔ Time O(log k) per add, Space O(k)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <queue>
#include <functional>
using namespace std;

class KthLargest {
    int k;
    priority_queue<int, vector<int>, greater<int>> pq;
public:
    KthLargest(int k, const vector<int>& nums) : k(k) {
        for (int x : nums) add(x);
    }
    int add(int val) {
        pq.push(val);
        if ((int)pq.size() > k) pq.pop();
        return pq.top();
    }
};

int main() {

    KthLargest obj(3, {4, 5, 8, 2});
    for (int v : {3, 5, 10, 9, 4}) cout << obj.add(v) << " ";
    cout << endl;                           // 4 5 5 8 8

    // live game scores: who is in 2nd place?
    KthLargest board(2, {});
    for (int s : {50, 80, 65, 90}) cout << board.add(s) << " ";
    cout << endl;                           // 50 50 65 80

    return 0;
}
