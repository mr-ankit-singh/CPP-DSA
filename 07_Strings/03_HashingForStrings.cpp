/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                         03.  HASHING FOR STRINGS                          ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  The 4 tools
 *  ────────────────────────────────────────────────────────────────────────────
 *   TOOL                        USE WHEN                        LOOKUP
 *   ──────────────────────────  ──────────────────────────────  ───────
 *   int cnt[26]                 only 'a'..'z'                   O(1)
 *   int cnt[128] / [256]        any ASCII character             O(1)
 *   unordered_map<char/str,int> big or unknown alphabet, words  O(1) avg
 *   unordered_set<string>       "seen before?"                  O(1) avg
 *
 *  ✔ A fixed array is FASTER than a map (no hashing, no allocation)
 *    → use cnt[26] whenever the input is lower-case letters
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  FREQUENCY ARRAY  —  count[c - 'a']++                                ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        s = "banana"
 *
 *        char    b  a  n  a  n  a
 *        index   1  0 13  0 13  0      (c - 'a')
 *
 *        cnt:   a  b  c ... n ...
 *               3  1  0     2
 *
 *  ✔ Anagram check = same count array
 *        "listen" and "silent" → both e1 i1 l1 n1 s1 t1 ✔
 *  ✔ One array, ++ for s and -- for t → all zero ⟺ anagrams
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  SIGNATURE KEYS  —  group things that are "the same"                 ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        Make a KEY such that equal-in-spirit strings get equal keys,
 *        then group with unordered_map<key, ...>
 *
 *        WANT TO GROUP              KEY
 *        ─────────────────────────  ─────────────────────────────────
 *        anagrams                   sorted string  ("eat" → "aet")
 *                                   or the 26 counts joined
 *        same pattern (isomorphic)  first-seen index of each char
 *                                   "egg" → 0,1,1   "add" → 0,1,1
 *        same letter SET            26-bit mask (17_BitManipulation/34)
 *        shifted strings            differences  "abc","bcd" → 1,1
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  MAPPING CHECKS  —  "is there a one-to-one match?"                   ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        s = "egg",  t = "add"
 *
 *        s → t:  e→a, g→d          t → s:  a→e, d→g
 *
 *        one-way map is NOT enough:
 *          s = "ab", t = "aa":  a→a, b→a   (two letters → same 'a') ✘
 *        → keep BOTH directions (or the first-index signature)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   4)  HASHING A WHOLE STRING  (preview of file 05)                        ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        h("abc") = a·p² + b·p¹ + c·p⁰   (mod a big prime)
 *        → compare two substrings by comparing two numbers in O(1)
 */


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Frequency array ->  anagram check with ++ / --
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
using namespace std;

bool isAnagram(const string& s, const string& t) {
    if (s.size() != t.size()) return false;
    int cnt[26] = {0};
    for (int i = 0; i < (int)s.size(); i++) {
        cnt[s[i] - 'a']++;
        cnt[t[i] - 'a']--;
    }
    for (int c : cnt) if (c != 0) return false;
    return true;
}

int main() {

    cout << isAnagram("listen", "silent") << " " << isAnagram("rat", "car")
         << endl;                           // 1 0

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Signature keys ->  group by sorted key and by pattern key
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <algorithm>
using namespace std;

string patternKey(const string& s) {        // first-seen index of chars
    int first[128];
    fill(first, first + 128, -1);
    string key;
    for (int i = 0; i < (int)s.size(); i++) {
        if (first[(int)s[i]] == -1) first[(int)s[i]] = i;
        key += to_string(first[(int)s[i]]) + ",";
    }
    return key;
}

int main() {

    map<string, vector<string>> groups;     // sorted key → words
    for (string w : {"eat", "tea", "tan", "ate", "nat"}) {
        string k = w;
        sort(k.begin(), k.end());
        groups[k].push_back(w);
    }
    for (auto& [k, ws] : groups) {
        cout << k << ":";
        for (auto& w : ws) cout << " " << w;
        cout << endl;
    }
    // aet: eat tea ate
    // ant: tan nat
    cout << patternKey("egg") << " " << patternKey("add") << " "
         << patternKey("foo") << " " << patternKey("bar") << endl;
    // 0,1,1, 0,1,1, 0,1,1, 0,1,2,

    return 0;
}
