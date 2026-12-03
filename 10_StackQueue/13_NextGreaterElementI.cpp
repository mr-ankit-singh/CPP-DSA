/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                       13.  ★ NEXT GREATER ELEMENT I                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Monotonic decreasing stack + hash map  Source : LeetCode 496
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ nums1 is a subset of nums2 (all values distinct). For each x in
 *    nums1, find the first element to the RIGHT of x in nums2 that is
 *    greater than x (-1 if none).
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        nums1 = [4, 1, 2],  nums2 = [1, 3, 4, 2]
 *
 *        in nums2:  1 → next greater 3
 *                   3 → 4
 *                   4 → none (-1)
 *                   2 → none (-1)
 *
 *        answer for nums1 [4, 1, 2]  →  [-1, 3, -1]
 *
 *  How to identify  (WHY MONOTONIC STACK?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "next greater element" — the textbook monotonic stack
 *  ✔ Brute   : for each x, scan to the right → O(n²)
 *  ✔ Reason  : walk nums2 once with a DECREASING stack. When a bigger
 *    value arrives, every smaller value on top has found its answer.
 *    Store the answers in a hash map value → next greater, then just
 *    look up each nums1 value.
 *
 *  Stack state step by step  (nums2 = [1, 3, 4, 2])
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        x   pop (top < x) → map[top] = x     stack after
 *        ─   ─────────────────────────────    ───────────
 *        1   -                                [1]
 *        3   pop 1 → map[1] = 3               [3]
 *        4   pop 3 → map[3] = 4               [4]
 *        2   -  (4 > 2)                       [4, 2]
 *        end 4 and 2 never popped → -1
 *
 *        map: {1:3, 3:4}   →  nums1 [4, 1, 2] → [-1, 3, -1] ✔
 *
 *  Approaches  (n = |nums1|, m = |nums2|)
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME        SPACE
 *   ───────────────────────────────  ──────────  ──────
 *   1. find x in nums2, scan right   O(n × m)    O(1)
 *   2. monotonic stack + map  (best) O(n + m)    O(m)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Brute force ->  locate x, then scan right for something bigger
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {

    vector<int> a = {4, 1, 2}, b = {1, 3, 4, 2};
    for (int x : a) {
        int j = 0, ans = -1;
        while (b[j] != x) j++;
        for (j++; j < (int)b.size(); j++)
            if (b[j] > x) { ans = b[j]; break; }
        cout << ans << " ";                 // -1 3 -1
    }
    cout << endl;

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Monotonic stack + map (BEST) ->  one pass over nums2
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <unordered_map>
using namespace std;

vector<int> nextGreater(const vector<int>& a, const vector<int>& b) {
    unordered_map<int, int> nxt;
    vector<int> st;                         // decreasing values
    for (int x : b) {
        while (!st.empty() && st.back() < x) {
            nxt[st.back()] = x;
            st.pop_back();
        }
        st.push_back(x);
    }
    vector<int> res;
    for (int x : a) res.push_back(nxt.count(x) ? nxt[x] : -1);
    return res;
}

int main() {

    for (int x : nextGreater({4, 1, 2}, {1, 3, 4, 2})) cout << x << " ";
    cout << endl;                           // -1 3 -1
    for (int x : nextGreater({2, 4}, {1, 2, 3, 4})) cout << x << " ";
    cout << endl;                           // 3 -1

    return 0;
}
