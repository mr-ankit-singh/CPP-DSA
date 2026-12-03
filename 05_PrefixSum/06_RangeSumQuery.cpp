/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                    06.  RANGE SUM QUERY  —  IMMUTABLE                     ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : 1D prefix sum  Source : LeetCode 303
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Array given once, then MANY queries sumRange(l, r) (inclusive)
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        nums = [-2, 0, 3, -5, 2, -1]
 *        sumRange(0, 2) → 1      sumRange(2, 5) → -1     sumRange(0, 5) → -3
 *
 *  How to identify  (WHY PREFIX?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "many range sum queries", array never changes
 *  ✔ Reason  : looping per query = O(n) each. Build P once (O(n)),
 *    then every query is one subtraction.
 *
 *        nums  =     -2   0   3  -5   2  -1
 *        P     =   0  -2  -2   1  -4  -2  -3
 *
 *        sumRange(2, 5) = P[6] - P[2] = -3 - (-2) = -1 ✔
 *
 *  Approaches  (q queries)
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         BUILD   QUERY   TOTAL
 *   ───────────────────────────────  ──────  ──────  ──────────
 *   1. loop each query               O(1)    O(n)    O(n × q)
 *   2. prefix sum  (best)            O(n)    O(1)    O(n + q)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Loop per query
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

class NumArray {
    vector<int> a;
public:
    NumArray(const vector<int>& nums) : a(nums) {}
    int sumRange(int l, int r) {
        int s = 0;
        for (int i = l; i <= r; i++) s += a[i];
        return s;
    }
};

int main() {

    NumArray na({-2, 0, 3, -5, 2, -1});
    cout << na.sumRange(0, 2) << " " << na.sumRange(2, 5) << " "
         << na.sumRange(0, 5) << endl;      // 1 -1 -3

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Prefix sum (BEST) ->  O(1) per query
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

class NumArray {
    vector<long long> P;
public:
    NumArray(const vector<int>& nums) : P(nums.size() + 1, 0) {
        for (int i = 0; i < (int)nums.size(); i++) P[i + 1] = P[i] + nums[i];
    }
    long long sumRange(int l, int r) { return P[r + 1] - P[l]; }
};

int main() {

    NumArray na({-2, 0, 3, -5, 2, -1});
    cout << na.sumRange(0, 2) << " " << na.sumRange(2, 5) << " "
         << na.sumRange(0, 5) << endl;      // 1 -1 -3

    return 0;
}
