/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                      19.  ★ SUM OF SUBARRAY MINIMUMS                      ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Contribution (prev / next smaller)  Source : LeetCode 907
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Return the sum of min(subarray) over ALL contiguous subarrays
 *    (mod 1e9+7)
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        arr = [3, 1, 2, 4]
 *
 *        subarrays and their minimums:
 *        [3]=3 [1]=1 [2]=2 [4]=4
 *        [3,1]=1 [1,2]=1 [2,4]=2
 *        [3,1,2]=1 [1,2,4]=1
 *        [3,1,2,4]=1
 *        sum = 3+1+2+4 + 1+1+2 + 1+1 + 1 = 17
 *
 *  How to identify  (WHY MONOTONIC STACK?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "sum / count over ALL subarrays of min (or max)"
 *  ✔ Brute   : n² subarrays → O(n²) at least
 *  ✔ Flip the question (CONTRIBUTION technique): instead of "for each
 *    subarray, what is its min?", ask "for each element, in HOW MANY
 *    subarrays is it the minimum?"
 *        left  = how many choices for the start  = i - prevSmaller(i)
 *        right = how many choices for the end    = nextSmaller(i) - i
 *        contribution(i) = arr[i] × left × right
 *
 *        arr = [3, 1, 2, 4]
 *
 *        i  val  prev smaller  next smaller  left  right  contribution
 *        ─  ───  ────────────  ────────────  ────  ─────  ────────────
 *        0   3       -1            1           1     1    3×1×1 = 3
 *        1   1       -1            4           2     3    1×2×3 = 6
 *        2   2        1            4           1     2    2×1×2 = 4
 *        3   4        2            4           1     1    4×1×1 = 4
 *                                                         total = 17 ✔
 *
 *        element 1 is the min of: [1] [3,1] [1,2] [3,1,2] [1,2,4]
 *        [3,1,2,4]  → 2 starts × 3 ends = 6 subarrays ✔
 *
 *  ⚠ DUPLICATES: if two equal values could both be "the minimum", the
 *    subarray is counted twice. Fix: strict < on one side, <= on the
 *    other (prev: pop while >= ... next: pop while > ...)
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME      SPACE
 *   ───────────────────────────────  ────────  ──────
 *   1. every subarray, running min   O(n²)     O(1)
 *   2. contribution with prev / next O(n)      O(n)
 *      smaller (monotonic stack)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Brute force ->  fix start, extend end, keep the running min
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {

    vector<int> a = {3, 1, 2, 4};
    long long sum = 0;
    for (int i = 0; i < (int)a.size(); i++) {
        int mn = a[i];
        for (int j = i; j < (int)a.size(); j++) {
            mn = min(mn, a[j]);
            sum += mn;
        }
    }
    cout << sum << endl;                    // 17

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Contribution (BEST) ->  a[i] × (i - prev) × (next - i)
│  ✔ prev uses >=, next uses > → each subarray counted exactly once
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int sumSubarrayMins(const vector<int>& a) {
    const long long MOD = 1e9 + 7;
    int n = a.size();
    vector<int> prev(n), next(n), st;
    for (int i = 0; i < n; i++) {           // previous SMALLER (strict)
        while (!st.empty() && a[st.back()] >= a[i]) st.pop_back();
        prev[i] = st.empty() ? -1 : st.back();
        st.push_back(i);
    }
    st.clear();
    for (int i = n - 1; i >= 0; i--) {      // next SMALLER OR EQUAL
        while (!st.empty() && a[st.back()] > a[i]) st.pop_back();
        next[i] = st.empty() ? n : st.back();
        st.push_back(i);
    }
    long long total = 0;
    for (int i = 0; i < n; i++) {
        long long ways = (long long)(i - prev[i]) * (next[i] - i);
        total = (total + a[i] * ways) % MOD;
    }
    return total;
}

int main() {

    cout << sumSubarrayMins({3, 1, 2, 4}) << endl;              // 17
    cout << sumSubarrayMins({11, 81, 94, 43, 3}) << endl;       // 444
    cout << sumSubarrayMins({2, 2}) << endl;                    // 6

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Same idea for MAX ->  sum of subarray ranges = sum(max) - sum(min)
│  ✔ LeetCode 2104: max uses "previous / next GREATER"
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

long long contribution(const vector<int>& a, bool forMax) {
    int n = a.size();
    vector<int> prev(n), next(n), st;
    auto worse = [&](int x, int y) { return forMax ? x <= y : x >= y; };
    for (int i = 0; i < n; i++) {
        while (!st.empty() && worse(a[st.back()], a[i])) st.pop_back();
        prev[i] = st.empty() ? -1 : st.back();
        st.push_back(i);
    }
    st.clear();
    for (int i = n - 1; i >= 0; i--) {
        while (!st.empty() && worse(a[st.back()], a[i]) && a[st.back()] != a[i])
            st.pop_back();
        next[i] = st.empty() ? n : st.back();
        st.push_back(i);
    }
    long long total = 0;
    for (int i = 0; i < n; i++)
        total += (long long)a[i] * (i - prev[i]) * (next[i] - i);
    return total;
}

int main() {

    vector<int> a = {1, 2, 3};
    cout << contribution(a, true) - contribution(a, false) << endl;    // 4

    return 0;
}
