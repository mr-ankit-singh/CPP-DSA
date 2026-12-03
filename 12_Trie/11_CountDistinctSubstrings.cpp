/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                      11.  COUNT DISTINCT SUBSTRINGS                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : trie of all suffixes, count nodes  Source : GFG / CN classic
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Count the distinct NON-EMPTY substrings of s
 *    (some versions also count the empty string → answer + 1)
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        s = "abab"  → 7     a, b, ab, ba, aba, bab, abab
 *        s = "aaa"   → 3     a, aa, aaa
 *
 *  How to identify  (WHY A SUFFIX TRIE?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "distinct substrings"
 *  ✔ Reason  : every substring is a PREFIX of some SUFFIX.
 *    Insert all suffixes into a trie: each node = one distinct prefix
 *    of some suffix = one distinct substring. Equal substrings share
 *    the same node automatically.
 *        answer = number of nodes (excluding the root)
 *
 *        suffixes of "abab": abab, bab, ab, b
 *
 *              (root)
 *              /    \
 *             a      b
 *             │      │
 *             b      a
 *             │      │
 *             a      b
 *             │
 *             b
 *
 *        insert "abab": creates a, ab, aba, abab   → 4 new nodes
 *        insert "bab" : creates b, ba, bab         → 3 new nodes
 *        insert "ab"  : path exists                → 0
 *        insert "b"   : path exists                → 0
 *        total = 7 ✔
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME      SPACE
 *   ───────────────────────────────  ────────  ───────────
 *   1. set of all substrings         O(n³)     O(n³) chars
 *   2. suffix trie, count new nodes  O(n²)     O(n² × 26) worst
 *   (suffix array / automaton do O(n log n) / O(n) — advanced)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Set of every substring ->  simple, heavy on memory
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
#include <unordered_set>
using namespace std;

int countDistinct(const string& s) {
    unordered_set<string> st;
    for (int i = 0; i < (int)s.size(); i++)
        for (int len = 1; i + len <= (int)s.size(); len++)
            st.insert(s.substr(i, len));
    return st.size();
}

int main() {

    cout << countDistinct("abab") << " " << countDistinct("aaa")
         << endl;                           // 7 3

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Suffix trie (BEST here) ->  every newly created node is a new substring
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
#include <vector>
#include <array>
using namespace std;

int countDistinct(const string& s) {
    vector<array<int, 26>> nxt(1);          // node 0 = root
    nxt[0].fill(0);
    int created = 0;
    for (int i = 0; i < (int)s.size(); i++) {   // insert suffix s[i..]
        int u = 0;
        for (int j = i; j < (int)s.size(); j++) {
            int k = s[j] - 'a';
            if (!nxt[u][k]) {
                nxt[u][k] = nxt.size();
                nxt.push_back({});
                nxt.back().fill(0);
                created++;                  // a substring never seen before
            }
            u = nxt[u][k];
        }
    }
    return created;
}

int main() {

    cout << countDistinct("abab") << " " << countDistinct("aaa") << " "
         << countDistinct("abcd") << endl;  // 7 3 10

    return 0;
}
