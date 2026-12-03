/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║             14.  SUBARRAYS WITH EXACTLY K DIFFERENT INTEGERS              ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : atMost(k) - atMost(k-1)     Source : LeetCode 992
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ COUNT the subarrays that contain EXACTLY k distinct integers
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        a = [1, 2, 1, 2, 3],  k = 2
 *
 *        [1,2] [2,1] [1,2] [2,3] [1,2,1] [2,1,2] [1,2,1,2]   → 7
 *
 *  How to identify  (WHY SLIDING WINDOW?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "count subarrays" + "exactly k"
 *  ✔ Problem : "exactly k" is NOT monotonic (adding an element can
 *    move a window from 2 → 3 distinct, removing can go 2 → 1), so one
 *    window can't count it directly.
 *  ✔ Trick   : "at most k" IS monotonic and easy to count:
 *        for each r, the valid windows ending at r are [l..r],
 *        [l+1..r], ..., [r..r]  → (r - l + 1) windows
 *    exactly(k) = atMost(k) - atMost(k - 1)
 *
 *        atMost(2) of [1,2,1,2,3]:
 *
 *        r   window (valid)   r-l+1   total
 *        ─   ──────────────   ─────   ─────
 *        0   [1]              1       1
 *        1   [1 2]            2       3
 *        2   [1 2 1]          3       6
 *        3   [1 2 1 2]        4       10
 *        4   [2 3]            2       12
 *
 *        atMost(1) = 5  (each single element)
 *        exactly(2) = 12 - 5 = 7 ✔
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME      SPACE
 *   ───────────────────────────────  ────────  ──────
 *   1. every subarray + set          O(n²)     O(n)
 *   2. atMost(k) - atMost(k-1)       O(n)      O(n)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Brute force ->  every start, extend, count when distinct == k
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <unordered_set>
using namespace std;

int main() {

    vector<int> a = {1, 2, 1, 2, 3};
    int k = 2, count = 0;
    for (int i = 0; i < (int)a.size(); i++) {
        unordered_set<int> s;
        for (int j = i; j < (int)a.size(); j++) {
            s.insert(a[j]);
            if ((int)s.size() == k) count++;
            if ((int)s.size() > k) break;
        }
    }
    cout << count << endl;                  // 7

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  atMost trick (BEST) ->  exactly(k) = atMost(k) - atMost(k-1)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <unordered_map>
using namespace std;

long long atMost(const vector<int>& a, int k) {
    unordered_map<int, int> cnt;
    int l = 0;
    long long total = 0;
    for (int r = 0; r < (int)a.size(); r++) {
        if (cnt[a[r]]++ == 0) k--;          // new distinct value
        while (k < 0) {
            if (--cnt[a[l]] == 0) k++;
            l++;
        }
        total += r - l + 1;                 // windows ending at r
    }
    return total;
}

long long exactlyK(const vector<int>& a, int k) {
    return atMost(a, k) - atMost(a, k - 1);
}

int main() {

    cout << exactlyK({1, 2, 1, 2, 3}, 2) << endl;   // 7
    cout << exactlyK({1, 2, 1, 3, 4}, 3) << endl;   // 3

    return 0;
}
