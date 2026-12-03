/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║               15.  MAXIMUM POINTS YOU CAN OBTAIN FROM CARDS               ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Fixed window (the rest)     Source : LeetCode 1423
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Cards in a row with points. Take exactly k cards, each from the
 *    LEFT end or the RIGHT end. Return the max total points.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        cards = [1, 2, 3, 4, 5, 6, 1],  k = 3
 *
 *        take right 3:  [1, 2, 3, 4 | 5, 6, 1]   → 12  ✔
 *        take 1 left + 2 right, 2 left + 1 right ... all smaller
 *
 *  How to identify  (WHY SLIDING WINDOW?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "take from either end", exactly k
 *  ✔ Reason  : whatever we take from the two ends, the cards we LEAVE
 *    form one CONTIGUOUS block of size n - k in the middle.
 *        max(taken) = total - min(sum of a window of size n - k)
 *    → a plain fixed sliding window!
 *
 *        [ taken │      left behind (n-k = 4)      │ taken ]
 *          ◄───                                       ───►
 *
 *        windows of size 4:  [1 2 3 4]=10  [2 3 4 5]=14
 *                            [3 4 5 6]=18  [4 5 6 1]=16
 *        min = 10 → answer = 22 - 10 = 12 ✔
 *
 *  ✔ Same answer another way: start with the k left cards, then swap
 *    one left card for one right card at a time
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME      SPACE
 *   ───────────────────────────────  ────────  ──────
 *   1. try i from left, k-i right    O(k²)     O(1)
 *      (recomputing sums)
 *   2. swap left → right one by one  O(k)      O(1)
 *   3. min window of size n - k      O(n)      O(1)
 */


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Swap one card at a time ->  start with k left, move one to the right
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {

    vector<int> c = {1, 2, 3, 4, 5, 6, 1};
    int k = 3, n = c.size(), cur = 0;
    for (int i = 0; i < k; i++) cur += c[i];        // all from left
    int best = cur;
    for (int i = 0; i < k; i++) {
        cur -= c[k - 1 - i];                        // give back a left
        cur += c[n - 1 - i];                        // take a right
        best = max(best, cur);
    }
    cout << best << endl;                   // 12

    return 0;
}


/*
┌── Approach 3 ─────────────────────────────────────────────────────────────┐
│  Minimum window of size n - k ->  total - min window sum
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <numeric>
#include <climits>
#include <algorithm>
using namespace std;

int maxScore(const vector<int>& c, int k) {
    int n = c.size(), w = n - k;
    int total = accumulate(c.begin(), c.end(), 0);
    if (w == 0) return total;
    int sum = 0, minWin = INT_MAX;
    for (int r = 0; r < n; r++) {
        sum += c[r];
        if (r >= w) sum -= c[r - w];
        if (r >= w - 1) minWin = min(minWin, sum);
    }
    return total - minWin;
}

int main() {

    cout << maxScore({1, 2, 3, 4, 5, 6, 1}, 3) << endl;     // 12
    cout << maxScore({2, 2, 2}, 2) << endl;                 // 4
    cout << maxScore({9, 7, 7, 9, 7, 7, 9}, 7) << endl;     // 55

    return 0;
}
