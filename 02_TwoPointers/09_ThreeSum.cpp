/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                                 09.  3SUM                                 ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Sort + fix one + two pointers Source : LeetCode 15
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Return all UNIQUE triplets [a, b, c] with a + b + c = 0
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        [-1, 0, 1, 2, -1, -4]
 *        sorted: [-4, -1, -1, 0, 1, 2]
 *        Output: [[-1, -1, 2], [-1, 0, 1]]
 *
 *  How to identify  (WHY TWO POINTERS?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "triplets", "sum to 0 / target", "unique"
 *  ✔ Reason  : brute force is O(n³). SORT first. Fix the first number
 *    a[i]; now we need a PAIR in the rest with sum = -a[i] → that is
 *    Two Sum II (file 04) → two pointers. Total O(n²).
 *  ✔ Sorting also makes skipping DUPLICATES easy (equal values are
 *    neighbours)
 *
 *        i fixed at -1 (index 1):  need pair sum = +1
 *
 *        [-4, -1, -1,  0,  1,  2]
 *              i    l           r     -1 + 2 = 1 ✔ → [-1,-1,2]
 *              i        l   r         0 + 1  = 1 ✔ → [-1, 0,1]
 *
 *        i at index 2 is -1 again → SKIP (duplicate)
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME      SPACE
 *   ───────────────────────────────  ────────  ──────────────
 *   1. three loops + set             O(n³)     O(answers)
 *   2. fix i + hash set              O(n²)     O(n)
 *   3. sort + fix i + two pointers   O(n²)     O(1) extra
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Brute force ->  all triplets of the sorted array, set removes dups
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <set>
#include <algorithm>
using namespace std;

int main() {

    vector<int> a = {-1, 0, 1, 2, -1, -4};
    sort(a.begin(), a.end());
    set<vector<int>> res;
    int n = a.size();
    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++)
            for (int k = j + 1; k < n; k++)
                if (a[i] + a[j] + a[k] == 0) res.insert({a[i], a[j], a[k]});
    for (auto& t : res)
        cout << "[" << t[0] << "," << t[1] << "," << t[2] << "] ";
    cout << endl;                           // [-1,-1,2] [-1,0,1]

    return 0;
}


/*
┌── Approach 3 ─────────────────────────────────────────────────────────────┐
│  Sort + two pointers (BEST) ->  skip duplicate i, l and r
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

vector<vector<int>> threeSum(vector<int> a) {
    sort(a.begin(), a.end());
    vector<vector<int>> res;
    int n = a.size();
    for (int i = 0; i < n - 2; i++) {
        if (i > 0 && a[i] == a[i - 1]) continue;    // same first number
        if (a[i] > 0) break;                        // all positive now
        int l = i + 1, r = n - 1;
        while (l < r) {
            int s = a[i] + a[l] + a[r];
            if (s < 0) l++;
            else if (s > 0) r--;
            else {
                res.push_back({a[i], a[l], a[r]});
                while (l < r && a[l] == a[l + 1]) l++;  // skip dups
                while (l < r && a[r] == a[r - 1]) r--;
                l++; r--;
            }
        }
    }
    return res;
}

int main() {

    for (auto& t : threeSum({-1, 0, 1, 2, -1, -4}))
        cout << "[" << t[0] << "," << t[1] << "," << t[2] << "] ";
    cout << endl;                           // [-1,-1,2] [-1,0,1]

    cout << threeSum({0, 0, 0, 0}).size() << endl;     // 1
    cout << threeSum({0, 1, 1}).size() << endl;        // 0

    return 0;
}
