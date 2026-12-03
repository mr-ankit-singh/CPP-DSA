/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                             23.  WORD LADDER                              ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : BFS on a hidden graph       Source : LeetCode 127
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Change beginWord into endWord, ONE letter at a time. Every middle
 *    word must be in wordList. Return the number of words in the
 *    shortest sequence (0 if impossible).
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        begin = "hit", end = "cog"
 *        list  = [hot, dot, dog, lot, log, cog]
 *
 *               hot ── dot ── dog
 *              /  │            │  \
 *           hit   │            │   cog
 *                 lot ── log ──┘  /
 *                          └─────┘
 *
 *        hit → hot → dot → dog → cog      length = 5
 *
 *  How to identify  (WHY GRAPH? WHICH ALGORITHM?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal    : "shortest transformation", "one change at a time"
 *  ✔ Why graph : each WORD is a node; two words differing in exactly
 *    one letter share an edge. (The graph is never given → hidden.)
 *  ✔ Algorithm : every step costs 1 → BFS gives the shortest sequence
 *  ✔ Finding neighbours fast: for each position try 'a'..'z' and check
 *    the dictionary (26 × L tries) instead of comparing with all words
 *
 *  Approaches  (N words, length L)
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME              SPACE
 *   ───────────────────────────────  ────────────────  ────────
 *   1. build full graph (N² × L)     O(N² × L)         O(N²)
 *      + BFS
 *   2. BFS, generate neighbours      O(N × L × 26)     O(N × L)
 *      by changing letters
 *
 *  Dry run of approach 2
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *   level   queue                      words found next
 *   ─────   ────────────────────────   ─────────────────────
 *     1     [hit]                      hot
 *     2     [hot]                      dot, lot
 *     3     [dot, lot]                 dog, log
 *     4     [dog, log]                 cog  ← end found at level 5
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Build the graph first ->  edge if two words differ by 1 letter
│  ✔ Easy to see the graph, but O(N² × L)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
#include <queue>
using namespace std;

bool oneDiff(const string& a, const string& b) {
    int d = 0;
    for (int i = 0; i < (int)a.size(); i++) d += a[i] != b[i];
    return d == 1;
}

int ladderLength(string begin, string end, vector<string> list) {
    list.push_back(begin);
    int n = list.size(), s = n - 1, t = -1;
    for (int i = 0; i < n; i++) if (list[i] == end) t = i;
    if (t == -1) return 0;
    vector<vector<int>> adj(n);
    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++)
            if (oneDiff(list[i], list[j])) {
                adj[i].push_back(j);
                adj[j].push_back(i);
            }
    vector<int> dist(n, 0);
    queue<int> q;
    dist[s] = 1;
    q.push(s);
    while (!q.empty()) {
        int u = q.front(); q.pop();
        if (u == t) return dist[u];
        for (int v : adj[u]) if (!dist[v]) { dist[v] = dist[u] + 1; q.push(v); }
    }
    return 0;
}

int main() {

    vector<string> list = {"hot", "dot", "dog", "lot", "log", "cog"};
    cout << ladderLength("hit", "cog", list) << endl;       // 5
    cout << ladderLength("hit", "cog", {"hot", "dot", "dog", "lot", "log"})
         << endl;                                           // 0

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  BFS + letter changes (BEST) ->  try 26 letters at each position
│  ✔ Erase a word from the set when it is visited
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
#include <queue>
#include <unordered_set>
using namespace std;

int ladderLength(const string& begin, const string& end,
                 const vector<string>& list) {
    unordered_set<string> dict(list.begin(), list.end());
    if (!dict.count(end)) return 0;
    queue<string> q;
    q.push(begin);
    int level = 1;
    while (!q.empty()) {
        int sz = q.size();
        while (sz--) {
            string w = q.front(); q.pop();
            if (w == end) return level;
            for (int i = 0; i < (int)w.size(); i++) {
                char orig = w[i];
                for (char c = 'a'; c <= 'z'; c++) {
                    w[i] = c;
                    if (dict.count(w)) {
                        dict.erase(w);      // visited
                        q.push(w);
                    }
                }
                w[i] = orig;
            }
        }
        level++;
    }
    return 0;
}

int main() {

    vector<string> list = {"hot", "dot", "dog", "lot", "log", "cog"};
    cout << ladderLength("hit", "cog", list) << endl;       // 5
    cout << ladderLength("hit", "cog", {"hot", "dot", "dog", "lot", "log"})
         << endl;                                           // 0

    return 0;
}
