/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                     16.  SORT CHARACTERS BY FREQUENCY                     ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Top-K / frequency heap      Source : LeetCode 451
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Rearrange the string so characters that appear MORE come first.
 *    Same characters stay together.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        Input  : "tree"          Output : "eetr"  (or "eert")
 *        Input  : "Aabb"          Output : "bbAa"  (or "bbaA")
 *
 *  How to identify  (WHY HEAP?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal : "order by frequency, most first"
 *  ✔ Reason : after counting, we must take the MOST frequent char,
 *    then the next most frequent, and so on. "Max again and again"
 *    → MAX-heap of {freq, char}.
 *  ✔ Which heap? most frequent first → MAX-heap (k = all chars)
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME              SPACE
 *   ───────────────────────────────  ────────────────  ──────
 *   1. count + sort the string       O(N log N)        O(N)
 *   2. count + max-heap of chars     O(N + C log C)    O(C)
 *                                    C = distinct chars (<= 256)
 *
 *  Dry run of approach 2  ("tree")
 *  ────────────────────────────────────────────────────────────────────────────
 *   count : t:1  r:1  e:2
 *   heap  : [{2,e}, {1,t}, {1,r}]
 *   pop {2,e} → "ee",  pop {1,t} → "eet",  pop {1,r} → "eetr"  ✔
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Count + sort ->  sort chars by (freq desc, char)
│  ✔ Time O(N log N)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
#include <unordered_map>
#include <algorithm>
using namespace std;

string freqSort(string s) {
    unordered_map<char, int> cnt;
    for (char c : s) cnt[c]++;
    sort(s.begin(), s.end(), [&](char a, char b) {
        if (cnt[a] != cnt[b]) return cnt[a] > cnt[b];
        return a < b;                       // keep same chars together
    });
    return s;
}

int main() {

    cout << freqSort("tree") << endl;       // eert
    cout << freqSort("Aabb") << endl;       // bbAa

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Count + max-heap (BEST) ->  heap of {freq, char}, pop and append
│  ✔ Time O(N + C log C), C = number of distinct chars
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
#include <queue>
#include <unordered_map>
using namespace std;

string freqSort(const string& s) {
    unordered_map<char, int> cnt;
    for (char c : s) cnt[c]++;

    priority_queue<pair<int, char>> pq;     // max-heap by freq
    for (auto [c, f] : cnt) pq.push({f, c});

    string res;
    while (!pq.empty()) {
        auto [f, c] = pq.top();
        pq.pop();
        res += string(f, c);                // f copies of c
    }
    return res;
}

int main() {

    cout << freqSort("tree") << endl;       // eetr
    cout << freqSort("Aabb") << endl;       // bbaA
    cout << freqSort("cccaaa") << endl;     // cccaaa

    return 0;
}
