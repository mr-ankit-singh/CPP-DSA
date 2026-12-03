/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║            06.  LONGEST SUBSTRING WITHOUT REPEATING CHARACTERS            ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Variable window (longest)   Source : LeetCode 3
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Return the length of the longest substring with all DIFFERENT
 *    characters
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        "abcabcbb"   → 3   ("abc")
 *        "bbbbb"      → 1
 *        "pwwkew"     → 3   ("wke")
 *
 *  How to identify  (WHY SLIDING WINDOW?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "longest substring", "without repeating"
 *  ✔ Reason  : if a window has a repeat, any BIGGER window containing
 *    it also has that repeat (monotonic) → grow r; when s[r] repeats,
 *    move l just past the previous position of s[r].
 *  ✔ Faster shrink: remember the LAST INDEX of every character and
 *    jump l directly: l = max(l, last[s[r]] + 1)
 *
 *        "pwwkew"
 *
 *        r  ch  last[ch]   l after          window   best
 *        ─  ──  ────────   ──────────────   ──────   ────
 *        0  p   -          0                p        1
 *        1  w   -          0                pw       2
 *        2  w   1          max(0, 2) = 2    w        2
 *        3  k   -          2                wk       2
 *        4  e   -          2                wke      3
 *        5  w   2          max(2, 3) = 3    kew      3 ✔
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME        SPACE
 *   ───────────────────────────────  ──────────  ──────
 *   1. check every substring         O(n³)       O(k)
 *   2. window + set, shrink by one   O(n)        O(k)
 *   3. window + last index, jump     O(n)        O(k)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Brute force ->  every start, extend while no repeat
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
#include <unordered_set>
#include <algorithm>
using namespace std;

int main() {

    string s = "pwwkew";
    int best = 0;
    for (int i = 0; i < (int)s.size(); i++) {
        unordered_set<char> seen;
        for (int j = i; j < (int)s.size() && !seen.count(s[j]); j++) {
            seen.insert(s[j]);
            best = max(best, j - i + 1);
        }
    }
    cout << best << endl;                   // 3

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Window + set ->  while s[r] is in the window, remove s[l++]
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
#include <unordered_set>
#include <algorithm>
using namespace std;

int lengthOfLongest(const string& s) {
    unordered_set<char> win;
    int l = 0, best = 0;
    for (int r = 0; r < (int)s.size(); r++) {
        while (win.count(s[r])) win.erase(s[l++]);
        win.insert(s[r]);
        best = max(best, r - l + 1);
    }
    return best;
}

int main() {

    cout << lengthOfLongest("abcabcbb") << " " << lengthOfLongest("bbbbb")
         << " " << lengthOfLongest("pwwkew") << endl;   // 3 1 3

    return 0;
}


/*
┌── Approach 3 ─────────────────────────────────────────────────────────────┐
│  Last index jump (BEST) ->  l = max(l, last[c] + 1)
│  ✔ int last[256] works for any ASCII character
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;

int lengthOfLongest(const string& s) {
    vector<int> last(256, -1);
    int l = 0, best = 0;
    for (int r = 0; r < (int)s.size(); r++) {
        unsigned char c = s[r];
        l = max(l, last[c] + 1);            // jump past the repeat
        last[c] = r;
        best = max(best, r - l + 1);
    }
    return best;
}

int main() {

    cout << lengthOfLongest("abcabcbb") << endl;    // 3
    cout << lengthOfLongest("pwwkew") << endl;      // 3
    cout << lengthOfLongest("abba") << endl;        // 2
    cout << lengthOfLongest("") << endl;            // 0

    return 0;
}
