/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                         14.  STREAM OF CHARACTERS                         ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : trie of REVERSED words, walk the stream backwards  LC 1032
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Letters arrive one by one. After each letter, return true if some
 *    SUFFIX of the stream so far is a word from the list.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        words = ["cd", "f", "kl"]
 *        stream: a b c d e f g h i j k l
 *        answer: F F F T F T F F F F F T
 *                      ↑ "cd"  ↑ "f"        ↑ "kl"
 *
 *  How to identify  (WHY REVERSED TRIE?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "does the stream END with one of the words?"
 *  ✔ Reason  : a normal trie matches words from their START, but we
 *    know where the word must END (the newest letter). Reverse every
 *    word and insert it. Then walk the stream from the NEWEST letter
 *    backwards: we are matching reversed words from their start.
 *    Stop at the first ● (found) or a missing child (no word).
 *
 *        reversed words trie:  d─c●     f●     l─k●
 *
 *        stream so far   walk backwards        result
 *        ─────────────   ───────────────────   ──────
 *        a b c           'c' no child          false
 *        a b c d         d → c●                TRUE
 *        a b c d e       'e' no child          false
 *        ... k l         l → k●                TRUE
 *
 *  ✔ Only the last maxLen letters can matter → keep a bounded buffer
 *
 *  Approaches  (W words, L = max word length)
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME per letter   SPACE
 *   ───────────────────────────────  ────────────────  ──────────
 *   1. check every word's suffix     O(W × L)          O(stream)
 *   2. reversed trie  (best)         O(L)              O(Σ len × 26)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Check each word against the end of the stream
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
using namespace std;

class StreamChecker {
    vector<string> words;
    string stream;
public:
    StreamChecker(const vector<string>& w) : words(w) {}
    bool query(char c) {
        stream += c;
        for (auto& w : words)
            if (w.size() <= stream.size() &&
                stream.compare(stream.size() - w.size(), w.size(), w) == 0)
                return true;
        return false;
    }
};

int main() {

    StreamChecker sc({"cd", "f", "kl"});
    for (char c = 'a'; c <= 'l'; c++) cout << (sc.query(c) ? 'T' : 'F');
    cout << endl;                           // FFFTFTFFFFFT

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Reversed trie (BEST) ->  walk from the newest letter backwards
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

class StreamChecker {
    struct Node {
        Node* ch[26] = {nullptr};
        bool end = false;
    };
    Node* root = new Node();
    string stream;
    int maxLen = 0;
public:
    StreamChecker(const vector<string>& words) {
        for (auto& w : words) {
            maxLen = max(maxLen, (int)w.size());
            Node* cur = root;
            for (int i = w.size() - 1; i >= 0; i--) {   // reversed insert
                if (!cur->ch[w[i] - 'a']) cur->ch[w[i] - 'a'] = new Node();
                cur = cur->ch[w[i] - 'a'];
            }
            cur->end = true;
        }
    }
    bool query(char c) {
        stream += c;
        Node* cur = root;
        int stop = max(0, (int)stream.size() - maxLen);
        for (int i = stream.size() - 1; i >= stop; i--) {
            cur = cur->ch[stream[i] - 'a'];
            if (!cur) return false;
            if (cur->end) return true;
        }
        return false;
    }
};

int main() {

    StreamChecker sc({"cd", "f", "kl"});
    for (char c = 'a'; c <= 'l'; c++) cout << (sc.query(c) ? 'T' : 'F');
    cout << endl;                           // FFFTFTFFFFFT

    return 0;
}
