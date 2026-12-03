/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                         18.  GENERATE PARENTHESES                         ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Choices with rules (prune)  Source : LeetCode 22
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Generate all VALID strings of n pairs of parentheses
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        n = 3 →  ((()))  (()())  (())()  ()(())  ()()()     (5)
 *
 *  How to identify  (WHY BACKTRACKING?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "generate all valid ..." with RULES
 *  ✔ Reason  : at each position the choice is '(' or ')'. Instead of
 *    generating all 2^(2n) strings and checking, only make choices
 *    that keep the string valid:
 *        add '(' if  open  < n
 *        add ')' if  close < open     (never close more than opened)
 *    → invalid branches are never created (pruning)
 *
 *  Decision tree  (n = 2, open / close counts in brackets)
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *                              ""  [0,0]
 *                               │ only '(' allowed
 *                             "("  [1,0]
 *                   '(' /                  \ ')'
 *                "((" [2,0]               "()" [1,1]
 *                     │ only ')'               │ only '('
 *               "(()" [2,1]              "()(" [2,1]
 *                     │ ')'                    │ ')'
 *              "(())" [2,2] ✔            "()()" [2,2] ✔
 *
 *        ")" at the start is never tried: close < open fails
 *
 *  ✔ The count of answers is the Catalan number: 1, 1, 2, 5, 14, 42 ...
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME              SPACE
 *   ───────────────────────────────  ────────────────  ──────
 *   1. all 2^(2n) strings + check    O(2^(2n) × n)     O(n)
 *   2. backtracking with counts      O(4^n / sqrt(n))  O(n)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Brute force ->  every string of '(' and ')', keep the valid ones
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
using namespace std;

bool valid(const string& s) {
    int bal = 0;
    for (char c : s) {
        bal += (c == '(') ? 1 : -1;
        if (bal < 0) return false;
    }
    return bal == 0;
}

void all(string& cur, int len) {
    if ((int)cur.size() == len) { if (valid(cur)) cout << cur << " "; return; }
    for (char c : {'(', ')'}) { cur += c; all(cur, len); cur.pop_back(); }
}

int main() {

    string cur;
    all(cur, 6);
    cout << endl;                   // ((())) (()()) (())() ()(()) ()()()

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Backtracking with counts (BEST) ->  '(' if open < n, ')' if close < open
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
#include <vector>
using namespace std;

vector<string> res;

void gen(string& cur, int open, int close, int n) {
    if ((int)cur.size() == 2 * n) { res.push_back(cur); return; }
    if (open < n) {
        cur.push_back('(');
        gen(cur, open + 1, close, n);
        cur.pop_back();
    }
    if (close < open) {
        cur.push_back(')');
        gen(cur, open, close + 1, n);
        cur.pop_back();
    }
}

int main() {

    string cur;
    gen(cur, 0, 0, 3);
    for (auto& s : res) cout << s << " ";
    cout << endl;                   // ((())) (()()) (())() ()(()) ()()()

    for (int n = 1; n <= 6; n++) {
        res.clear();
        gen(cur, 0, 0, n);
        cout << res.size() << " ";  // 1 2 5 14 42 132
    }
    cout << endl;

    return 0;
}
