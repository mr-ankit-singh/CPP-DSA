/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║               08.  LONGEST REPEATING CHARACTER REPLACEMENT                ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Variable window + max freq  Source : LeetCode 424
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Uppercase string s. You may change at most k characters. Return
 *    the length of the longest substring of ONE repeated letter you
 *    can get.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        s = "AABABBA",  k = 1
 *
 *        A A B A B B A
 *        └──┬──┘             "AABA" → change the B → "AAAA"  (len 4)
 *        Output : 4
 *
 *  How to identify  (WHY SLIDING WINDOW?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "longest substring" + "at most k changes"
 *  ✔ Key idea: a window can be made all-same if
 *        changes needed = windowLength - (count of its most common
 *                         letter)  <=  k
 *  ✔ Grow r; if the window needs more than k changes, move l by one.
 *    Track maxFreq (most common letter count seen in a window).
 *  ✔ Trick: maxFreq never needs to DECREASE — the answer only grows
 *    when a bigger maxFreq is found, so a slightly stale maxFreq is
 *    harmless
 *
 *        r  ch  counts      maxF  len  len-maxF  > k?  action   best
 *        ─  ──  ──────────  ────  ───  ────────  ────  ───────  ────
 *        0  A   A1          1     1    0         no             1
 *        1  A   A2          2     2    0         no             2
 *        2  B   A2 B1       2     3    1         no             3
 *        3  A   A3 B1       3     4    1         no             4
 *        4  B   A3 B2       3     5    2         YES   drop A   4
 *        5  B   A2 B3       3     5    2         YES   drop A   4
 *        6  A   A2 B3       3     5    2         YES   drop B   4 ✔
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME        SPACE
 *   ───────────────────────────────  ──────────  ──────
 *   1. every substring + counts      O(n² × 26)  O(26)
 *   2. sliding window + maxFreq      O(n)        O(26)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Brute force ->  every start, extend, check len - maxCount <= k
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

int main() {

    string s = "AABABBA";
    int k = 1, best = 0;
    for (int i = 0; i < (int)s.size(); i++) {
        int cnt[26] = {0}, mx = 0;
        for (int j = i; j < (int)s.size(); j++) {
            mx = max(mx, ++cnt[s[j] - 'A']);
            if ((j - i + 1) - mx <= k) best = max(best, j - i + 1);
        }
    }
    cout << best << endl;                   // 4

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Sliding window (BEST) ->  shrink when len - maxFreq > k
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

int characterReplacement(const string& s, int k) {
    int cnt[26] = {0}, l = 0, maxF = 0, best = 0;
    for (int r = 0; r < (int)s.size(); r++) {
        maxF = max(maxF, ++cnt[s[r] - 'A']);
        while ((r - l + 1) - maxF > k) cnt[s[l++] - 'A']--;
        best = max(best, r - l + 1);
    }
    return best;
}

int main() {

    cout << characterReplacement("ABAB", 2) << endl;        // 4
    cout << characterReplacement("AABABBA", 1) << endl;     // 4

    return 0;
}
