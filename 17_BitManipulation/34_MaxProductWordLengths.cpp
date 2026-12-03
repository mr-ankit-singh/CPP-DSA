/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                   34.  MAXIMUM PRODUCT OF WORD LENGTHS                    ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : word → 26-bit letter mask  Source : LeetCode 318
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Return the max of len(a) × len(b) over pairs of words that share
 *    NO common letter (0 if none)
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        words = ["abcw", "baz", "foo", "bar", "xtfn", "abcdef"]
 *        → 16   ("abcw" × "xtfn" = 4 × 4)
 *
 *  How to identify  (WHY BITMASK?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "no common letters" / "same set of letters", small
 *    alphabet (26 letters fits in one int)
 *  ✔ Reason  : turn each word into a mask: bit (c - 'a') = 1 if the
 *    word has letter c. Then
 *        no common letter  ⟺  (maskA & maskB) == 0
 *    → comparing two words becomes ONE AND operation instead of a
 *      character-by-character check.
 *
 *        letter :  z y x w v u t s r q p o n m l k j i h g f e d c b a
 *
 *        "abcw"    0 0 0 1 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 1 1 1
 *        "xtfn"    0 0 1 0 0 0 1 0 0 0 0 0 1 0 0 0 0 0 0 0 1 0 0 0 0 0
 *        ─────────────────────────────────────────────────────────── &
 *        AND       0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
 *                  → no common letter ✔ → 4 × 4 = 16
 *
 *        "abcw" & "baz" → both have a, b → not 0 ✘
 *
 *        word     letters    shares with "abcw"?
 *        ──────   ────────   ───────────────────
 *        baz      a b z      yes (a, b)
 *        foo      f o        no   → 4 × 3 = 12
 *        bar      a b r      yes
 *        xtfn     x t f n    no   → 4 × 4 = 16 ★
 *        abcdef   a..f       yes
 *
 *  Approaches  (n words, L = word length)
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME              SPACE
 *   ───────────────────────────────  ────────────────  ──────
 *   1. compare letters per pair      O(n² × L)         O(1)
 *   2. bitmask per word  (best)      O(n × L + n²)     O(n)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Brute force ->  for each pair check 26 letters with bool arrays
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

int maxProduct(const vector<string>& w) {
    int best = 0;
    for (int i = 0; i < (int)w.size(); i++)
        for (int j = i + 1; j < (int)w.size(); j++) {
            bool has[26] = {false}, clash = false;
            for (char c : w[i]) has[c - 'a'] = true;
            for (char c : w[j]) if (has[c - 'a']) { clash = true; break; }
            if (!clash) best = max(best, int(w[i].size() * w[j].size()));
        }
    return best;
}

int main() {

    cout << maxProduct({"abcw", "baz", "foo", "bar", "xtfn", "abcdef"})
         << endl;                           // 16

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Bitmask per word (BEST) ->  (mask[i] & mask[j]) == 0
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

int maxProduct(const vector<string>& w) {
    int n = w.size(), best = 0;
    vector<int> mask(n, 0);
    for (int i = 0; i < n; i++)
        for (char c : w[i]) mask[i] |= 1 << (c - 'a');      // add letter
    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++)
            if ((mask[i] & mask[j]) == 0)
                best = max(best, int(w[i].size() * w[j].size()));
    return best;
}

int main() {

    cout << maxProduct({"abcw", "baz", "foo", "bar", "xtfn", "abcdef"})
         << endl;                                           // 16
    cout << maxProduct({"a", "ab", "abc", "d", "cd", "bcd", "abcd"})
         << endl;                                           // 4
    cout << maxProduct({"a", "aa", "aaa"}) << endl;         // 0

    return 0;
}
