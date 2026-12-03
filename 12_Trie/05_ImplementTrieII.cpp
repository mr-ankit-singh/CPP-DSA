/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                 05.  IMPLEMENT TRIE II  (counts + erase)                  ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : pass / end counters per node  Source : LC 1804 / Coding Ninjas
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ insert(word), countWordsEqualTo(word), countWordsStartingWith(p),
 *    erase(word). Duplicates are allowed.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        insert apple, insert apple
 *        countWordsEqualTo("apple")    → 2
 *        countWordsStartingWith("app") → 2
 *        erase apple
 *        countWordsEqualTo("apple")    → 1
 *        countWordsStartingWith("app") → 1
 *        erase apple
 *        countWordsStartingWith("app") → 0
 *
 *  How to identify  (WHY COUNTERS?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "how many words equal / start with", with deletions
 *  ✔ Reason  : store at every node
 *        pass = number of words going THROUGH this node
 *        end  = number of words ENDING at this node
 *    insert: pass++ on every node of the path, end++ at the last node
 *    erase : pass-- and end-- the same way
 *
 *        insert "apple" ×2, "app" ×1
 *
 *        node   a   ap   app   appl   apple
 *        pass   3    3     3      2       2
 *        end    0    0     1      0       2
 *
 *        countWordsStartingWith("app") = pass(app) = 3
 *        countWordsEqualTo("app")      = end(app)  = 1
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         equal     startsWith   erase
 *   ───────────────────────────────  ────────  ───────────  ──────
 *   1. hash map word → count         O(L)      O(N × L)     O(L)
 *   2. trie with pass / end (best)   O(L)      O(L)         O(L)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Hash map of counts ->  startsWith must scan every word
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
#include <unordered_map>
using namespace std;

class Trie {
    unordered_map<string, int> cnt;
public:
    void insert(const string& w) { cnt[w]++; }
    int countWordsEqualTo(const string& w) {
        auto it = cnt.find(w);
        return it == cnt.end() ? 0 : it->second;
    }
    int countWordsStartingWith(const string& p) {
        int total = 0;
        for (auto& [w, c] : cnt)
            if (w.compare(0, p.size(), p) == 0) total += c;
        return total;
    }
    void erase(const string& w) { if (--cnt[w] == 0) cnt.erase(w); }
};

int main() {

    Trie t;
    t.insert("apple"); t.insert("apple");
    cout << t.countWordsEqualTo("apple") << t.countWordsStartingWith("app");
    t.erase("apple");
    cout << t.countWordsEqualTo("apple") << t.countWordsStartingWith("app");
    t.erase("apple");
    cout << t.countWordsStartingWith("app") << endl;    // 22110

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Trie with pass / end counters (BEST)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
using namespace std;

class Trie {
    struct Node {
        Node* child[26] = {nullptr};
        int pass = 0, end = 0;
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
            cur->pass++;
        }
        cur->end++;
    }
    int countWordsEqualTo(const string& w) {
        Node* n = walk(w);
        return n ? n->end : 0;
    }
    int countWordsStartingWith(const string& p) {
        Node* n = walk(p);
        return n ? n->pass : 0;
    }
    void erase(const string& w) {
        if (countWordsEqualTo(w) == 0) return;      // not present
        Node* cur = root;
        for (char c : w) {
            cur = cur->child[c - 'a'];
            cur->pass--;
        }
        cur->end--;
    }
};

int main() {

    Trie t;
    t.insert("apple"); t.insert("apple");
    cout << t.countWordsEqualTo("apple") << t.countWordsStartingWith("app");
    t.erase("apple");
    cout << t.countWordsEqualTo("apple") << t.countWordsStartingWith("app");
    t.erase("apple");
    cout << t.countWordsStartingWith("app") << endl;    // 22110

    return 0;
}
