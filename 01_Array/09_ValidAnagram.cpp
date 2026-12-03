/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                            09.  VALID ANAGRAM                             ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Count array                 Source : LeetCode 242
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Return true if t is an anagram of s (same letters, same counts,
 *    any order). Only lowercase letters.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        s = "anagram",  t = "nagaram"   → true
 *        s = "rat",      t = "car"       → false
 *
 *  How to identify  (WHICH ARRAY TECHNIQUE?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal    : "anagram", "same letters", "rearrange"
 *  ✔ Technique : count letters of s (+1) and t (-1) in an array of 26.
 *    All zeros → anagram. Keys are only 'a'..'z' → an ARRAY beats a
 *    hash map.
 *
 *        count after s = "rat" (+1) and t = "car" (-1):
 *
 *        letter :  a   c   r   t
 *        count  :  0  -1   0  +1      → not all zero → false
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME          SPACE
 *   ───────────────────────────────  ────────────  ──────
 *   1. sort both, compare            O(n log n)    O(1)
 *   2. count array[26]  (best)       O(n)          O(1)
 *   3. unordered_map (any chars)     O(n)          O(k)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Sort both ->  anagrams become the same string
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

bool isAnagram(string s, string t) {
    sort(s.begin(), s.end());
    sort(t.begin(), t.end());
    return s == t;
}

int main() {

    cout << boolalpha << isAnagram("anagram", "nagaram") << " "
         << isAnagram("rat", "car") << endl;    // true false

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Count array (BEST) ->  +1 for s, -1 for t, all must be 0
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

    cout << boolalpha << isAnagram("anagram", "nagaram") << " "
         << isAnagram("rat", "car") << endl;    // true false

    return 0;
}


/*
┌── Approach 3 ─────────────────────────────────────────────────────────────┐
│  Hash map ->  works for any characters (Unicode, uppercase, digits)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
#include <unordered_map>
using namespace std;

bool isAnagram(const string& s, const string& t) {
    if (s.size() != t.size()) return false;
    unordered_map<char, int> cnt;
    for (char c : s) cnt[c]++;
    for (char c : t)
        if (--cnt[c] < 0) return false;
    return true;
}

int main() {

    cout << boolalpha << isAnagram("Listen!", "!netsiL") << endl;  // true

    return 0;
}
