/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║             09.  ★ SEARCH SUGGESTIONS SYSTEM  (autocomplete)              ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : trie node keeps its top 3 words  Source : LeetCode 1268
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ After typing each letter of searchWord, suggest at most 3
 *    products that start with the typed prefix, in lexicographic order.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        products = ["mobile","mouse","moneypot","monitor","mousepad"]
 *        searchWord = "mouse"
 *
 *        typed   suggestions
 *        ─────   ─────────────────────────────
 *        m       mobile, moneypot, monitor
 *        mo      mobile, moneypot, monitor
 *        mou     mouse, mousepad
 *        mous    mouse, mousepad
 *        mouse   mouse, mousepad
 *
 *  How to identify  (WHY TRIE?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : autocomplete, "top k words with this prefix"
 *  ✔ Trie way: SORT the products first, then insert. While inserting,
 *    push the word into the list of every node on its path, but keep
 *    at most 3. Because words come in sorted order, each node keeps
 *    exactly its 3 smallest words. A query = walk + read the list.
 *
 *        node "mo"  : [mobile, moneypot, monitor]   (mouse came later,
 *        node "mou" : [mouse, mousepad]              list was full)
 *
 *  ✔ Binary search way: in the sorted list, all words with prefix p
 *    are CONTIGUOUS and start at lower_bound(p). Take the next 3 that
 *    still start with p.
 *
 *        sorted: mobile moneypot monitor mouse mousepad
 *        lower_bound("mou") ──────────────────┘ → mouse, mousepad
 *
 *  Approaches  (N products, L = searchWord length)
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME                    SPACE
 *   ───────────────────────────────  ──────────────────────  ─────────
 *   1. scan all for each prefix      O(L × N × L)            O(1)
 *   2. sort + lower_bound            O(N log N + L log N)    O(1)
 *   3. sort + trie with top-3 lists  O(N log N + Σ len)      O(Σ len)
 */


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Sort + lower_bound ->  prefix block is contiguous
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

vector<vector<string>> suggested(vector<string> p, const string& word) {
    sort(p.begin(), p.end());
    vector<vector<string>> res;
    string pre;
    for (char c : word) {
        pre += c;
        auto it = lower_bound(p.begin(), p.end(), pre);
        vector<string> cur;
        for (; it != p.end() && cur.size() < 3; ++it) {
            if (it->compare(0, pre.size(), pre) != 0) break;
            cur.push_back(*it);
        }
        res.push_back(cur);
    }
    return res;
}

int main() {

    auto r = suggested({"mobile", "mouse", "moneypot", "monitor", "mousepad"},
                       "mouse");
    for (auto& v : r) {
        for (auto& s : v) cout << s << " ";
        cout << "| ";
    }
    cout << endl;
    // mobile moneypot monitor | mobile moneypot monitor | mouse mousepad |
    // mouse mousepad | mouse mousepad |

    return 0;
}


/*
┌── Approach 3 ─────────────────────────────────────────────────────────────┐
│  Trie with top-3 list per node ->  insert sorted words
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

struct Node {
    Node* ch[26] = {nullptr};
    vector<string> top;                     // up to 3 smallest words
};

vector<vector<string>> suggested(vector<string> p, const string& word) {
    sort(p.begin(), p.end());
    Node* root = new Node();
    for (auto& w : p) {
        Node* cur = root;
        for (char c : w) {
            if (!cur->ch[c - 'a']) cur->ch[c - 'a'] = new Node();
            cur = cur->ch[c - 'a'];
            if (cur->top.size() < 3) cur->top.push_back(w);
        }
    }
    vector<vector<string>> res;
    Node* cur = root;
    for (char c : word) {
        cur = cur ? cur->ch[c - 'a'] : nullptr;     // stays null once lost
        res.push_back(cur ? cur->top : vector<string>{});
    }
    return res;
}

int main() {

    auto r = suggested({"havana"}, "tatiana");
    cout << r.size() << " " << r[0].size() << endl;     // 7 0
    r = suggested({"mobile", "mouse", "moneypot", "monitor", "mousepad"},
                  "mouse");
    for (auto& s : r[2]) cout << s << " ";
    cout << endl;                           // mouse mousepad

    return 0;
}
