/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                            08.  REPLACE WORDS                             ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : stop at the first word end (shortest root)  Source : LC 648
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ dictionary of "roots". In the sentence, replace every word that
 *    starts with a root by the SHORTEST such root.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        roots    = ["cat", "bat", "rat"]
 *        sentence = "the cattle was rattled by the battery"
 *        → "the cat was rat by the bat"
 *
 *  How to identify  (WHY TRIE?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "replace with the shortest prefix from a dictionary"
 *  ✔ Reason  : walk the word letter by letter in the trie of roots;
 *    the FIRST ● we meet is the shortest root. A missing child →
 *    no root → keep the word.
 *
 *        roots trie:  c─a─t●   b─a─t●   r─a─t●
 *
 *        word       walk                         result
 *        ────────   ──────────────────────────   ───────
 *        the        't' no child                 the
 *        cattle     c → a → t● stop              cat
 *        was        'w' no child                 was
 *        rattled    r → a → t● stop              rat
 *        battery    b → a → t● stop              bat
 *
 *  Approaches  (W words in the sentence, L = word length)
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME              SPACE
 *   ───────────────────────────────  ────────────────  ──────
 *   1. hash set, test every prefix   O(W × L²)         O(Σ roots)
 *   2. trie walk  (best)             O(W × L)          O(Σ roots × 26)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Hash set of roots ->  try prefixes from short to long
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
#include <sstream>
#include <vector>
#include <unordered_set>
using namespace std;

string replaceWords(const vector<string>& dict, const string& sentence) {
    unordered_set<string> roots(dict.begin(), dict.end());
    stringstream ss(sentence);
    string w, res;
    while (ss >> w) {
        string out = w;
        for (int len = 1; len <= (int)w.size(); len++)
            if (roots.count(w.substr(0, len))) {
                out = w.substr(0, len);         // shortest root wins
                break;
            }
        res += (res.empty() ? "" : " ") + out;
    }
    return res;
}

int main() {

    cout << replaceWords({"cat", "bat", "rat"},
                         "the cattle was rattled by the battery") << endl;
    // the cat was rat by the bat

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Trie (BEST) ->  first word end on the path = shortest root
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
#include <sstream>
#include <vector>
using namespace std;

struct Node {
    Node* ch[26] = {nullptr};
    bool end = false;
};

string replaceWords(const vector<string>& dict, const string& sentence) {
    Node* root = new Node();
    for (auto& r : dict) {
        Node* cur = root;
        for (char c : r) {
            if (!cur->ch[c - 'a']) cur->ch[c - 'a'] = new Node();
            cur = cur->ch[c - 'a'];
        }
        cur->end = true;
    }
    stringstream ss(sentence);
    string w, res;
    while (ss >> w) {
        Node* cur = root;
        string out = w;
        for (int i = 0; i < (int)w.size(); i++) {
            cur = cur->ch[w[i] - 'a'];
            if (!cur) break;                        // no root here
            if (cur->end) { out = w.substr(0, i + 1); break; }
        }
        res += (res.empty() ? "" : " ") + out;
    }
    return res;
}

int main() {

    cout << replaceWords({"cat", "bat", "rat"},
                         "the cattle was rattled by the battery") << endl;
    // the cat was rat by the bat
    cout << replaceWords({"a", "b", "c"}, "aadsfasf absbs bbab cadsfafs")
         << endl;                           // a a b c

    return 0;
}
