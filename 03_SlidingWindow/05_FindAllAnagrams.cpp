/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                    05.  FIND ALL ANAGRAMS IN A STRING                     ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Fixed window of counts      Source : LeetCode 438
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Return all start indexes in s where an ANAGRAM of p begins
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        s = "cbaebabacd",  p = "abc"
 *
 *        index:  0 1 2 3 4 5 6 7 8 9
 *        s    :  c b a e b a b a c d
 *               [c b a]                 index 0 ✔ (anagram of abc)
 *                           [b a c]     index 6 ✔
 *
 *        Output : [0, 6]
 *
 *  How to identify  (WHY SLIDING WINDOW?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "anagram / permutation of p inside s", substring
 *  ✔ Reason  : an anagram of p has length |p| → FIXED window of size
 *    |p|. Two strings are anagrams if their letter counts are equal.
 *    Keep counts of the window; slide = +1 for the entering letter,
 *    -1 for the leaving letter. Compare with p's counts (26 values).
 *
 *        p count : a1 b1 c1
 *        window "cba" : a1 b1 c1  → equal → index 0 ✔
 *        slide → "bae": a1 b1 e1  → not equal
 *
 *  Approaches  (n = |s|, m = |p|)
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME            SPACE
 *   ───────────────────────────────  ──────────────  ──────
 *   1. sort every substring          O(n × m log m)  O(m)
 *   2. sliding count array  (best)   O(n × 26)       O(26)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Brute force ->  sort each window and compare with sorted p
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;

int main() {

    string s = "cbaebabacd", p = "abc";
    string sp = p;
    sort(sp.begin(), sp.end());
    for (int i = 0; i + p.size() <= s.size(); i++) {
        string w = s.substr(i, p.size());
        sort(w.begin(), w.end());
        if (w == sp) cout << i << " ";      // 0 6
    }
    cout << endl;

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Sliding count array (BEST) ->  +1 enter, -1 leave, compare arrays
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
#include <vector>
#include <array>
using namespace std;

vector<int> findAnagrams(const string& s, const string& p) {
    vector<int> res;
    int m = p.size();
    if ((int)s.size() < m) return res;
    array<int, 26> need{}, win{};
    for (char c : p) need[c - 'a']++;
    for (int r = 0; r < (int)s.size(); r++) {
        win[s[r] - 'a']++;                      // enter
        if (r >= m) win[s[r - m] - 'a']--;      // leave
        if (r >= m - 1 && win == need) res.push_back(r - m + 1);
    }
    return res;
}

int main() {

    for (int i : findAnagrams("cbaebabacd", "abc")) cout << i << " ";
    cout << endl;                           // 0 6
    for (int i : findAnagrams("abab", "ab")) cout << i << " ";
    cout << endl;                           // 0 1 2

    return 0;
}
