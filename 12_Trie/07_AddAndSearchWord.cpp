/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║            07.  ★ DESIGN ADD AND SEARCH WORDS  ('.' wildcard)             ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : trie + DFS on '.'  Source : LeetCode 211
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ addWord(word); search(word) where '.' matches ANY one letter
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        addWord bad, dad, mad
 *        search("pad") → false     search("bad") → true
 *        search(".ad") → true      search("b..") → true
 *
 *  How to identify  (WHY TRIE + DFS?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : dictionary + wildcard characters
 *  ✔ Reason  : a normal letter → follow ONE child. A '.' → we don't
 *    know which letter, so try EVERY existing child (branch out).
 *    The trie keeps the branching small: only real prefixes exist.
 *
 *              (root)
 *            /   |   \
 *           b    d    m
 *           │    │    │
 *           a    a    a
 *           │    │    │
 *           d●   d●   d●
 *
 *        search(".ad"):
 *          '.' → try b, d, m
 *            b → 'a' ✔ → 'd' ✔ ● → TRUE (stop at the first success)
 *
 *        search("b.x"):
 *          'b' → b,  '.' → a,  'x' → no child → false
 *
 *  Approaches  (L = word length)
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         add     search
 *   ───────────────────────────────  ──────  ──────────────────────
 *   1. list of words, match each     O(1)    O(N × L)
 *   2. trie + DFS  (best)            O(L)    O(L) without dots,
 *                                            O(26^dots × L) worst
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Store all words ->  compare char by char ('.' matches anything)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
#include <vector>
using namespace std;

class WordDictionary {
    vector<string> words;
public:
    void addWord(const string& w) { words.push_back(w); }
    bool search(const string& p) {
        for (auto& w : words) {
            if (w.size() != p.size()) continue;
            bool ok = true;
            for (int i = 0; i < (int)p.size() && ok; i++)
                ok = (p[i] == '.' || p[i] == w[i]);
            if (ok) return true;
        }
        return false;
    }
};

int main() {

    WordDictionary d;
    d.addWord("bad"); d.addWord("dad"); d.addWord("mad");
    cout << d.search("pad") << d.search("bad") << d.search(".ad")
         << d.search("b..") << endl;        // 0111

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Trie + DFS (BEST) ->  '.' tries all children
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
using namespace std;

class WordDictionary {
    struct Node {
        Node* ch[26] = {nullptr};
        bool end = false;
    };
    Node* root = new Node();

    bool dfs(Node* u, const string& p, int i) {
        if (i == (int)p.size()) return u->end;
        if (p[i] == '.') {
            for (int k = 0; k < 26; k++)
                if (u->ch[k] && dfs(u->ch[k], p, i + 1)) return true;
            return false;
        }
        Node* nx = u->ch[p[i] - 'a'];
        return nx && dfs(nx, p, i + 1);
    }

public:
    void addWord(const string& w) {
        Node* cur = root;
        for (char c : w) {
            if (!cur->ch[c - 'a']) cur->ch[c - 'a'] = new Node();
            cur = cur->ch[c - 'a'];
        }
        cur->end = true;
    }
    bool search(const string& p) { return dfs(root, p, 0); }
};

int main() {

    WordDictionary d;
    d.addWord("bad"); d.addWord("dad"); d.addWord("mad");
    cout << d.search("pad") << d.search("bad") << d.search(".ad")
         << d.search("b..") << d.search("b.x") << d.search("...")
         << d.search("..") << endl;         // 0111010

    return 0;
}
