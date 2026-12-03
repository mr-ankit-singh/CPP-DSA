/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                 12.  ★ VALID PARENTHESIS STRING  (with *)                 ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : track the RANGE of possible open counts  Source : LC 678
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ s has '(', ')' and '*'. A '*' can be '(', ')' or empty. Can s be
 *    a valid bracket string?
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        "()"      → true       "(*)"    → true
 *        "(*))"    → true       ")("     → false
 *        "(((*)"   → false
 *
 *  How to identify  (WHY A RANGE?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : brackets + a wildcard with several meanings
 *  ✔ Brute   : try 3 options for each '*' → 3ᵏ ✘
 *  ✔ Reason  : we only need the number of UNMATCHED '(' (open count).
 *    With '*' it is not one number but a RANGE [lo, hi]:
 *        '('  → lo+1, hi+1
 *        ')'  → lo-1, hi-1
 *        '*'  → lo-1 (as ')'),  hi+1 (as '(')
 *    hi < 0 → too many ')' even in the best case → false
 *    lo < 0 → clamp to 0 (we would not choose a ')' that breaks it)
 *    end: valid if lo == 0 (zero open is possible)
 *
 *        s = ( * ) )
 *
 *        char   lo    hi     note
 *        ────   ───   ───    ─────────────────────
 *         (      1     1
 *         *      0     2     * as ')' or '('
 *         )      0     1     lo -1 → clamp 0
 *         )      0     0     lo -1 → clamp 0
 *        end: lo == 0 → true ✔   (* acted as '(')
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME      SPACE
 *   ───────────────────────────────  ────────  ──────
 *   1. two stacks (indexes of '('    O(n)      O(n)
 *      and '*'), match leftovers
 *   2. lo / hi range  (best)         O(n)      O(1)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Two stacks ->  ')' uses '(' first, then '*'; leftover '(' need a
│                 '*' to their RIGHT
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
#include <vector>
using namespace std;

bool checkValidString(const string& s) {
    vector<int> open, star;
    for (int i = 0; i < (int)s.size(); i++) {
        if (s[i] == '(') open.push_back(i);
        else if (s[i] == '*') star.push_back(i);
        else {
            if (!open.empty()) open.pop_back();
            else if (!star.empty()) star.pop_back();
            else return false;
        }
    }
    while (!open.empty()) {
        if (star.empty() || star.back() < open.back()) return false;
        open.pop_back();
        star.pop_back();
    }
    return true;
}

int main() {

    for (string s : {"()", "(*)", "(*))", ")(", "(((*)"})
        cout << checkValidString(s);
    cout << endl;                           // 11100

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Range of open counts (BEST) ->  [lo, hi]
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

bool checkValidString(const string& s) {
    int lo = 0, hi = 0;
    for (char c : s) {
        if (c == '(') { lo++; hi++; }
        else if (c == ')') { lo--; hi--; }
        else { lo--; hi++; }
        if (hi < 0) return false;           // too many ')'
        lo = max(lo, 0);
    }
    return lo == 0;
}

int main() {

    for (string s : {"()", "(*)", "(*))", ")(", "(((*)", "*()(*"})
        cout << checkValidString(s);
    cout << endl;                           // 111001

    return 0;
}
