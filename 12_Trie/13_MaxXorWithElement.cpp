/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║               13.  ★ MAXIMUM XOR WITH AN ELEMENT FROM ARRAY               ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : offline queries + binary trie  Source : LeetCode 1707 (Hard)
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ For each query [x, m]: max of (x XOR nums[j]) over nums[j] <= m.
 *    -1 if no nums[j] <= m.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        nums = [0, 1, 2, 3, 4]
 *        queries = [[3,1], [1,3], [5,6]]    → [3, 3, 7]
 *
 *        [3,1]: allowed {0,1}: 3^0=3, 3^1=2              → 3
 *        [1,3]: allowed {0,1,2,3}: best 1^2 = 3          → 3
 *        [5,6]: allowed all: 5^2 = 7                     → 7
 *
 *  How to identify  (WHY OFFLINE + BIT TRIE?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "maximize XOR" (→ bit trie, 17_BitManipulation/24) PLUS a
 *    limit "only elements <= m"
 *  ✔ Reason  : answer queries in INCREASING m (offline = reorder the
 *    queries, remember original indexes). Sort nums too. Before a
 *    query with limit m, insert every num <= m into the trie. Then the
 *    trie contains EXACTLY the allowed numbers → normal max-XOR walk.
 *
 *        sorted queries by m:  [3,1]  [1,3]  [5,6]
 *
 *        query   insert nums <= m     trie holds     best XOR
 *        ─────   ──────────────────   ────────────   ────────
 *        [3,1]   0, 1                 {0,1}          3
 *        [1,3]   2, 3                 {0,1,2,3}      3
 *        [5,6]   4                    {0,1,2,3,4}    7
 *
 *        max-XOR walk: from the top bit, go to the OPPOSITE bit if it
 *        exists (that bit of the XOR becomes 1), else the same bit
 *
 *  Approaches  (n nums, q queries)
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME                       SPACE
 *   ───────────────────────────────  ─────────────────────────  ──────
 *   1. for each query scan nums      O(n × q)                   O(1)
 *   2. offline + bit trie  (best)    O((n + q) × 30 + sorts)    O(30n)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Brute force ->  check every allowed number for each query
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

vector<int> maximizeXor(const vector<int>& nums, const vector<vector<int>>& q) {
    vector<int> res;
    for (auto& qu : q) {
        int best = -1;
        for (int v : nums) if (v <= qu[1]) best = max(best, v ^ qu[0]);
        res.push_back(best);
    }
    return res;
}

int main() {

    for (int x : maximizeXor({0, 1, 2, 3, 4}, {{3, 1}, {1, 3}, {5, 6}}))
        cout << x << " ";
    cout << endl;                           // 3 3 7

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Offline + binary trie (BEST) ->  insert nums <= m, then walk
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <array>
#include <algorithm>
using namespace std;

struct BitTrie {
    vector<array<int, 2>> nx{{0, 0}};
    void insert(int x) {
        int u = 0;
        for (int b = 29; b >= 0; b--) {
            int bit = (x >> b) & 1;
            if (!nx[u][bit]) { nx[u][bit] = nx.size(); nx.push_back({0, 0}); }
            u = nx[u][bit];
        }
    }
    int best(int x) {                       // trie must be non-empty
        int u = 0, res = 0;
        for (int b = 29; b >= 0; b--) {
            int want = ((x >> b) & 1) ^ 1;
            if (nx[u][want]) { res |= 1 << b; u = nx[u][want]; }
            else u = nx[u][want ^ 1];
        }
        return res;
    }
};

vector<int> maximizeXor(vector<int> nums, const vector<vector<int>>& q) {
    sort(nums.begin(), nums.end());
    vector<int> order(q.size()), res(q.size(), -1);
    for (int i = 0; i < (int)q.size(); i++) order[i] = i;
    sort(order.begin(), order.end(),
         [&](int a, int b) { return q[a][1] < q[b][1]; });   // by limit m
    BitTrie t;
    int j = 0;
    for (int qi : order) {
        while (j < (int)nums.size() && nums[j] <= q[qi][1]) t.insert(nums[j++]);
        if (j > 0) res[qi] = t.best(q[qi][0]);      // j > 0 → trie not empty
    }
    return res;
}

int main() {

    for (int x : maximizeXor({0, 1, 2, 3, 4}, {{3, 1}, {1, 3}, {5, 6}}))
        cout << x << " ";
    cout << endl;                           // 3 3 7
    for (int x : maximizeXor({5, 2, 4, 6, 6, 3}, {{12, 4}, {8, 1}, {6, 3}}))
        cout << x << " ";
    cout << endl;                           // 15 -1 5

    return 0;
}
