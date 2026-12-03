/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║           SPECIAL TREES  —  N-ARY, TRIE, SEGMENT TREE, FENWICK            ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Why this file?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Not every tree is a binary tree. Some problems need a tree with
 *    a special job:
 *
 *   TREE             JOB                               EXAMPLE
 *   ───────────────  ────────────────────────────────  ────────────────
 *   N-ary tree       any number of children            folders, org chart
 *   Trie             store words letter by letter      autocomplete
 *   Segment tree     range query + point update        range sum / min
 *   Fenwick (BIT)    prefix sum + point update         running totals
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  N-ARY TREE                                                          ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Node has a vector of children
 *
 *                   1
 *               /   |   \
 *              2    3    4
 *             / \        |
 *            5   6       7
 *
 *        struct Node { int val; vector<Node*> children; };
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  TRIE  (prefix tree)                                                 ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Each edge is a LETTER. A path from root spells a word prefix.
 *  ✔ isEnd marks where a complete word finishes.
 *
 *        words: "car", "cat", "cart", "dog"
 *
 *                    (root)
 *                    /    \
 *                   c      d
 *                   |      |
 *                   a      o
 *                  / \     |
 *                 r*  t*   g*          * = isEnd (a word ends here)
 *                 |
 *                 t*
 *
 *  ✔ insert / search / startsWith  → O(length of word)
 *    (does NOT depend on how many words are stored!)
 *  ✔ Use: autocomplete, spell check, IP routing, word games
 *  ✘ Uses a lot of memory (26 pointers per node)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  SEGMENT TREE                                                        ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Each node stores the answer (sum / min / max) for a RANGE.
 *    Root = whole array, children = left half and right half.
 *
 *        arr = [2, 1, 5, 3]          (index 0..3)
 *
 *                      [0..3] sum=11
 *                     /             \
 *              [0..1] sum=3      [2..3] sum=8
 *              /      \           /      \
 *          [0]=2    [1]=1     [2]=5    [3]=3
 *
 *        query sum(1..3): uses [1]=1 + [2..3]=8 → 9   (only 2 nodes)
 *
 *  ✔ Build O(N), query O(log N), update O(log N)
 *  ✔ Use when the array CHANGES and you ask many range questions
 *  ✘ Array never changes → prefix sum array is enough (O(1) query)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   4)  FENWICK TREE  (Binary Indexed Tree)                                 ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ A clever array where bit[i] stores the sum of a block that ends
 *    at i. Block size = lowest set bit of i  (i & -i).
 *
 *        i (1-based) :  1   2   3   4   5   6   7   8
 *        block       :  1   1-2 3   1-4 5   5-6 7   1-8
 *
 *  ✔ prefixSum and update both O(log N), very short code
 *  ✔ Less powerful than a segment tree (mainly sums), but simpler
 */


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  N-ary tree ->  vector<Node*> children, DFS and level order
│  ✔ Same recursion idea, just loop over all children
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
using namespace std;

struct Node {
    int val;
    vector<Node*> children;
    Node(int v) : val(v) {}
};

int depth(Node* r) {                        // in nodes
    if (!r) return 0;
    int best = 0;
    for (Node* c : r->children) best = max(best, depth(c));
    return 1 + best;
}

int main() {

    Node* root = new Node(1);
    Node *n2 = new Node(2), *n3 = new Node(3), *n4 = new Node(4);
    root->children = {n2, n3, n4};
    n2->children = {new Node(5), new Node(6)};
    n4->children = {new Node(7)};

    queue<Node*> q;
    q.push(root);
    while (!q.empty()) {
        int cnt = q.size();
        while (cnt--) {
            Node* c = q.front(); q.pop();
            cout << c->val << " ";
            for (Node* ch : c->children) q.push(ch);
        }
        cout << "| ";
    }
    cout << endl;                           // 1 | 2 3 4 | 5 6 7 |
    cout << "depth = " << depth(root) << endl;      // depth = 3

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Trie ->  insert, search, startsWith
│  ✔ child[26] for 'a'..'z', isEnd marks the end of a word
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
using namespace std;

struct TrieNode {
    TrieNode* child[26] = {};
    bool isEnd = false;
};

class Trie {
    TrieNode* root = new TrieNode();
public:
    void insert(const string& w) {
        TrieNode* cur = root;
        for (char ch : w) {
            int i = ch - 'a';
            if (!cur->child[i]) cur->child[i] = new TrieNode();
            cur = cur->child[i];
        }
        cur->isEnd = true;
    }
    bool search(const string& w) const {
        TrieNode* cur = root;
        for (char ch : w) {
            cur = cur->child[ch - 'a'];
            if (!cur) return false;
        }
        return cur->isEnd;
    }
    bool startsWith(const string& p) const {
        TrieNode* cur = root;
        for (char ch : p) {
            cur = cur->child[ch - 'a'];
            if (!cur) return false;
        }
        return true;
    }
};

int main() {

    Trie t;
    for (string w : {"car", "cat", "cart", "dog"}) t.insert(w);

    cout << boolalpha;
    cout << t.search("car") << endl;        // true
    cout << t.search("ca") << endl;         // false (only a prefix)
    cout << t.startsWith("ca") << endl;     // true
    cout << t.search("cow") << endl;        // false

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Segment tree (range sum) ->  build, query(l, r), update(i, val)
│  ✔ tree array of size 4N, node i has children 2i and 2i+1
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

class SegTree {
    int n;
    vector<long long> t;

    void build(const vector<int>& a, int node, int l, int r) {
        if (l == r) { t[node] = a[l]; return; }
        int m = (l + r) / 2;
        build(a, 2 * node, l, m);
        build(a, 2 * node + 1, m + 1, r);
        t[node] = t[2 * node] + t[2 * node + 1];
    }
    long long query(int node, int l, int r, int ql, int qr) {
        if (qr < l || r < ql) return 0;             // no overlap
        if (ql <= l && r <= qr) return t[node];     // full overlap
        int m = (l + r) / 2;                        // partial
        return query(2 * node, l, m, ql, qr) +
               query(2 * node + 1, m + 1, r, ql, qr);
    }
    void update(int node, int l, int r, int i, int v) {
        if (l == r) { t[node] = v; return; }
        int m = (l + r) / 2;
        if (i <= m) update(2 * node, l, m, i, v);
        else update(2 * node + 1, m + 1, r, i, v);
        t[node] = t[2 * node] + t[2 * node + 1];
    }

public:
    SegTree(const vector<int>& a) : n(a.size()), t(4 * a.size()) {
        build(a, 1, 0, n - 1);
    }
    long long query(int l, int r) { return query(1, 0, n - 1, l, r); }
    void update(int i, int v) { update(1, 0, n - 1, i, v); }
};

int main() {

    SegTree st({2, 1, 5, 3});
    cout << st.query(1, 3) << endl;         // 9  (1 + 5 + 3)
    cout << st.query(0, 3) << endl;         // 11

    st.update(2, 10);                       // arr = [2, 1, 10, 3]
    cout << st.query(1, 3) << endl;         // 14

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Fenwick tree (BIT) ->  add(i, delta), prefix(i), range(l, r)
│  ✔ i & -i = lowest set bit → jump size
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

class Fenwick {
    vector<long long> bit;                  // 1-based
public:
    Fenwick(int n) : bit(n + 1, 0) {}
    void add(int i, long long d) {          // i is 1-based
        for (; i < (int)bit.size(); i += i & -i) bit[i] += d;
    }
    long long prefix(int i) {               // sum of 1..i
        long long s = 0;
        for (; i > 0; i -= i & -i) s += bit[i];
        return s;
    }
    long long range(int l, int r) { return prefix(r) - prefix(l - 1); }
};

int main() {

    // daily sales, day 1..5
    Fenwick f(5);
    int sales[] = {0, 40, 10, 50, 30, 20};
    for (int d = 1; d <= 5; d++) f.add(d, sales[d]);

    cout << f.prefix(3) << endl;            // 100 (40+10+50)
    cout << f.range(2, 4) << endl;          // 90  (10+50+30)

    f.add(2, 15);                           // late sale on day 2
    cout << f.range(2, 4) << endl;          // 105

    return 0;
}
