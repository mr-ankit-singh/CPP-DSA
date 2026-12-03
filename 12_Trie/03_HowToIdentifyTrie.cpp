/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                    03.  HOW TO IDENTIFY A TRIE PROBLEM                    ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Signals  →  trie idea
 *  ────────────────────────────────────────────────────────────────────────────
 *   SIGNAL IN THE QUESTION                       TRIE IDEA
 *   ───────────────────────────────────────────  ──────────────────────
 *   "starts with", "prefix", autocomplete        walk the prefix
 *   "count words with prefix p"                  pass count per node
 *   replace a word with its shortest root        stop at the first ●
 *   wildcard '.' search                          DFS over all children
 *   find MANY words in a grid                    trie of words + DFS
 *   check the stream's latest letters against    trie of REVERSED words
 *   word endings (suffixes)
 *   distinct substrings                          trie of all suffixes
 *   maximise XOR with a value                    binary trie (bits)
 *   every prefix of a word must also be a word   walk, all nodes ●
 *   many lookups of dictionary words while       trie walk inside DP /
 *   scanning a string from a position            backtracking
 *
 *
 *  Trie or hash set?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Only whole-word lookups → unordered_set is simpler
 *  ✔ Prefix lookups, or "extend letter by letter and stop early" →
 *    trie (a hash set must re-hash every prefix from scratch)
 *
 *        checking s[i..j] for j = i, i+1, ... :
 *          hash set: build each substring → O(L²) per start
 *          trie    : move ONE node per new letter, stop at a dead end
 *                    → O(L) per start, often much less
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   TEMPLATES                                                               ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   NEED                         CODE
 *   ───────────────────────────  ──────────────────────────────────
 *   node                         Node* ch[26]; bool end;
 *   insert                       for c: if(!cur->ch[k]) new; move;
 *                                cur->end = true;
 *   walk prefix                  for c: cur = cur->ch[k]; if(!cur)
 *                                return null;
 *   DFS from a node              for k in 0..25: if (ch[k]) dfs(ch[k])
 *   wildcard                     if (c == '.') try all 26 children
 *   bit trie                     for b = 30..0: bit = x >> b & 1
 */


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Trie walk vs substrings ->  all dictionary words starting at index i
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
using namespace std;

struct Node { Node* ch[26] = {nullptr}; bool end = false; };

int main() {

    Node* root = new Node();
    for (string w : {"cat", "cats", "and", "sand", "dog"}) {
        Node* cur = root;
        for (char c : w) {
            if (!cur->ch[c - 'a']) cur->ch[c - 'a'] = new Node();
            cur = cur->ch[c - 'a'];
        }
        cur->end = true;
    }
    string s = "catsanddog";
    Node* cur = root;
    for (int j = 0; j < (int)s.size(); j++) {   // words starting at 0
        cur = cur->ch[s[j] - 'a'];
        if (!cur) break;                        // dead end → stop early
        if (cur->end) cout << s.substr(0, j + 1) << " ";
    }
    cout << endl;                           // cat cats

    return 0;
}
