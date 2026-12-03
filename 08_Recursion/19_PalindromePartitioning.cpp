/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                       19.  PALINDROME PARTITIONING                        ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Try every cut position      Source : LeetCode 131
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Split s into pieces so that EVERY piece is a palindrome. Return
 *    all such splits.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        s = "aab"
 *        Output: [a, a, b]   [aa, b]
 *
 *  How to identify  (WHY BACKTRACKING?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "partition / split the string into pieces such that
 *    each piece ...", "return all"
 *  ✔ Reason  : the first piece is s[start .. end] for some end. Try
 *    every end; if that piece is a palindrome, cut it off and solve the
 *    REST the same way. When start reaches the end → one full answer.
 *
 *  Decision tree  ("aab")
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *                              start 0: "aab"
 *                 /                  |                 \
 *          piece "a" ✔         piece "aa" ✔        piece "aab" ✘
 *        rest "ab"             rest "b"            (not palindrome:
 *        /          \             │                  cut this branch)
 *   piece "a" ✔  piece "ab" ✘  piece "b" ✔
 *   rest "b"                   rest "" → [aa, b] ✔
 *      │
 *   piece "b" ✔
 *   rest "" → [a, a, b] ✔
 *
 *  ✔ Speed-up: precompute isPal[i][j] for all substrings (DP), so each
 *    check is O(1) instead of O(n)
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME          SPACE
 *   ───────────────────────────────  ────────────  ──────
 *   1. backtracking + check each     O(2^n × n)    O(n)
 *      piece with two pointers
 *   2. backtracking + isPal[][] DP   O(2^n × n)    O(n²)
 *      table (faster checks)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Backtracking ->  for each end: if s[start..end] is a palindrome,
│                   take it and recurse from end + 1
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
using namespace std;

vector<string> path;

bool isPal(const string& s, int l, int r) {
    while (l < r) if (s[l++] != s[r--]) return false;
    return true;
}

void dfs(const string& s, int start) {
    if (start == (int)s.size()) {
        cout << "[";
        for (int i = 0; i < (int)path.size(); i++)
            cout << (i ? "," : "") << path[i];
        cout << "] ";
        return;
    }
    for (int end = start; end < (int)s.size(); end++) {
        if (!isPal(s, start, end)) continue;            // prune
        path.push_back(s.substr(start, end - start + 1));
        dfs(s, end + 1);
        path.pop_back();
    }
}

int main() {

    dfs("aab", 0);
    cout << endl;                           // [a,a,b] [aa,b]

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  isPal[i][j] table ->  isPal[i][j] = s[i]==s[j] && isPal[i+1][j-1]
│
│        for "aab":        j=0  j=1  j=2
│                   i=0    T    T    F
│                   i=1         T    F
│                   i=2              T
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
using namespace std;

string s = "aabb";
vector<vector<bool>> pal;
vector<string> path;
int total = 0;

void dfs(int start) {
    if (start == (int)s.size()) {
        total++;
        for (auto& p : path) cout << p << " ";
        cout << "| ";
        return;
    }
    for (int end = start; end < (int)s.size(); end++) {
        if (!pal[start][end]) continue;
        path.push_back(s.substr(start, end - start + 1));
        dfs(end + 1);
        path.pop_back();
    }
}

int main() {

    int n = s.size();
    pal.assign(n, vector<bool>(n, false));
    for (int i = n - 1; i >= 0; i--)
        for (int j = i; j < n; j++)
            pal[i][j] = s[i] == s[j] && (j - i < 2 || pal[i + 1][j - 1]);

    dfs(0);
    cout << endl;               // a a b b | a a bb | aa b b | aa bb |
    cout << total << endl;      // 4

    return 0;
}
