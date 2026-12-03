/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                            12.  MAP SUM PAIRS                             ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : each node stores the sum below it  Source : LeetCode 677
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ insert(key, val): set key's value (overwrite if it exists)
 *  ✔ sum(prefix): total value of all keys starting with prefix
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        insert("apple", 3);  sum("ap") → 3
 *        insert("app", 2);    sum("ap") → 5
 *        insert("apple", 5);  sum("ap") → 7     (apple overwritten)
 *
 *  How to identify  (WHY NODE SUMS?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "aggregate (sum / count) over all words with a prefix"
 *  ✔ Reason  : keep score at every node = sum of values of keys that
 *    pass through it. insert adds delta = new value - old value along
 *    the path (a hash map remembers old values). sum = score at the
 *    prefix node.
 *
 *        after apple=3, app=2:
 *
 *        node    a   ap   app   appl   apple
 *        score   5    5     5      3       3
 *
 *        insert apple=5 → delta = 5 - 3 = +2 along a,p,p,l,e
 *        node    a   ap   app   appl   apple
 *        score   7    7     7      5       5     sum("ap") = 7 ✔
 *
 *  Approaches  (N keys, L = key length)
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         insert   sum
 *   ───────────────────────────────  ───────  ─────────
 *   1. hash map, scan on sum         O(L)     O(N × L)
 *   2. trie with node scores (best)  O(L)     O(L)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Hash map ->  sum scans every key
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
#include <unordered_map>
using namespace std;

class MapSum {
    unordered_map<string, int> m;
public:
    void insert(const string& k, int v) { m[k] = v; }
    int sum(const string& p) {
        int s = 0;
        for (auto& [k, v] : m) if (k.compare(0, p.size(), p) == 0) s += v;
        return s;
    }
};

int main() {

    MapSum ms;
    ms.insert("apple", 3); cout << ms.sum("ap") << " ";
    ms.insert("app", 2);   cout << ms.sum("ap") << " ";
    ms.insert("apple", 5); cout << ms.sum("ap") << endl;    // 3 5 7

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Trie with node scores (BEST) ->  add the delta along the path
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
#include <unordered_map>
using namespace std;

class MapSum {
    struct Node {
        Node* ch[26] = {nullptr};
        int score = 0;
    };
    Node* root = new Node();
    unordered_map<string, int> val;
public:
    void insert(const string& k, int v) {
        int delta = v - (val.count(k) ? val[k] : 0);
        val[k] = v;
        Node* cur = root;
        for (char c : k) {
            if (!cur->ch[c - 'a']) cur->ch[c - 'a'] = new Node();
            cur = cur->ch[c - 'a'];
            cur->score += delta;
        }
    }
    int sum(const string& p) {
        Node* cur = root;
        for (char c : p) {
            cur = cur->ch[c - 'a'];
            if (!cur) return 0;
        }
        return cur->score;
    }
};

int main() {

    MapSum ms;
    ms.insert("apple", 3); cout << ms.sum("ap") << " ";
    ms.insert("app", 2);   cout << ms.sum("ap") << " ";
    ms.insert("apple", 5); cout << ms.sum("ap") << " " << ms.sum("b") << endl;
    // 3 5 7 0

    return 0;
}
