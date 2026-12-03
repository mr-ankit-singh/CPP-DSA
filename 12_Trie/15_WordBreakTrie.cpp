/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                     15.  WORD BREAK  (DP + trie walk)                     ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : dp[i] = can s[i..] be split; trie gives words from i
 *  Source  : LeetCode 139
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Can s be split into a sequence of dictionary words (words can be
 *    reused)?
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        "leetcode",       ["leet","code"]                → true
 *        "applepenapple",  ["apple","pen"]                → true
 *        "catsandog",      ["cats","dog","sand","and","cat"] → false
 *
 *  How to identify  (WHY TRIE ON TOP OF DP?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ The DP (16_DP/14):  ok[i] = true if s[i..] can be split
 *        ok[n] = true
 *        ok[i] = some word w starts at i and ok[i + |w|]
 *  ✔ With a hash set we try EVERY end j and build s.substr(i, j-i)
 *    → O(n²) substrings, each O(n) to hash → O(n³)
 *  ✔ With a trie we walk from i letter by letter: each step is O(1),
 *    and we stop as soon as no word continues → O(n × L)
 *
 *        s = c a t s a n d o g      (from the right)
 *            0 1 2 3 4 5 6 7 8
 *
 *        i   words starting at i (trie walk)   ok[i]
 *        ─   ───────────────────────────────   ─────
 *        6   "dog" → ok[9] = T                   T
 *        5   n... no word                        F
 *        4   a n d → ok[7]? "og" F               F
 *        3   s a n d → ok[7] F                   F
 *        2   t... no word                        F
 *        1   a... no ("and" needs n at 2)        F
 *        0   "cat" → ok[3] F, "cats" → ok[4] F   F   → false ✔
 *
 *  Approaches  (n = |s|, L = longest word)
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME         SPACE
 *   ───────────────────────────────  ───────────  ──────────
 *   1. DP + hash set of words        O(n³)        O(n + dict)
 *   2. DP + trie walk  (best)        O(n × L)     O(n + dict×26)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  DP + hash set ->  try every end j for every start i
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
#include <unordered_set>
using namespace std;

bool wordBreak(const string& s, const vector<string>& dict) {
    unordered_set<string> words(dict.begin(), dict.end());
    int n = s.size();
    vector<bool> ok(n + 1, false);
    ok[n] = true;
    for (int i = n - 1; i >= 0; i--)
        for (int j = i + 1; j <= n && !ok[i]; j++)
            ok[i] = ok[j] && words.count(s.substr(i, j - i));
    return ok[0];
}

int main() {

    cout << wordBreak("leetcode", {"leet", "code"})
         << wordBreak("applepenapple", {"apple", "pen"})
         << wordBreak("catsandog", {"cats", "dog", "sand", "and", "cat"})
         << endl;                           // 110

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  DP + trie walk (BEST) ->  extend from i until the trie path dies
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
using namespace std;

struct Node {
    Node* ch[26] = {nullptr};
    bool end = false;
};

bool wordBreak(const string& s, const vector<string>& dict) {
    Node* root = new Node();
    for (auto& w : dict) {
        Node* cur = root;
        for (char c : w) {
            if (!cur->ch[c - 'a']) cur->ch[c - 'a'] = new Node();
            cur = cur->ch[c - 'a'];
        }
        cur->end = true;
    }
    int n = s.size();
    vector<bool> ok(n + 1, false);
    ok[n] = true;
    for (int i = n - 1; i >= 0; i--) {
        Node* cur = root;
        for (int j = i; j < n && !ok[i]; j++) {
            cur = cur->ch[s[j] - 'a'];
            if (!cur) break;                // no word continues
            if (cur->end && ok[j + 1]) ok[i] = true;
        }
    }
    return ok[0];
}

int main() {

    cout << wordBreak("leetcode", {"leet", "code"})
         << wordBreak("applepenapple", {"apple", "pen"})
         << wordBreak("catsandog", {"cats", "dog", "sand", "and", "cat"})
         << endl;                           // 110

    return 0;
}
