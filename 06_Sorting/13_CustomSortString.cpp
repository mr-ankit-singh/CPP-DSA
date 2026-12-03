/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                          13.  CUSTOM SORT STRING                          ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : order string as rank / letter counts  Source : LC 791
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ order has distinct letters. Permute s so that letters follow
 *    order's sequence. Letters not in order can go anywhere.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        order = "cba",  s = "abcd"       → "cbad"  (d anywhere)
 *        order = "bcafg", s = "abcd"      → "bcad"
 *
 *  How to identify  (WHY COUNTING?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : sort letters by a custom alphabet
 *  ✔ Way 1: rank[c] = index in order (missing letters → 26), sort
 *  ✔ Way 2: only 26 letters → count letters of s, output in order's
 *    sequence, then the leftovers. O(n), no comparison sort.
 *
 *        s = "abcd"  counts: a1 b1 c1 d1
 *        walk order "cba":  c → "c",  b → "cb",  a → "cba"
 *        leftovers:          d → "cbad" ✔
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME         SPACE
 *   ───────────────────────────────  ───────────  ──────
 *   1. rank array + sort             O(n log n)   O(26)
 *   2. counting  (best)              O(n + 26)    O(26)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Rank array + sort
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

string customSortString(const string& order, string s) {
    int rank[26];
    fill(rank, rank + 26, 26);
    for (int i = 0; i < (int)order.size(); i++) rank[order[i] - 'a'] = i;
    stable_sort(s.begin(), s.end(),
                [&](char a, char b) { return rank[a - 'a'] < rank[b - 'a']; });
    return s;
}

int main() {

    cout << customSortString("cba", "abcd") << " "
         << customSortString("bcafg", "abcd") << endl;     // cbad bcad

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Counting (BEST) ->  order's letters first, then the rest
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
using namespace std;

string customSortString(const string& order, const string& s) {
    int cnt[26] = {0};
    for (char c : s) cnt[c - 'a']++;
    string res;
    for (char c : order)
        while (cnt[c - 'a']-- > 0) res += c;
    for (int k = 0; k < 26; k++)
        while (cnt[k]-- > 0) res += char('a' + k);
    return res;
}

int main() {

    cout << customSortString("cba", "abcd") << " "
         << customSortString("bcafg", "abcd") << " "
         << customSortString("kqep", "pekeq") << endl;     // cbad bcad kqeep

    return 0;
}
