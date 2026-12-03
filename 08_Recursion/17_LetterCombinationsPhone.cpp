/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                17.  LETTER COMBINATIONS OF A PHONE NUMBER                 ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : One choice per position     Source : LeetCode 17
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Digits 2-9 map to letters like an old phone keypad. Return all
 *    letter strings the digits could represent.
 *
 *        ┌─────┬─────┬─────┐
 *        │  1  │ 2   │ 3   │
 *        │     │ abc │ def │
 *        ├─────┼─────┼─────┤
 *        │ 4   │ 5   │ 6   │
 *        │ ghi │ jkl │ mno │
 *        ├─────┼─────┼─────┤
 *        │ 7   │ 8   │ 9   │
 *        │pqrs │ tuv │wxyz │
 *        └─────┴─────┴─────┘
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        digits = "23"
 *        Output : ad ae af bd be bf cd ce cf          (3 × 3 = 9)
 *
 *  How to identify  (WHY BACKTRACKING?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "all possible strings", each position has its own set
 *    of choices
 *  ✔ Reason  : level i of the tree = digit i. Branches = the letters
 *    of that digit. Depth = number of digits; every leaf is an answer.
 *
 *  Decision tree  (digits "23")
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *   digit '2':                        ""
 *                       /             |             \
 *                     "a"            "b"            "c"
 *   digit '3':      /  |  \        /  |  \        /  |  \
 *                "ad""ae""af"   "bd""be""bf"   "cd""ce""cf"
 *
 *        total leaves = product of letters per digit (up to 4^n)
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME          SPACE
 *   ───────────────────────────────  ────────────  ──────
 *   1. backtracking (DFS)            O(4^n × n)    O(n)
 *   2. iterative (BFS, grow list)    O(4^n × n)    O(4^n)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Backtracking ->  for each letter of digits[i]: add, recurse, remove
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
using namespace std;

const string keys[10] = {"", "", "abc", "def", "ghi", "jkl", "mno",
                         "pqrs", "tuv", "wxyz"};
string path;

void dfs(const string& digits, int i) {
    if (i == (int)digits.size()) { cout << path << " "; return; }
    for (char c : keys[digits[i] - '0']) {
        path.push_back(c);
        dfs(digits, i + 1);
        path.pop_back();
    }
}

int main() {

    dfs("23", 0);
    cout << endl;                       // ad ae af bd be bf cd ce cf

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Iterative ->  start with [""], for each digit extend every string
│
│        start : [""]
│        '2'   : [a, b, c]
│        '3'   : [ad, ae, af, bd, be, bf, cd, ce, cf]
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
using namespace std;

int main() {

    const string keys[10] = {"", "", "abc", "def", "ghi", "jkl", "mno",
                             "pqrs", "tuv", "wxyz"};
    string digits = "79";
    vector<string> res = {""};
    for (char d : digits) {
        vector<string> next;
        for (auto& s : res)
            for (char c : keys[d - '0']) next.push_back(s + c);
        res = next;
    }
    cout << res.size() << " combos, first: " << res[0]
         << ", last: " << res.back() << endl;
    // 16 combos, first: pw, last: sz

    return 0;
}
