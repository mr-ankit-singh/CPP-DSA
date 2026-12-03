/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                        09.  LONGEST COMMON PREFIX                         ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : vertical scan  /  sort and compare ends  Source : LC 14
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Longest prefix shared by ALL strings ("" if none)
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        ["flower", "flow", "flight"]   → "fl"
 *        ["dog", "racecar", "car"]      → ""
 *
 *  How to identify  (WHY COLUMN BY COLUMN?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "common prefix of many strings"
 *  ✔ Vertical scan: compare column 0 of every string, then column 1,
 *    ... stop at the first column where they disagree (or a string
 *    ends)
 *
 *        col:     0  1  2  3
 *        flower   f  l  o  w ...
 *        flow     f  l  o  w
 *        flight   f  l  i  g ...
 *                 ✔  ✔  ✘ stop  → "fl"
 *
 *  ✔ Sort trick: after sorting, the FIRST and LAST strings are the
 *    most different. Whatever they share, everyone in between shares.
 *
 *        sorted: flight, flow, flower
 *        first = flight,  last = flower  → common "fl" ✔
 *
 *  ✔ Trie way (Trie folder): insert all, walk down while a node has
 *    exactly one child and is not a word end
 *
 *  Approaches  (n strings, m = min length)
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME             SPACE
 *   ───────────────────────────────  ───────────────  ──────
 *   1. horizontal: shrink a prefix   O(n × m)         O(m)
 *   2. vertical scan                 O(n × m)         O(1)
 *   3. sort, compare first / last    O(n·m·log n)     O(1)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Horizontal ->  start with s[0], cut it until each string starts so
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
using namespace std;

string longestCommonPrefix(const vector<string>& v) {
    string pre = v[0];
    for (auto& s : v)
        while (s.compare(0, pre.size(), pre) != 0) pre.pop_back();
    return pre;
}

int main() {

    cout << "[" << longestCommonPrefix({"flower", "flow", "flight"}) << "] ["
         << longestCommonPrefix({"dog", "racecar", "car"}) << "]" << endl;
    // [fl] []

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Vertical scan (BEST simple) ->  column by column
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
using namespace std;

string longestCommonPrefix(const vector<string>& v) {
    for (int col = 0; col < (int)v[0].size(); col++)
        for (auto& s : v)
            if (col == (int)s.size() || s[col] != v[0][col])
                return v[0].substr(0, col);
    return v[0];
}

int main() {

    cout << "[" << longestCommonPrefix({"flower", "flow", "flight"}) << "] ["
         << longestCommonPrefix({"ab", "a"}) << "]" << endl;    // [fl] [a]

    return 0;
}


/*
┌── Approach 3 ─────────────────────────────────────────────────────────────┐
│  Sort ->  only compare the first and the last string
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

string longestCommonPrefix(vector<string> v) {
    sort(v.begin(), v.end());
    string &a = v.front(), &b = v.back();
    int i = 0;
    while (i < (int)min(a.size(), b.size()) && a[i] == b[i]) i++;
    return a.substr(0, i);
}

int main() {

    cout << "[" << longestCommonPrefix({"flower", "flow", "flight"}) << "] ["
         << longestCommonPrefix({"interview", "internet", "interval"})
         << "]" << endl;                    // [fl] [inter]

    return 0;
}
