/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                     20.  MEDIAN OF TWO SORTED ARRAYS                      ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Binary search on partition  Source : LeetCode 4 (Hard)
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Two sorted arrays A (size m) and B (size n). Return the median of
 *    all m + n numbers in O(log(min(m, n))).
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        A = [1, 3],  B = [2]          → merged [1, 2, 3]    → 2
 *        A = [1, 2],  B = [3, 4]       → merged [1,2,3,4]    → 2.5
 *
 *  How to identify  (WHY BINARY SEARCH?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : two sorted arrays + median + O(log)
 *  ✔ Idea    : cut A at i and B at j so that the LEFT side has half of
 *    all elements:  i + j = (m + n + 1) / 2.  The cut is correct when
 *        A[i-1] <= B[j]   and   B[j-1] <= A[i]
 *    (everything on the left <= everything on the right)
 *  ✔ Binary search i over [0, m] (m = the SMALLER array):
 *        A[i-1] > B[j]  → i too big   → hi = i - 1
 *        B[j-1] > A[i]  → i too small → lo = i + 1
 *
 *        A = [1, 3, 8, 9, 15]        B = [7, 11, 18, 19, 21, 25]
 *
 *                  left half          │        right half
 *        A:   1   3   8               │   9   15
 *        B:   7   11   18             │   19  21  25   ✘ (18 > 9)
 *
 *        move the cut: i = 4, j = 2
 *        A:   1   3   8   9           │   15
 *        B:   7   11                  │   18  19  21  25
 *        check: 9 <= 18 ✔, 11 <= 15 ✔  → correct cut
 *        total 11 (odd) → median = max(9, 11) = 11
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME              SPACE
 *   ───────────────────────────────  ────────────────  ────────
 *   1. merge both, take middle       O(m + n)          O(m + n)
 *   2. two pointers, stop at middle  O(m + n)          O(1)
 *   3. binary search the cut (best)  O(log min(m,n))   O(1)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Merge ->  std::merge, then read the middle
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

double median(const vector<int>& a, const vector<int>& b) {
    vector<int> c;
    merge(a.begin(), a.end(), b.begin(), b.end(), back_inserter(c));
    int n = c.size();
    if (n % 2) return c[n / 2];
    return (c[n / 2 - 1] + c[n / 2]) / 2.0;
}

int main() {

    cout << median({1, 3}, {2}) << " " << median({1, 2}, {3, 4}) << endl;
    // 2 2.5

    return 0;
}


/*
┌── Approach 3 ─────────────────────────────────────────────────────────────┐
│  Binary search on the cut (BEST) ->  i in A, j = half - i in B
│  ✔ Use -inf / +inf when a cut is at an edge
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <climits>
#include <algorithm>
using namespace std;

double findMedian(const vector<int>& A, const vector<int>& B) {
    if (A.size() > B.size()) return findMedian(B, A);   // A smaller
    int m = A.size(), n = B.size(), half = (m + n + 1) / 2;
    int lo = 0, hi = m;
    while (lo <= hi) {
        int i = lo + (hi - lo) / 2, j = half - i;
        int Aleft  = (i == 0) ? INT_MIN : A[i - 1];
        int Aright = (i == m) ? INT_MAX : A[i];
        int Bleft  = (j == 0) ? INT_MIN : B[j - 1];
        int Bright = (j == n) ? INT_MAX : B[j];
        if (Aleft <= Bright && Bleft <= Aright) {           // good cut
            if ((m + n) % 2) return max(Aleft, Bleft);
            return (max(Aleft, Bleft) + (double)min(Aright, Bright)) / 2;
        }
        if (Aleft > Bright) hi = i - 1;     // cut A further left
        else lo = i + 1;                    // cut A further right
    }
    return 0;
}

int main() {

    cout << findMedian({1, 3}, {2}) << endl;                        // 2
    cout << findMedian({1, 2}, {3, 4}) << endl;                     // 2.5
    cout << findMedian({1, 3, 8, 9, 15}, {7, 11, 18, 19, 21, 25})
         << endl;                                                   // 11
    cout << findMedian({}, {5}) << endl;                            // 5

    return 0;
}
