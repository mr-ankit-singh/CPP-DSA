/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                            28.  ACCOUNTS MERGE                            ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : DSU on items / DFS          Source : LeetCode 721
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Each account = [name, email1, email2, ...]. Two accounts belong
 *    to the SAME person if they share ANY email. Merge them; return
 *    each person's emails sorted.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        acc 0: John  a@x  b@x
 *        acc 1: John  b@x  c@x        ◄ shares b@x with acc 0
 *        acc 2: Mary  m@x
 *        acc 3: John  z@x             ◄ different John (no shared email)
 *
 *        acc 0 ── b@x ── acc 1        acc 2        acc 3
 *
 *        Output: John [a@x, b@x, c@x],  Mary [m@x],  John [z@x]
 *
 *  How to identify  (WHY GRAPH? WHICH ALGORITHM?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal    : "merge if they share something", transitive grouping
 *    (A shares with B, B shares with C → A, B, C are one group)
 *  ✔ Why graph : accounts are nodes; a shared email is an edge
 *  ✔ Algorithm : connected components. DSU is natural:
 *        map email → first account that had it
 *        if an email was seen before → unite the two accounts
 *    Then collect emails per group leader and sort.
 *  ⚠ Same NAME does not mean same person — only emails matter
 *
 *  Approaches  (N accounts, E emails total)
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME              SPACE
 *   ───────────────────────────────  ────────────────  ──────
 *   1. graph of emails + DFS         O(E log E)        O(E)
 *   2. DSU on accounts  (best)       O(E log E)        O(E)
 *        (log from sorting the emails)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Email graph + DFS ->  link every email to the first email of its
│                        account, then DFS each component
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
#include <map>
#include <set>
#include <algorithm>
using namespace std;

map<string, vector<string>> adj;
set<string> seen;

void dfs(const string& e, vector<string>& out) {
    seen.insert(e);
    out.push_back(e);
    for (auto& nb : adj[e]) if (!seen.count(nb)) dfs(nb, out);
}

int main() {

    vector<vector<string>> acc = {{"John", "a@x", "b@x"},
                                  {"John", "b@x", "c@x"},
                                  {"Mary", "m@x"},
                                  {"John", "z@x"}};
    map<string, string> owner;
    for (auto& a : acc)
        for (int i = 1; i < (int)a.size(); i++) {
            owner[a[i]] = a[0];
            adj[a[1]].push_back(a[i]);      // star around first email
            adj[a[i]].push_back(a[1]);
        }
    for (auto& a : acc) {
        if (seen.count(a[1])) continue;
        vector<string> group;
        dfs(a[1], group);
        sort(group.begin(), group.end());
        cout << owner[a[1]] << ": ";
        for (auto& e : group) cout << e << " ";
        cout << endl;
    }
    // John: a@x b@x c@x
    // Mary: m@x
    // John: z@x

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  DSU on accounts (BEST) ->  email seen before? unite the two accounts
│  ✔ Then group emails by find(account)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
#include <map>
#include <set>
#include <numeric>
using namespace std;

vector<int> p;
int find(int x) { return p[x] == x ? x : p[x] = find(p[x]); }

int main() {

    vector<vector<string>> acc = {{"John", "a@x", "b@x"},
                                  {"John", "b@x", "c@x"},
                                  {"Mary", "m@x"},
                                  {"John", "z@x"}};
    int n = acc.size();
    p.resize(n);
    iota(p.begin(), p.end(), 0);

    map<string, int> firstOwner;            // email → account id
    for (int i = 0; i < n; i++)
        for (int j = 1; j < (int)acc[i].size(); j++) {
            auto& e = acc[i][j];
            if (firstOwner.count(e)) p[find(i)] = find(firstOwner[e]);
            else firstOwner[e] = i;
        }

    map<int, set<string>> groups;           // leader → sorted emails
    for (auto& [e, id] : firstOwner) groups[find(id)].insert(e);

    for (auto& [leader, emails] : groups) {
        cout << acc[leader][0] << ": ";
        for (auto& e : emails) cout << e << " ";
        cout << endl;
    }
    // John: a@x b@x c@x
    // Mary: m@x
    // John: z@x

    return 0;
}
