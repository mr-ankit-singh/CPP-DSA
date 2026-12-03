/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                     36.  IMPLEMENT TRIE (PREFIX TREE)                     ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Trie                        Source : LeetCode 208
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Build a class with:
 *        insert(word)       add a word
 *        search(word)       is this exact word stored?
 *        startsWith(prefix) does any word start with this prefix?
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        insert("apple")
 *        search("apple")   → true
 *        search("app")     → false   (only a prefix so far)
 *        startsWith("app") → true
 *        insert("app")
 *        search("app")     → true
 *
 *        after both inserts:
 *
 *            (root)
 *              │ a
 *             ( )
 *              │ p
 *             ( )
 *              │ p
 *             (*)   ◄── "app" ends here (isEnd = true)
 *              │ l
 *             ( )
 *              │ e
 *             (*)   ◄── "apple" ends here
 *
 *  How to identify  (WHICH TREE PATTERN?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "prefix", "starts with", "autocomplete", "dictionary of
 *    words", "word search with many words"
 *  ✔ Reason  : words that share a prefix share the SAME path in a
 *    trie, so a prefix check costs O(length), not O(number of words).
 *    A hash set can answer search() but NOT startsWith() quickly.
 *  ✔ Pattern : Trie (26-way tree of letters)
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         insert   search   startsWith
 *   ───────────────────────────────  ───────  ───────  ──────────────
 *   1. vector<string> + scan         O(1)     O(N*L)   O(N*L)
 *   2. set<string> + lower_bound     O(L log N) O(L log N) O(L log N)
 *   3. Trie  (best)                  O(L)     O(L)     O(L)
 *        N = number of words, L = word length
 */


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  set<string> + lower_bound ->  prefix check = first word >= prefix
│  ✔ A sorted set keeps words with the same prefix next to each other
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <set>
#include <string>
using namespace std;

class WordSet {
    set<string> s;
public:
    void insert(const string& w) { s.insert(w); }
    bool search(const string& w) const { return s.count(w); }
    bool startsWith(const string& p) const {
        auto it = s.lower_bound(p);
        return it != s.end() && it->compare(0, p.size(), p) == 0;
    }
};

int main() {

    WordSet t;
    t.insert("apple");
    cout << boolalpha << t.search("apple") << " " << t.search("app")
         << " " << t.startsWith("app") << endl;     // true false true
    t.insert("app");
    cout << t.search("app") << endl;                // true

    return 0;
}


/*
┌── Approach 3 ─────────────────────────────────────────────────────────────┐
│  Trie (BEST) ->  child[26] + isEnd, walk letter by letter
│  ✔ insert / search / startsWith all O(L)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
using namespace std;

class Trie {
    struct TrieNode {
        TrieNode* child[26] = {};
        bool isEnd = false;
    };
    TrieNode* root = new TrieNode();

    TrieNode* walk(const string& s) const {     // follow the letters
        TrieNode* cur = root;
        for (char c : s) {
            cur = cur->child[c - 'a'];
            if (!cur) return nullptr;
        }
        return cur;
    }

public:
    void insert(const string& w) {
        TrieNode* cur = root;
        for (char c : w) {
            int i = c - 'a';
            if (!cur->child[i]) cur->child[i] = new TrieNode();
            cur = cur->child[i];
        }
        cur->isEnd = true;
    }
    bool search(const string& w) const {
        TrieNode* n = walk(w);
        return n && n->isEnd;
    }
    bool startsWith(const string& p) const { return walk(p) != nullptr; }
};

int main() {

    Trie t;
    t.insert("apple");
    cout << boolalpha;
    cout << t.search("apple") << endl;      // true
    cout << t.search("app") << endl;        // false
    cout << t.startsWith("app") << endl;    // true
    t.insert("app");
    cout << t.search("app") << endl;        // true
    cout << t.startsWith("b") << endl;      // false

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Trie use case ->  autocomplete: all words with a given prefix
│  ✔ Walk to the prefix node, then DFS below it to collect words
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
#include <vector>
using namespace std;

struct TrieNode {
    TrieNode* child[26] = {};
    bool isEnd = false;
};

void insert(TrieNode* root, const string& w) {
    for (char c : w) {
        if (!root->child[c - 'a']) root->child[c - 'a'] = new TrieNode();
        root = root->child[c - 'a'];
    }
    root->isEnd = true;
}

void collect(TrieNode* n, string& cur, vector<string>& out) {
    if (n->isEnd) out.push_back(cur);
    for (int i = 0; i < 26; i++) {
        if (!n->child[i]) continue;
        cur.push_back('a' + i);             // choose
        collect(n->child[i], cur, out);
        cur.pop_back();                     // backtrack
    }
}

vector<string> suggest(TrieNode* root, string prefix) {
    for (char c : prefix) {
        root = root->child[c - 'a'];
        if (!root) return {};
    }
    vector<string> out;
    collect(root, prefix, out);
    return out;
}

int main() {

    TrieNode* root = new TrieNode();
    for (string w : {"car", "card", "care", "cat", "dog", "cart"})
        insert(root, w);

    for (auto& w : suggest(root, "car")) cout << w << " ";
    cout << endl;                           // car card care cart
    for (auto& w : suggest(root, "do")) cout << w << " ";
    cout << endl;                           // dog

    return 0;
}
