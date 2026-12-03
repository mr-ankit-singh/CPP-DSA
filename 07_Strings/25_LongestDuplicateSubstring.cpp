/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                    25.  ★ LONGEST DUPLICATE SUBSTRING                     ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : binary search on length + rolling hash  Source : LC 1044
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Return any longest substring that occurs at least TWICE
 *    (occurrences may overlap). "" if none.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        "banana"   → "ana"     (at 1 and 3, overlapping)
 *        "abcd"     → ""
 *
 *  How to identify  (WHY BINARY SEARCH + HASH?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "longest substring that repeats", n up to 3 × 10⁴
 *  ✔ Monotonic: if some length L repeats, every shorter length also
 *    repeats (take a piece of it) → binary search on L
 *
 *        L:      1   2   3   4   5
 *        dup?    ✔   ✔   ✔   ✘   ✘      ← find the last ✔
 *
 *  ✔ Check(L): slide a window of length L with a ROLLING HASH (file
 *    05), store hashes in a set; a repeated hash = repeated substring
 *    (verify the characters to be safe against collisions)
 *
 *        "banana", L = 3
 *
 *        start  window   seen before?
 *        ─────  ──────   ───────────────
 *          0    ban      no
 *          1    ana      no
 *          2    nan      no
 *          3    ana      yes (start 1) ✔ → length 3 works
 *
 *        L = 4: bana, anan, nana → all different ✘
 *        → answer "ana"
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME             SPACE
 *   ───────────────────────────────  ───────────────  ──────
 *   1. all substrings in a set       O(n³) / O(n²)    O(n²)
 *      (longest first)                memory
 *   2. binary search + rolling hash  O(n log n) avg   O(n)
 *   3. suffix array + LCP            O(n log n)       O(n)
 *      (advanced, not covered)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Brute force ->  for each length (longest first), set of substrings
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
#include <unordered_set>
using namespace std;

string longestDupSubstring(const string& s) {
    int n = s.size();
    for (int L = n - 1; L > 0; L--) {
        unordered_set<string> seen;
        for (int i = 0; i + L <= n; i++) {
            string sub = s.substr(i, L);
            if (seen.count(sub)) return sub;
            seen.insert(sub);
        }
    }
    return "";
}

int main() {

    cout << "[" << longestDupSubstring("banana") << "] ["
         << longestDupSubstring("abcd") << "]" << endl;     // [ana] []

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Binary search on L + rolling hash (BEST)
│  ✔ map hash → start positions, compare chars when hashes match
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
using namespace std;

const long long B = 131, M = 1e9 + 7;

int findDup(const string& s, int L) {       // start of a repeat or -1
    int n = s.size();
    long long h = 0, pw = 1;
    for (int i = 0; i < L; i++) {
        h = (h * B + s[i]) % M;
        if (i) pw = pw * B % M;             // B^(L-1)
    }
    unordered_map<long long, vector<int>> seen;
    seen[h].push_back(0);
    for (int i = 1; i + L <= n; i++) {
        h = (h - s[i - 1] * pw % M + M) % M;    // remove left char
        h = (h * B + s[i + L - 1]) % M;         // add right char
        auto it = seen.find(h);
        if (it != seen.end())
            for (int j : it->second)
                if (s.compare(j, L, s, i, L) == 0) return i;
        seen[h].push_back(i);
    }
    return -1;
}

string longestDupSubstring(const string& s) {
    int lo = 1, hi = s.size() - 1, bestLen = 0, bestStart = 0;
    while (lo <= hi) {
        int mid = (lo + hi) / 2;
        int st = findDup(s, mid);
        if (st != -1) { bestLen = mid; bestStart = st; lo = mid + 1; }
        else hi = mid - 1;
    }
    return s.substr(bestStart, bestLen);
}

int main() {

    cout << "[" << longestDupSubstring("banana") << "] ["
         << longestDupSubstring("abcd") << "] ["
         << longestDupSubstring("aaaaa") << "]" << endl;    // [ana] [] [aaaa]

    return 0;
}
