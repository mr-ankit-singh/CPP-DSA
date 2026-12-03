/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                        01.  TRIE  —  INTRODUCTION                         ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  The picture  (words: "car", "cat", "cart", "dog")
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *                     (root)
 *                    /      \
 *                   c        d
 *                   │        │
 *                   a        o
 *                  / \       │
 *                 r●  t●     g●          ● = a word ENDS here
 *                 │
 *                 t●
 *
 *  ✔ Each EDGE is a letter. A path from the root spells a prefix.
 *  ✔ "car", "cat", "cart" share the path c → a. Shared prefixes are
 *    stored ONCE.
 *  ✔ ● (isEnd) is needed: "car" is a word, but "ca" is not — both are
 *    paths in the trie.
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  THE THREE BASIC QUESTIONS                                           ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   QUERY             WALK                              ANSWER
 *   ────────────────  ────────────────────────────────  ──────────────────
 *   search("car")     c → a → r, node exists, isEnd ●   true
 *   search("ca")      c → a, node exists, not isEnd     false
 *   startsWith("ca")  c → a, node exists                true (no ● needed)
 *   search("cow")     c → (no 'o' child)                false
 *
 *  ✔ Each query costs O(L) where L = length of the word — it does NOT
 *    depend on how many words are stored.
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  TRIE vs OTHER STRUCTURES                                            ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   STRUCTURE         search word   words with prefix p     memory
 *   ───────────────   ───────────   ─────────────────────   ──────────
 *   unordered_set     O(L) avg      O(N × L) scan all ✘     small
 *   sorted vector     O(L log N)    O(L log N) + output     small
 *                                   (lower_bound range)
 *   trie              O(L)          O(L) + output ✔         larger
 *                                                           (26 per node)
 *
 *  ✔ Pick a trie when the question is about PREFIXES, or you must walk
 *    letter by letter and stop early (word search, word break)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  NODE LAYOUT IN MEMORY                                               ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        struct Node {
 *            Node* child[26];     // child['c' - 'a'] = next node
 *            bool isEnd;          // a word finishes here
 *        };
 *
 *        node for "ca":
 *        child:  a b c d ... r s t ... z
 *                - - - - ... ● - ● ... -      (● = pointer, - = null)
 *                              │   │
 *                         node"car" node"cat"
 */


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Smallest working trie ->  insert 4 words, run the table's queries
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
using namespace std;

struct Node {
    Node* child[26] = {nullptr};
    bool isEnd = false;
};

Node* root = new Node();

void insert(const string& w) {
    Node* cur = root;
    for (char c : w) {
        if (!cur->child[c - 'a']) cur->child[c - 'a'] = new Node();
        cur = cur->child[c - 'a'];
    }
    cur->isEnd = true;
}

Node* walk(const string& p) {               // node at the end of p, or null
    Node* cur = root;
    for (char c : p) {
        cur = cur->child[c - 'a'];
        if (!cur) return nullptr;
    }
    return cur;
}

int main() {

    for (string w : {"car", "cat", "cart", "dog"}) insert(w);
    Node* a = walk("car");
    Node* b = walk("ca");
    cout << (a && a->isEnd) << " " << (b && b->isEnd) << " "
         << (b != nullptr) << " " << (walk("cow") != nullptr) << endl;
    // 1 0 1 0

    return 0;
}
