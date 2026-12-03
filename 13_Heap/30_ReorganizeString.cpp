/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                          30.  REORGANIZE STRING                           ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Greedy + max-heap           Source : LeetCode 767
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Rearrange the string so that NO two same characters are next to
 *    each other. Return "" if it is impossible.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        Input  : "aab"       Output : "aba"
 *        Input  : "aaab"      Output : ""      (too many a's)
 *
 *  How to identify  (WHY HEAP?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal : "no two adjacent same" + rearrange by frequency
 *  ✔ Reason : greedy → always place the char with the MOST copies left
 *    (otherwise it piles up at the end and must sit together). But
 *    we can't place the same char twice in a row, so take the TOP TWO
 *    different chars each round. Counts change every round → MAX-heap.
 *  ✔ Which heap? most frequent next → MAX-heap of {count, char}
 *  ✔ Impossible check: if maxCount > (n + 1) / 2 → return ""
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME              SPACE
 *   ───────────────────────────────  ────────────────  ──────
 *   1. max-heap, pop 2 each round    O(N log 26)       O(26)
 *   2. fill even then odd indexes    O(N)              O(26)
 *      (no heap)
 *
 *  Dry run of approach 1   ("aaabbc")
 *  ────────────────────────────────────────────────────────────────────────────
 *   heap {count,char}       pop two    result      push back
 *   ──────────────────────  ─────────  ──────────  ──────────
 *   [3a, 2b, 1c]            a, b       "ab"        2a, 1b
 *   [2a, 1c, 1b]            a, c       "abac"      1a
 *   [1b, 1a]                b, a       "abacba"    -
 *   result "abacba"  ✔
 *   ⚠ Same count → pair compares the char, so 'c' > 'b' comes first
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Max-heap, two at a time (heap answer) ->  pop 2 different chars,
│                                            add both, push back
│  ✔ Time O(N log 26) ≈ O(N)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
#include <queue>
#include <vector>
using namespace std;

string reorganize(const string& s) {
    vector<int> cnt(26, 0);
    for (char c : s) cnt[c - 'a']++;

    priority_queue<pair<int, char>> pq;
    for (int i = 0; i < 26; i++)
        if (cnt[i] > (int)(s.size() + 1) / 2) return "";
        else if (cnt[i]) pq.push({cnt[i], char('a' + i)});

    string res;
    while (pq.size() >= 2) {
        auto [c1, ch1] = pq.top(); pq.pop();
        auto [c2, ch2] = pq.top(); pq.pop();
        res += ch1;
        res += ch2;
        if (--c1) pq.push({c1, ch1});
        if (--c2) pq.push({c2, ch2});
    }
    if (!pq.empty()) res += pq.top().second;    // last single char
    return res;
}

int main() {

    cout << reorganize("aab") << endl;      // aba
    cout << "[" << reorganize("aaab") << "]" << endl;   // []
    cout << reorganize("aaabbc") << endl;   // abacba

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Even / odd fill (when NOT heap) ->  put the most frequent char at
│                                      0, 2, 4 ..., then the rest
│  ✔ Time O(N)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
#include <vector>
using namespace std;

string reorganize(const string& s) {
    int n = s.size();
    vector<int> cnt(26, 0);
    for (char c : s) cnt[c - 'a']++;
    int best = 0;
    for (int i = 1; i < 26; i++) if (cnt[i] > cnt[best]) best = i;
    if (cnt[best] > (n + 1) / 2) return "";

    string res(n, ' ');
    int idx = 0;
    while (cnt[best]--) { res[idx] = 'a' + best; idx += 2; }
    for (int i = 0; i < 26; i++) {
        while (cnt[i] > 0) {
            if (idx >= n) idx = 1;          // switch to odd indexes
            res[idx] = 'a' + i;
            idx += 2;
            cnt[i]--;
        }
    }
    return res;
}

int main() {

    cout << reorganize("aab") << endl;      // aba
    cout << "[" << reorganize("aaab") << "]" << endl;   // []
    cout << reorganize("aaabbc") << endl;   // ababac

    return 0;
}
