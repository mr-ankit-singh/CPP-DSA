/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                           10.  ★ WORD SEARCH II                           ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : grid DFS guided by a trie of the words  Source : LC 212
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Grid of letters + a list of words. Return all words that can be
 *    formed by a path of ADJACENT cells (up/down/left/right), each cell
 *    used at most once per word.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        o a a n
 *        e t a e        words = ["oath","pea","eat","rain"]
 *        i h k r        → ["eat", "oath"]
 *        i f l v
 *
 *  How to identify  (WHY TRIE?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : find MANY words in one grid
 *  ✔ Brute   : run Word Search I (08_Recursion/20) once per word
 *    → W × (R·C × 4^L) ✘
 *  ✔ Reason  : put all words in a trie and do ONE DFS from every cell.
 *    The DFS carries the current trie node:
 *        - next cell's letter not a child → that path matches no word
 *          → STOP (prunes almost everything)
 *        - reached a node with a word → record it (then clear it so it
 *          isn't reported twice)
 *
 *        path from (0,0):  o → a → t → h
 *        trie:             o → a → t → h●  "oath" found ✔
 *
 *        from (0,0) going down to 'e':  "oe" is not a prefix of any
 *        word → the DFS stops right away
 *
 *  ✔ Extra pruning: after a word is found, remove leaf nodes that have
 *    no more words below (keeps the trie small)
 *
 *  Approaches  (W words, R × C grid, L = max word length)
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME
 *   ───────────────────────────────  ──────────────────────────────
 *   1. Word Search I for each word   O(W × R × C × 4^L)
 *   2. one DFS with a trie (best)    O(R × C × 4^L) worst, much less
 *                                    in practice thanks to pruning
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Backtracking per word ->  simple, slow for many words
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

bool dfs(vector<vector<char>>& b, const string& w, int i, int r, int c) {
    if (i == (int)w.size()) return true;
    if (r < 0 || c < 0 || r >= (int)b.size() || c >= (int)b[0].size()
        || b[r][c] != w[i]) return false;
    char save = b[r][c];
    b[r][c] = '#';                          // mark used
    bool ok = dfs(b, w, i + 1, r + 1, c) || dfs(b, w, i + 1, r - 1, c) ||
              dfs(b, w, i + 1, r, c + 1) || dfs(b, w, i + 1, r, c - 1);
    b[r][c] = save;
    return ok;
}

vector<string> findWords(vector<vector<char>> b, const vector<string>& words) {
    vector<string> res;
    for (auto& w : words) {
        bool found = false;
        for (int r = 0; r < (int)b.size() && !found; r++)
            for (int c = 0; c < (int)b[0].size() && !found; c++)
                found = dfs(b, w, 0, r, c);
        if (found) res.push_back(w);
    }
    sort(res.begin(), res.end());
    return res;
}

int main() {

    vector<vector<char>> b = {{'o', 'a', 'a', 'n'}, {'e', 't', 'a', 'e'},
                              {'i', 'h', 'k', 'r'}, {'i', 'f', 'l', 'v'}};
    for (auto& w : findWords(b, {"oath", "pea", "eat", "rain"}))
        cout << w << " ";
    cout << endl;                           // eat oath

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Trie + one DFS (BEST) ->  the trie node travels with the DFS
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

struct Node {
    Node* ch[26] = {nullptr};
    string word;                            // non-empty = a word ends here
};

void dfs(vector<vector<char>>& b, int r, int c, Node* u, vector<string>& res) {
    if (r < 0 || c < 0 || r >= (int)b.size() || c >= (int)b[0].size()) return;
    char ch = b[r][c];
    if (ch == '#' || !u->ch[ch - 'a']) return;     // used, or no word here
    u = u->ch[ch - 'a'];
    if (!u->word.empty()) {
        res.push_back(u->word);
        u->word.clear();                    // report once
    }
    b[r][c] = '#';
    dfs(b, r + 1, c, u, res); dfs(b, r - 1, c, u, res);
    dfs(b, r, c + 1, u, res); dfs(b, r, c - 1, u, res);
    b[r][c] = ch;
}

vector<string> findWords(vector<vector<char>> b, const vector<string>& words) {
    Node* root = new Node();
    for (auto& w : words) {
        Node* cur = root;
        for (char c : w) {
            if (!cur->ch[c - 'a']) cur->ch[c - 'a'] = new Node();
            cur = cur->ch[c - 'a'];
        }
        cur->word = w;
    }
    vector<string> res;
    for (int r = 0; r < (int)b.size(); r++)
        for (int c = 0; c < (int)b[0].size(); c++) dfs(b, r, c, root, res);
    sort(res.begin(), res.end());
    return res;
}

int main() {

    vector<vector<char>> b = {{'o', 'a', 'a', 'n'}, {'e', 't', 'a', 'e'},
                              {'i', 'h', 'k', 'r'}, {'i', 'f', 'l', 'v'}};
    for (auto& w : findWords(b, {"oath", "pea", "eat", "rain"}))
        cout << w << " ";
    cout << endl;                           // eat oath
    vector<vector<char>> b2 = {{'a', 'b'}, {'c', 'd'}};
    for (auto& w : findWords(b2, {"abdc", "abcd", "acdb", "ab"}))
        cout << w << " ";
    cout << endl;                           // ab abdc acdb

    return 0;
}
