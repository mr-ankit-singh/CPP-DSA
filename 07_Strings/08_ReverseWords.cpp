/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                      08.  REVERSE WORDS IN A STRING                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : split + reverse  /  reverse twice in place  Source : LC 151
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Reverse the ORDER of words. Words are separated by one or more
 *    spaces. Output: single spaces, no leading / trailing spaces.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        "  the sky is  blue "   →   "blue is sky the"
 *
 *  How to identify  (WHY THIS TRICK?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "reverse words / rotate a sentence", O(1) extra space
 *  ✔ Easy way: split into words, output them backwards
 *  ✔ In-place trick: reverse the WHOLE string, then reverse EACH word
 *    (a word reversed twice = original; the order got flipped once)
 *
 *  In-place picture
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        start          :  t h e   s k y   i s   b l u e
 *        reverse all    :  e u l b   s i   y k s   e h t
 *                          └─────┘   └─┘   └───┘   └───┘
 *        reverse each   :  b l u e   i s   s k y   t h e    ✔
 *
 *        spaces: copy words to the front with a write pointer w,
 *        putting ONE space between words, then resize to w
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME      SPACE
 *   ───────────────────────────────  ────────  ──────
 *   1. stringstream + vector         O(n)      O(n)
 *   2. reverse all + each word       O(n)      O(1) extra
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Split with stringstream ->  join words backwards
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
#include <sstream>
#include <vector>
using namespace std;

string reverseWords(const string& s) {
    stringstream ss(s);
    vector<string> words;
    string w;
    while (ss >> w) words.push_back(w);     // skips any number of spaces
    string res;
    for (int i = words.size() - 1; i >= 0; i--) {
        res += words[i];
        if (i > 0) res += ' ';
    }
    return res;
}

int main() {

    cout << "[" << reverseWords("  the sky is  blue ") << "]" << endl;
    // [blue is sky the]

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  In place ->  compact spaces, reverse all, reverse each word
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

string reverseWords(string s) {
    int n = s.size(), w = 0;                // w = write position
    for (int i = 0; i < n; i++) {
        if (s[i] == ' ') continue;
        if (w > 0) s[w++] = ' ';            // one space before a word
        while (i < n && s[i] != ' ') s[w++] = s[i++];
    }
    s.resize(w);
    reverse(s.begin(), s.end());            // whole string
    for (int i = 0, j = 0; i <= (int)s.size(); i++) {
        if (i == (int)s.size() || s[i] == ' ') {
            reverse(s.begin() + j, s.begin() + i);  // one word
            j = i + 1;
        }
    }
    return s;
}

int main() {

    cout << "[" << reverseWords("  the sky is  blue ") << "]" << endl;
    // [blue is sky the]
    cout << "[" << reverseWords("a good   example") << "]" << endl;
    // [example good a]

    return 0;
}
