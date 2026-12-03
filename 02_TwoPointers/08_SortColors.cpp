/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                  08.  SORT COLORS  (Dutch national flag)                  ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Three pointers              Source : LeetCode 75
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Array of 0 (red), 1 (white), 2 (blue). Sort it in place in ONE
 *    pass, without using sort().
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        [2, 0, 2, 1, 1, 0]   →   [0, 0, 1, 1, 2, 2]
 *
 *  How to identify  (WHY TWO POINTERS?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : only 3 distinct values, "one pass", "in place"
 *  ✔ Reason  : keep 3 regions with 3 pointers:
 *
 *        [ 0 0 0 | 1 1 1 | ? ? ? ? | 2 2 2 ]
 *                  ▲       ▲       ▲
 *                 low     mid     high
 *
 *        a[mid] == 0 → swap with low,  low++, mid++
 *        a[mid] == 1 → mid++
 *        a[mid] == 2 → swap with high, high--     (mid stays: the
 *                                                  swapped-in value
 *                                                  is still unknown)
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME      SPACE
 *   ───────────────────────────────  ────────  ──────
 *   1. count 0s, 1s, 2s, rewrite     O(n)      O(1)   (2 passes)
 *   2. Dutch national flag  (best)   O(n)      O(1)   (1 pass)
 *
 *  Dry run of approach 2
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *   low mid high  a[mid]  action             array
 *   ─── ─── ────  ──────  ─────────────────  ──────────────────
 *    0   0   5      2     swap(0,5) high=4   [0, 0, 2, 1, 1, 2]
 *    0   0   4      0     swap(0,0) l=1 m=1  [0, 0, 2, 1, 1, 2]
 *    1   1   4      0     swap(1,1) l=2 m=2  [0, 0, 2, 1, 1, 2]
 *    2   2   4      2     swap(2,4) high=3   [0, 0, 1, 1, 2, 2]
 *    2   2   3      1     mid=3
 *    2   3   3      1     mid=4 > high → stop ✔
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Counting ->  count each colour, then write them back
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {

    vector<int> a = {2, 0, 2, 1, 1, 0};
    int cnt[3] = {0};
    for (int x : a) cnt[x]++;
    int k = 0;
    for (int c = 0; c < 3; c++)
        while (cnt[c]--) a[k++] = c;
    for (int x : a) cout << x << " ";       // 0 0 1 1 2 2
    cout << endl;

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Dutch national flag (BEST) ->  low / mid / high
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

void sortColors(vector<int>& a) {
    int low = 0, mid = 0, high = a.size() - 1;
    while (mid <= high) {
        if (a[mid] == 0) swap(a[low++], a[mid++]);
        else if (a[mid] == 1) mid++;
        else swap(a[mid], a[high--]);
    }
}

int main() {

    vector<int> a = {2, 0, 2, 1, 1, 0};
    sortColors(a);
    for (int x : a) cout << x << " ";       // 0 0 1 1 2 2
    cout << endl;

    vector<int> b = {2, 0, 1};
    sortColors(b);
    for (int x : b) cout << x << " ";       // 0 1 2
    cout << endl;

    return 0;
}
