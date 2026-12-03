/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                          COMMON ARRAY TECHNIQUES                          ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Techniques in this file
 *  ────────────────────────────────────────────────────────────────────────────
 *   TECHNIQUE              SOLVES                              TIME  SPACE
 *   ─────────────────────  ──────────────────────────────────  ────  ─────
 *   Kadane                 maximum subarray sum                O(n)  O(1)
 *   Boyer-Moore voting     element > n/2 times                 O(n)  O(1)
 *   reversal trick         rotate array in place               O(n)  O(1)
 *   Dutch national flag    sort 0s, 1s, 2s in one pass         O(n)  O(1)
 *   index marking          missing / duplicate in 1..n         O(n)  O(1)
 *   running min / max      best "buy low, sell high"           O(n)  O(1)
 *   matrix traversals      spiral, transpose, diagonals        O(RC) O(1)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  KADANE  —  "extend or start fresh"                                  ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ At each index: best subarray ENDING here =
 *        max(a[i], bestEndingBefore + a[i])
 *    If the running sum becomes negative, it only hurts → start again
 *
 *        a     :  -2   1  -3   4  -1   2   1  -5   4
 *        cur   :  -2   1  -2   4   3   5   6   1   5
 *        best  :  -2   1   1   4   4   5   6   6   6     → answer 6
 *                              └────────────┘
 *                               [4, -1, 2, 1]
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  BOYER-MOORE VOTING  —  "cancel out different votes"                 ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Keep a candidate and a count. Same value → count++, different →
 *    count--. Count hits 0 → new candidate. The majority (> n/2) can
 *    never be fully cancelled.
 *
 *        a        :  2   2   1   1   1   2   2
 *        candidate:  2   2   2   2   1   1   2
 *        count    :  1   2   1   0   1   0   1     → answer 2
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  REVERSAL TRICK  —  rotate right by k                                ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        a = [1 2 3 4 5 6 7], k = 3
 *
 *        reverse all       : [7 6 5 4 3 2 1]
 *        reverse first k   : [5 6 7 | 4 3 2 1]
 *        reverse the rest  : [5 6 7 | 1 2 3 4]   ✔
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   4)  DUTCH NATIONAL FLAG  —  3 pointers low, mid, high                   ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        [ 0 0 0 | 1 1 1 | ? ? ? ? | 2 2 2 ]
 *                  ▲       ▲       ▲
 *                 low     mid     high
 *
 *        a[mid] == 0 → swap(low, mid), low++, mid++
 *        a[mid] == 1 → mid++
 *        a[mid] == 2 → swap(mid, high), high--   (don't move mid!)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   5)  INDEX MARKING  —  use the array itself as a hash                    ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Values are in 1..n → value v "points" to index v-1. Mark visited
 *    by making a[v-1] NEGATIVE. No extra memory.
 *
 *        a = [4, 3, 2, 7, 8, 2, 3, 1]   (n = 8) find duplicates
 *        see 2 → a[1] already negative? → 2 is a duplicate
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   6)  MATRIX TRAVERSALS                                                   ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        spiral (4 walls)         transpose (swap a[i][j], a[j][i])
 *
 *        → → → ↓                  1 2 3        1 4 7
 *        ↑ → ↓ ↓                  4 5 6   →    2 5 8
 *        ↑ ← ← ↓                  7 8 9        3 6 9
 *        ← ← ← ←
 */


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Kadane ->  cur = max(a[i], cur + a[i]); best = max(best, cur)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {

    vector<int> a = {-2, 1, -3, 4, -1, 2, 1, -5, 4};
    int cur = a[0], best = a[0];
    for (int i = 1; i < (int)a.size(); i++) {
        cur = max(a[i], cur + a[i]);
        best = max(best, cur);
    }
    cout << best << endl;                   // 6

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Boyer-Moore voting ->  candidate + count
│  ✔ Only valid if a majority (> n/2) surely exists (else verify)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {

    vector<int> a = {2, 2, 1, 1, 1, 2, 2};
    int cand = 0, cnt = 0;
    for (int x : a) {
        if (cnt == 0) cand = x;
        cnt += (x == cand) ? 1 : -1;
    }
    cout << cand << endl;                   // 2

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Reversal rotate ->  reverse all, first k, rest
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {

    vector<int> a = {1, 2, 3, 4, 5, 6, 7};
    int k = 3 % a.size();
    reverse(a.begin(), a.end());
    reverse(a.begin(), a.begin() + k);
    reverse(a.begin() + k, a.end());
    for (int x : a) cout << x << " ";       // 5 6 7 1 2 3 4
    cout << endl;

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Dutch national flag ->  sort 0/1/2 in one pass
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {

    vector<int> a = {2, 0, 2, 1, 1, 0};
    int low = 0, mid = 0, high = a.size() - 1;
    while (mid <= high) {
        if (a[mid] == 0) swap(a[low++], a[mid++]);
        else if (a[mid] == 1) mid++;
        else swap(a[mid], a[high--]);
    }
    for (int x : a) cout << x << " ";       // 0 0 1 1 2 2
    cout << endl;

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Index marking ->  find all duplicates in 1..n without extra space
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <cstdlib>
using namespace std;

int main() {

    vector<int> a = {4, 3, 2, 7, 8, 2, 3, 1};
    for (int i = 0; i < (int)a.size(); i++) {
        int idx = abs(a[i]) - 1;
        if (a[idx] < 0) cout << abs(a[i]) << " ";   // seen before
        else a[idx] = -a[idx];                      // mark
    }
    cout << endl;                           // 2 3

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Transpose + spiral ->  basic matrix moves
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {

    vector<vector<int>> m = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
    for (int i = 0; i < 3; i++)
        for (int j = i + 1; j < 3; j++) swap(m[i][j], m[j][i]);
    for (auto& r : m) { for (int x : r) cout << x << " "; cout << "| "; }
    cout << endl;                   // 1 4 7 | 2 5 8 | 3 6 9 |

    vector<vector<int>> s = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
    int top = 0, bot = 2, left = 0, right = 2;
    while (top <= bot && left <= right) {
        for (int c = left; c <= right; c++) cout << s[top][c] << " ";
        top++;
        for (int r = top; r <= bot; r++) cout << s[r][right] << " ";
        right--;
        if (top <= bot)
            for (int c = right; c >= left; c--) cout << s[bot][c] << " ";
        bot--;
        if (left <= right)
            for (int r = bot; r >= top; r--) cout << s[r][left] << " ";
        left++;
    }
    cout << endl;                           // 1 2 3 6 9 8 7 4 5

    return 0;
}
