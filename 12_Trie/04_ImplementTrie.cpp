/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                           04.  ★ IMPLEMENT TRIE                           ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : basic trie  Source : LeetCode 208
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Implement insert(word), search(word) (whole word) and
 *    startsWith(prefix)
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        insert("apple")
 *        search("apple")   → true
 *        search("app")     → false
 *        startsWith("app") → true
 *        insert("app")
 *        search("app")     → true
 *
 *  How to identify  (WHY TRIE?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "startsWith / prefix" queries mixed with inserts
 *  ✔ Reason  : a hash set can answer search fast, but startsWith would
 *    need to scan every word (or store every prefix = lots of memory).
 *    The trie answers both by walking ≤ L nodes.
 *
 *        after insert("apple"), insert("app"):
 *
 *        (root) ─ a ─ p ─ p● ─ l ─ e●
 *
 *        query              walk            node   isEnd   answer
 *        ─────────────────  ──────────────  ─────  ──────  ──────
 *        search("app")      a, p, p         ✔      ●       true
 *        search("appl")     a, p, p, l      ✔      -       false
 *        startsWith("ap")   a, p            ✔      (any)   true
 *        search("b")        no 'b' child    ✘              false
 *
 *  Approaches  (L = word length, N = words)
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         insert    search   startsWith
 *   ───────────────────────────────  ────────  ───────  ──────────
 *   1. set of words + set of ALL     O(L²)     O(L)     O(L)
 *      prefixes (memory heavy)
 *   2. trie  (best)                  O(L)      O(L)     O(L)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Two hash sets ->  words, and every prefix of every word
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
#include <unordered_set>
using namespace std;

class Trie {
    unordered_set<string> words, prefixes;
public:
    void insert(const string& w) {
        words.insert(w);
        for (int len = 1; len <= (int)w.size(); len++)
            prefixes.insert(w.substr(0, len));          // O(L²) work
    }
    bool search(const string& w) { return words.count(w); }
    bool startsWith(const string& p) { return prefixes.count(p); }
};

int main() {

    Trie t;
    t.insert("apple");
    cout << t.search("apple") << t.search("app") << t.startsWith("app");
    t.insert("app");
    cout << t.search("app") << endl;        // 1011

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Trie (BEST) ->  26 children + isEnd
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
using namespace std;

class Trie {
    struct Node {
        Node* child[26] = {nullptr};
        bool isEnd = false;
    };
    Node* root = new Node();

    Node* walk(const string& s) {
        Node* cur = root;
        for (char c : s) {
            cur = cur->child[c - 'a'];
            if (!cur) return nullptr;
        }
        return cur;
    }

public:
    void insert(const string& w) {
        Node* cur = root;
        for (char c : w) {
            if (!cur->child[c - 'a']) cur->child[c - 'a'] = new Node();
            cur = cur->child[c - 'a'];
        }
        cur->isEnd = true;
    }
    bool search(const string& w) {
        Node* n = walk(w);
        return n && n->isEnd;
    }
    bool startsWith(const string& p) { return walk(p) != nullptr; }
};

int main() {

    Trie t;
    t.insert("apple");
    cout << t.search("apple") << t.search("app") << t.startsWith("app");
    t.insert("app");
    cout << t.search("app") << t.search("appl") << t.startsWith("b") << endl;
    // 101100

    return 0;
}
