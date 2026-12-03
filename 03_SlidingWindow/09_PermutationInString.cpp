/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                        09.  PERMUTATION IN STRING                         ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Fixed window + match count  Source : LeetCode 567
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Does s2 contain a PERMUTATION of s1 as a substring?
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        s1 = "ab",  s2 = "eidbaooo"
 *
 *        e i d b a o o o
 *              └─┘           "ba" is a permutation of "ab" → true
 *
 *        s1 = "ab",  s2 = "eidboaoo"  → false
 *
 *  How to identify  (WHY SLIDING WINDOW?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "permutation / anagram of s1 inside s2"
 *  ✔ Reason  : same as file 05, but we stop at the first match.
 *    Window size = |s1|. Faster check than comparing 26 numbers every
 *    step: keep `matches` = how many of the 26 letters have EQUAL
 *    counts in the window and in s1. matches == 26 → found.
 *
 *        each slide changes only 2 letters → update matches for those
 *        two letters only → O(1) per step
 *
 *  Approaches  (n = |s2|, m = |s1|)
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME          SPACE
 *   ───────────────────────────────  ────────────  ──────
 *   1. compare count arrays          O(n × 26)     O(26)
 *   2. matches counter  (best)       O(n)          O(26)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Compare count arrays ->  window counts == s1 counts?
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
#include <array>
using namespace std;

bool checkInclusion(const string& s1, const string& s2) {
    int m = s1.size();
    if (m > (int)s2.size()) return false;
    array<int, 26> need{}, win{};
    for (char c : s1) need[c - 'a']++;
    for (int r = 0; r < (int)s2.size(); r++) {
        win[s2[r] - 'a']++;
        if (r >= m) win[s2[r - m] - 'a']--;
        if (win == need) return true;
    }
    return false;
}

int main() {

    cout << boolalpha << checkInclusion("ab", "eidbaooo") << " "
         << checkInclusion("ab", "eidboaoo") << endl;   // true false

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Matches counter (BEST) ->  track how many letters already match
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
using namespace std;

bool checkInclusion(const string& s1, const string& s2) {
    int m = s1.size(), n = s2.size();
    if (m > n) return false;
    int need[26] = {0}, win[26] = {0};
    for (char c : s1) need[c - 'a']++;
    int matches = 0;
    for (int i = 0; i < 26; i++) matches += (need[i] == win[i]);

    auto change = [&](int c, int d) {       // win[c] += d
        if (win[c] == need[c]) matches--;
        win[c] += d;
        if (win[c] == need[c]) matches++;
    };
    for (int r = 0; r < n; r++) {
        change(s2[r] - 'a', +1);
        if (r >= m) change(s2[r - m] - 'a', -1);
        if (matches == 26) return true;
    }
    return false;
}

int main() {

    cout << boolalpha << checkInclusion("ab", "eidbaooo") << " "
         << checkInclusion("ab", "eidboaoo") << " "
         << checkInclusion("adc", "dcda") << endl;  // true false true

    return 0;
}
