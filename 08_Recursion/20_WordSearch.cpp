/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                             20.  WORD SEARCH                              ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Grid DFS + mark / unmark    Source : LeetCode 79
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Is `word` in the grid? Letters must be adjacent (up / down / left
 *    / right) and a cell can be used only ONCE in the word.
 *
 *  Example   (word = "ABCCED")
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        A  B  C  E            [A]→[B]→[C]  E
 *        S  F  C  S     ──►     S   F  [C]  S          → true
 *        A  D  E  E             A  [D]←[E]  E
 *
 *        path: A(0,0) B(0,1) C(0,2) C(1,2) E(2,2) D(2,1)
 *
 *  How to identify  (WHY BACKTRACKING?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : find a path in a grid, "each cell used once"
 *  ✔ Reason  : from a start cell try all 4 directions for the next
 *    letter (DFS). Mark the cell as USED while it is on the current
 *    path, and UNMARK it when coming back — another path may need it.
 *    That unmark is the backtracking step.
 *  ✔ Prune: wrong letter or already used → stop immediately
 *
 *  Search tree from (0,0) for "ABCCED"  (only matching branches shown)
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        A(0,0) idx 0
 *          └─ B(0,1) idx 1
 *               └─ C(0,2) idx 2
 *                    ├─ E(0,3)  ✘ need C
 *                    └─ C(1,2) idx 3
 *                         ├─ S(1,3) ✘ need E
 *                         └─ E(2,2) idx 4
 *                              ├─ E(2,3) ✘ need D
 *                              └─ D(2,1) idx 5 = last letter ✔ FOUND
 *
 *        why unmark? searching "SEE" might reuse cells that a failed
 *        earlier path had marked
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME              SPACE
 *   ───────────────────────────────  ────────────────  ──────────
 *   1. DFS + visited[][] array       O(R·C·4^L)        O(R·C + L)
 *   2. DFS + mark in the grid        O(R·C·3^L)        O(L)
 *      (temporarily set cell = '#')     (L = word length)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  DFS + visited array ->  visited[r][c] = true, recurse, = false
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
using namespace std;

vector<string> g;
vector<vector<bool>> vis;
string word;

bool dfs(int r, int c, int i) {
    if (i == (int)word.size()) return true;
    if (r < 0 || r >= (int)g.size() || c < 0 || c >= (int)g[0].size())
        return false;
    if (vis[r][c] || g[r][c] != word[i]) return false;
    vis[r][c] = true;                       // mark
    bool found = dfs(r + 1, c, i + 1) || dfs(r - 1, c, i + 1) ||
                 dfs(r, c + 1, i + 1) || dfs(r, c - 1, i + 1);
    vis[r][c] = false;                      // unmark
    return found;
}

bool exist(const vector<string>& board, const string& w) {
    g = board; word = w;
    vis.assign(g.size(), vector<bool>(g[0].size(), false));
    for (int r = 0; r < (int)g.size(); r++)
        for (int c = 0; c < (int)g[0].size(); c++)
            if (dfs(r, c, 0)) return true;
    return false;
}

int main() {

    vector<string> b = {"ABCE", "SFCS", "ADEE"};
    cout << boolalpha << exist(b, "ABCCED") << " " << exist(b, "SEE")
         << " " << exist(b, "ABCB") << endl;    // true true false

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Mark inside the grid (BEST) ->  save the letter, put '#', restore
│  ✔ No extra array; '#' never matches a letter so it acts as visited
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
using namespace std;

bool dfs(vector<string>& g, const string& w, int r, int c, int i) {
    if (i == (int)w.size()) return true;
    if (r < 0 || r >= (int)g.size() || c < 0 || c >= (int)g[0].size() ||
        g[r][c] != w[i])
        return false;
    char saved = g[r][c];
    g[r][c] = '#';                          // mark
    bool found = dfs(g, w, r + 1, c, i + 1) || dfs(g, w, r - 1, c, i + 1) ||
                 dfs(g, w, r, c + 1, i + 1) || dfs(g, w, r, c - 1, i + 1);
    g[r][c] = saved;                        // unmark
    return found;
}

int main() {

    vector<string> b = {"ABCE", "SFCS", "ADEE"};
    for (string w : {"ABCCED", "SEE", "ABCB"}) {
        bool ok = false;
        for (int r = 0; r < 3 && !ok; r++)
            for (int c = 0; c < 4 && !ok; c++) ok = dfs(b, w, r, c, 0);
        cout << w << ":" << (ok ? "yes" : "no") << " ";
    }
    cout << endl;                           // ABCCED:yes SEE:yes ABCB:no

    return 0;
}
