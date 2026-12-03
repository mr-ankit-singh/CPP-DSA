/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                             11.  WORD PATTERN                             ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : char ↔ word two-way map  Source : LeetCode 290
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Does s (words separated by spaces) follow pattern? Each letter
 *    must map to exactly one word and each word to exactly one letter.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        pattern "abba", s "dog cat cat dog"    → true
 *        pattern "abba", s "dog cat cat fish"   → false
 *        pattern "aaaa", s "dog cat cat dog"    → false
 *        pattern "abba", s "dog dog dog dog"    → false  (a, b → dog)
 *
 *  How to identify  (WHY TWO MAPS?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Same as Isomorphic Strings (file 10), but one side is WORDS
 *    → map<char, string> and map<string, char>
 *  ✔ Also check the counts: number of words == pattern length
 *
 *        a b b a
 *        │ │ │ │
 *        dog cat cat dog
 *
 *        i  letter  word   char→word   word→char   ok?
 *        ─  ──────  ────   ─────────   ─────────   ───
 *        0    a     dog    a→dog       dog→a        ✔
 *        1    b     cat    b→cat       cat→b        ✔
 *        2    b     cat    b→cat ✔     cat→b ✔      ✔
 *        3    a     dog    a→dog ✔     dog→a ✔      ✔  → true
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME      SPACE
 *   ───────────────────────────────  ────────  ──────
 *   1. two hash maps                 O(n)      O(n)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Split words + two maps
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
#include <sstream>
#include <vector>
#include <unordered_map>
using namespace std;

bool wordPattern(const string& pattern, const string& s) {
    vector<string> words;
    stringstream ss(s);
    string w;
    while (ss >> w) words.push_back(w);
    if (words.size() != pattern.size()) return false;
    unordered_map<char, string> cw;
    unordered_map<string, char> wc;
    for (int i = 0; i < (int)pattern.size(); i++) {
        char c = pattern[i];
        if (cw.count(c) && cw[c] != words[i]) return false;
        if (wc.count(words[i]) && wc[words[i]] != c) return false;
        cw[c] = words[i];
        wc[words[i]] = c;
    }
    return true;
}

int main() {

    cout << wordPattern("abba", "dog cat cat dog")
         << wordPattern("abba", "dog cat cat fish")
         << wordPattern("aaaa", "dog cat cat dog")
         << wordPattern("abba", "dog dog dog dog") << endl;     // 1000

    return 0;
}
