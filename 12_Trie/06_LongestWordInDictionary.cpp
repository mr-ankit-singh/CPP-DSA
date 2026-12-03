/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                      06.  LONGEST WORD IN DICTIONARY                      ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : DFS only through word-end nodes  Source : LeetCode 720
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Find the longest word that can be built ONE LETTER AT A TIME by
 *    other words in the list (every prefix is also a word). Ties →
 *    the lexicographically smallest.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        ["w","wo","wor","worl","world"]                    → "world"
 *        ["a","banana","app","appl","ap","apply","apple"]   → "apple"
 *
 *  How to identify  (WHY TRIE?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "every prefix must be a word"
 *  ✔ Reason  : in a trie, a word is buildable ⟺ EVERY node on its path
 *    is a word end (●). So DFS from the root, stepping only into
 *    children that are ●. The deepest node reached is the answer.
 *    Visiting children a → z gives the smallest word on ties.
 *
 *        a●
 *        ├─ p●
 *        │  └─ p●
 *        │     └─ l●
 *        │        ├─ e●   "apple"  depth 5  ← first deepest (e < y)
 *        │        └─ y●   "apply"  depth 5
 *        └─ ...
 *        b (not ●) → "banana" can't be built (no "b")
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME              SPACE
 *   ───────────────────────────────  ────────────────  ──────────
 *   1. sort + hash set of built      O(Σ L log N)      O(Σ L)
 *      words (shorter first)
 *   2. trie + DFS through ● nodes    O(Σ L)            O(Σ L × 26)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Sort, then a word is good if word minus last char is good
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
#include <unordered_set>
#include <algorithm>
using namespace std;

string longestWord(vector<string> words) {
    sort(words.begin(), words.end());       // shorter prefixes come first
    unordered_set<string> built = {""};
    string best;
    for (auto& w : words)
        if (built.count(w.substr(0, w.size() - 1))) {
            built.insert(w);
            if (w.size() > best.size()) best = w;   // sorted → smallest tie
        }
    return best;
}

int main() {

    cout << longestWord({"w", "wo", "wor", "worl", "world"}) << " "
         << longestWord({"a", "banana", "app", "appl", "ap", "apply", "apple"})
         << endl;                           // world apple

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Trie + DFS (BEST) ->  only step into children that end a word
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

void dfs(Node* u, string& path, string& best) {
    if (path.size() > best.size()) best = path;
    for (int k = 0; k < 26; k++)            // a → z: smallest first
        if (u->ch[k] && u->ch[k]->end) {
            path.push_back('a' + k);
            dfs(u->ch[k], path, best);
            path.pop_back();
        }
}

string longestWord(const vector<string>& words) {
    Node* root = new Node();
    for (auto& w : words) {
        Node* cur = root;
        for (char c : w) {
            if (!cur->ch[c - 'a']) cur->ch[c - 'a'] = new Node();
            cur = cur->ch[c - 'a'];
        }
        cur->end = true;
    }
    string path, best;
    dfs(root, path, best);
    return best;
}

int main() {

    cout << longestWord({"w", "wo", "wor", "worl", "world"}) << " "
         << longestWord({"a", "banana", "app", "appl", "ap", "apply", "apple"})
         << endl;                           // world apple

    return 0;
}
