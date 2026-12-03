/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                                 15.  4SUM                                 ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Sort + fix two + two pointers Source : LeetCode 18
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Return all UNIQUE quadruplets with a + b + c + d = target
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        nums = [1, 0, -1, 0, -2, 2],  target = 0
 *        sorted: [-2, -1, 0, 0, 1, 2]
 *        Output: [-2,-1,1,2]  [-2,0,0,2]  [-1,0,0,1]
 *
 *  How to identify  (WHY TWO POINTERS?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "quadruplets", "unique", sum = target
 *  ✔ Reason  : same as 3Sum (file 09) with ONE more fixed loop:
 *        fix i, fix j, then two pointers for the last pair → O(n³)
 *    (better than O(n⁴) brute force)
 *  ✔ General k-Sum: fix (k-2) numbers, two pointers for the last 2
 *  ⚠ Sums can overflow int (values up to 10^9) → use long long
 *
 *        [-2, -1,  0,  0,  1,  2]
 *          i   j   l           r     -2-1+0+2 = -1 < 0 → l++
 *          i   j       l       r     -2-1+0+2 = -1 < 0 → l++
 *          i   j           l   r     -2-1+1+2 =  0 ✔ → [-2,-1,1,2]
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME      SPACE
 *   ───────────────────────────────  ────────  ──────────
 *   1. four loops + set              O(n⁴)     O(answers)
 *   2. sort + 2 loops + 2 pointers   O(n³)     O(1) extra
 */


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Sort + fix i, j + two pointers (BEST) ->  skip duplicates at every
│                                            level, long long sums
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

vector<vector<int>> fourSum(vector<int> a, int target) {
    sort(a.begin(), a.end());
    vector<vector<int>> res;
    int n = a.size();
    for (int i = 0; i < n - 3; i++) {
        if (i > 0 && a[i] == a[i - 1]) continue;
        for (int j = i + 1; j < n - 2; j++) {
            if (j > i + 1 && a[j] == a[j - 1]) continue;
            int l = j + 1, r = n - 1;
            while (l < r) {
                long long s = (long long)a[i] + a[j] + a[l] + a[r];
                if (s < target) l++;
                else if (s > target) r--;
                else {
                    res.push_back({a[i], a[j], a[l], a[r]});
                    while (l < r && a[l] == a[l + 1]) l++;
                    while (l < r && a[r] == a[r - 1]) r--;
                    l++; r--;
                }
            }
        }
    }
    return res;
}

int main() {

    for (auto& q : fourSum({1, 0, -1, 0, -2, 2}, 0)) {
        cout << "[";
        for (int x : q) cout << x << " ";
        cout << "] ";
    }
    cout << endl;               // [-2 -1 1 2 ] [-2 0 0 2 ] [-1 0 0 1 ]

    cout << fourSum({2, 2, 2, 2, 2}, 8).size() << endl;    // 1

    return 0;
}
