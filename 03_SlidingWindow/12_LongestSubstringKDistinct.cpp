/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║         12.  LONGEST SUBSTRING WITH AT MOST K DISTINCT CHARACTERS         ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Variable window, ≤ k types  Source : LeetCode 340
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Return the length of the longest substring with at most k
 *    distinct characters
 *  ✔ GFG version "exactly k distinct, longest": same window, but only
 *    record when the count is exactly k
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        s = "eceba",  k = 2        → 3  ("ece")
 *        s = "aa",     k = 1        → 2
 *
 *  How to identify  (WHY SLIDING WINDOW?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "longest substring", "at most k distinct"
 *  ✔ Reason  : file 11 with 2 replaced by k. Window + count map +
 *    shrink while map.size() > k. Faster: use int cnt[256] + a
 *    `distinct` counter instead of a hash map.
 *
 *        "eceba", k = 2
 *
 *        r  ch  distinct  > k?   action          window   best
 *        ─  ──  ────────  ────   ─────────────   ──────   ────
 *        0  e   1         no                     e        1
 *        1  c   2         no                     ec       2
 *        2  e   2         no                     ece      3
 *        3  b   3         YES    drop e, drop c  eb       3
 *        4  a   3         YES    drop e          ba       3 ✔
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME      SPACE
 *   ───────────────────────────────  ────────  ──────
 *   1. every substring               O(n²)     O(k)
 *   2. sliding window + counts       O(n)      O(256)
 */


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Sliding window (BEST) ->  cnt[256] + distinct counter
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

int longestKDistinct(const string& s, int k) {
    int cnt[256] = {0}, distinct = 0, l = 0, best = 0;
    for (int r = 0; r < (int)s.size(); r++) {
        if (cnt[(unsigned char)s[r]]++ == 0) distinct++;
        while (distinct > k)
            if (--cnt[(unsigned char)s[l++]] == 0) distinct--;
        best = max(best, r - l + 1);
    }
    return best;
}

int main() {

    cout << longestKDistinct("eceba", 2) << endl;       // 3
    cout << longestKDistinct("aa", 1) << endl;          // 2
    cout << longestKDistinct("aabacbebebe", 3) << endl; // 7

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Exactly k distinct (longest) ->  same window, record only when
│                                   distinct == k  (-1 if never)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

int main() {

    string s = "aabacbebebe";
    int k = 3, cnt[256] = {0}, distinct = 0, l = 0, best = -1;
    for (int r = 0; r < (int)s.size(); r++) {
        if (cnt[(unsigned char)s[r]]++ == 0) distinct++;
        while (distinct > k)
            if (--cnt[(unsigned char)s[l++]] == 0) distinct--;
        if (distinct == k) best = max(best, r - l + 1);
    }
    cout << best << endl;                   // 7  ("cbebebe")

    return 0;
}
