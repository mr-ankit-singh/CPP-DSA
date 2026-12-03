/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║              02.  TRIE IMPLEMENTATION  —  ALL THE OPERATIONS              ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Two ways to store children
 *  ────────────────────────────────────────────────────────────────────────────
 *   WAY                      PROS                       CONS
 *   ───────────────────────  ─────────────────────────  ────────────────
 *   Node* child[26]          O(1) jump, simple, fast    26 pointers per
 *                                                       node (memory)
 *   unordered_map<char,Node*> any alphabet, small       slower (hashing)
 *                            memory for sparse tries
 *   vector<array<int,26>>    pool of nodes, no new /    fixed alphabet
 *   (index-based)            delete, cache friendly
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  INSERT  "cart"  into a trie that has "car"                          ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        char   node exists?    action
 *        ────   ────────────    ─────────────────────────
 *         c     yes             move
 *         a     yes             move
 *         r     yes             move
 *         t     no              create node, move
 *        end                    mark isEnd = true
 *
 *        (root)─c─a─r●          (root)─c─a─r●─t●
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  COUNTS  —  answer "how many words?" questions                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        prefixCount  at a node = how many inserted words PASS through
 *        endCount     at a node = how many inserted words END here
 *
 *        insert "app", "apple", "app":
 *
 *        node    a   ap   app   appl   apple
 *        pass    3    3    3      1       1
 *        end     0    0    2      0       1
 *
 *        countWordsEqualTo("app")     = end at "app"   = 2
 *        countWordsStartingWith("ap") = pass at "ap"   = 3
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  ERASE  —  undo an insert                                            ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        walk the word, decrease pass on every node, decrease end at
 *        the last node. (Nodes are kept; a node with pass == 0 is
 *        "dead" and behaves as missing.)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   4)  COMPLEXITY                                                          ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        insert / search / startsWith / erase:  O(L) time
 *        memory: O(total letters × 26) for array children
 */


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Pointer trie with counts ->  insert, search, startsWith, counts, erase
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
            if (!cur || cur->pass == 0) return nullptr;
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
    bool search(const string& w) { return countEqual(w) > 0; }
    bool startsWith(const string& p) { return walk(p) != nullptr; }
    int countEqual(const string& w) {
        Node* n = walk(w);
        return n ? n->end : 0;
    }
    int countPrefix(const string& p) {
        Node* n = walk(p);
        return n ? n->pass : 0;
    }
    void erase(const string& w) {           // assumes w was inserted
        if (countEqual(w) == 0) return;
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
    t.insert("app"); t.insert("apple"); t.insert("app");
    cout << t.search("app") << t.search("ap") << t.startsWith("ap") << endl;
    // 101
    cout << t.countEqual("app") << " " << t.countPrefix("ap") << endl;  // 2 3
    t.erase("apple");
    cout << t.startsWith("appl") << " " << t.countPrefix("ap") << endl; // 0 2

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Index-based trie ->  vector of nodes, no pointers
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
#include <vector>
#include <array>
using namespace std;

struct Trie {
    vector<array<int, 26>> nxt{{}};         // node 0 = root, 0 = "none"
    vector<bool> isEnd{false};
    void insert(const string& w) {
        int u = 0;
        for (char c : w) {
            int k = c - 'a';
            if (!nxt[u][k]) {
                nxt[u][k] = nxt.size();
                nxt.push_back({});
                isEnd.push_back(false);
            }
            u = nxt[u][k];
        }
        isEnd[u] = true;
    }
    bool search(const string& w) {
        int u = 0;
        for (char c : w) if (!(u = nxt[u][c - 'a'])) return false;
        return isEnd[u];
    }
};

int main() {

    Trie t;
    for (string w : {"car", "cat", "cart"}) t.insert(w);
    cout << t.search("cart") << t.search("ca") << " nodes=" << t.nxt.size()
         << endl;                           // 10 nodes=6

    return 0;
}
