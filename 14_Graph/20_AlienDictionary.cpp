/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                           20.  ALIEN DICTIONARY                           ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Build graph + topo sort     Source : LeetCode 269 / GFG
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ An alien language uses English letters in an UNKNOWN order. You
 *    get a list of words sorted in that alien order. Find one valid
 *    order of the letters ("" if the input is impossible).
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        words = ["wrt", "wrf", "er", "ett", "rftt"]
 *
 *        compare neighbours, first different letter gives a rule:
 *
 *        wrt  vs wrf   →  t before f      (t ──► f)
 *        wrf  vs er    →  w before e      (w ──► e)
 *        er   vs ett   →  r before t      (r ──► t)
 *        ett  vs rftt  →  e before r      (e ──► r)
 *
 *        graph:   w ──► e ──► r ──► t ──► f
 *
 *        Output : "wertf"
 *
 *  How to identify  (WHY GRAPH? WHICH ALGORITHM?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal    : "order of characters", "sorted in an unknown order",
 *    rules like "x comes before y"
 *  ✔ Why graph : each rule "x before y" is a directed edge x → y
 *  ✔ Algorithm : 1) compare ADJACENT words, the first mismatch gives
 *                   one edge (only adjacent pairs are needed)
 *                2) TOPOLOGICAL SORT the letters (Kahn)
 *                3) cycle → "" (contradiction)
 *  ⚠ Trap: "abc" before "ab" is INVALID (a prefix must come first)
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME                 SPACE
 *   ───────────────────────────────  ───────────────────  ──────
 *   1. edges + Kahn's topo sort      O(total letters)     O(26²)
 *   2. edges + DFS topo sort         O(total letters)     O(26²)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Kahn's topo sort ->  edges from adjacent words, then BFS on in-degree
│  ✔ Only letters that appear in the words are part of the answer
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
#include <queue>
#include <set>
using namespace std;

string alienOrder(const vector<string>& words) {
    vector<set<int>> adj(26);
    vector<int> indeg(26, 0);
    vector<bool> present(26, false);
    for (auto& w : words) for (char c : w) present[c - 'a'] = true;

    for (int i = 0; i + 1 < (int)words.size(); i++) {
        const string &a = words[i], &b = words[i + 1];
        int len = min(a.size(), b.size()), j = 0;
        while (j < len && a[j] == b[j]) j++;
        if (j == len) {
            if (a.size() > b.size()) return "";     // "abc" before "ab"
            continue;
        }
        int u = a[j] - 'a', v = b[j] - 'a';
        if (!adj[u].count(v)) { adj[u].insert(v); indeg[v]++; }
    }

    queue<int> q;
    int total = 0;
    for (int c = 0; c < 26; c++)
        if (present[c]) { total++; if (indeg[c] == 0) q.push(c); }
    string order;
    while (!q.empty()) {
        int u = q.front(); q.pop();
        order += char('a' + u);
        for (int v : adj[u]) if (--indeg[v] == 0) q.push(v);
    }
    return (int)order.size() == total ? order : "";
}

int main() {

    cout << alienOrder({"wrt", "wrf", "er", "ett", "rftt"}) << endl;  // wertf
    cout << alienOrder({"z", "x"}) << endl;                           // zx
    cout << "[" << alienOrder({"z", "x", "z"}) << "]" << endl;        // []
    cout << "[" << alienOrder({"abc", "ab"}) << "]" << endl;          // []

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  DFS topo sort ->  3 colours, append letter after its children,
│                    reverse at the end
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

vector<vector<int>> adj(26);
vector<int> state(26, 0);
string out;

bool dfs(int u) {
    state[u] = 1;
    for (int v : adj[u]) {
        if (state[v] == 1) return false;    // cycle
        if (state[v] == 0 && !dfs(v)) return false;
    }
    state[u] = 2;
    out += char('a' + u);
    return true;
}

int main() {

    vector<string> words = {"wrt", "wrf", "er", "ett", "rftt"};
    vector<bool> present(26, false);
    for (auto& w : words) for (char c : w) present[c - 'a'] = true;
    for (int i = 0; i + 1 < (int)words.size(); i++) {
        auto &a = words[i], &b = words[i + 1];
        for (int j = 0; j < (int)min(a.size(), b.size()); j++)
            if (a[j] != b[j]) { adj[a[j] - 'a'].push_back(b[j] - 'a'); break; }
    }
    bool ok = true;
    for (int c = 0; c < 26 && ok; c++)
        if (present[c] && state[c] == 0) ok = dfs(c);
    reverse(out.begin(), out.end());
    cout << (ok ? out : "") << endl;        // wertf

    return 0;
}
