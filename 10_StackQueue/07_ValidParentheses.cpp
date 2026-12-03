/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                          07.  VALID PARENTHESES                           ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Matching stack              Source : LeetCode 20
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ A string of ( ) [ ] { }. Valid if every open bracket is closed by
 *    the SAME type, in the correct ORDER.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        "()[]{}"   → true
 *        "{[()]}"   → true
 *        "(]"       → false   (wrong type)
 *        "([)]"     → false   (wrong order)
 *
 *  How to identify  (WHY STACK?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : brackets / nesting / "matching pairs"
 *  ✔ Reason  : a closing bracket must match the MOST RECENT open
 *    bracket that is still open → LIFO → stack.
 *
 *  Stack state step by step  ("{[()]}")
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        char   action                 stack (bottom → top)
 *        ────   ────────────────────   ────────────────────
 *        {      push                   {
 *        [      push                   { [
 *        (      push                   { [ (
 *        )      top is ( ✔  pop        { [
 *        ]      top is [ ✔  pop        {
 *        }      top is { ✔  pop        (empty)
 *        end    stack empty → VALID ✔
 *
 *        "([)]":  push ( , push [ , see ) but top is [ ✘ → INVALID
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME      SPACE
 *   ───────────────────────────────  ────────  ──────
 *   1. repeatedly delete "()" "[]"   O(n²)     O(n)
 *      "{}" until nothing changes
 *   2. stack  (best)                 O(n)      O(n)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Delete pairs repeatedly ->  valid if the string becomes empty
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
using namespace std;

bool isValid(string s) {
    bool changed = true;
    while (changed) {
        changed = false;
        for (string p : {"()", "[]", "{}"}) {
            size_t pos = s.find(p);
            if (pos != string::npos) { s.erase(pos, 2); changed = true; }
        }
    }
    return s.empty();
}

int main() {

    cout << boolalpha << isValid("{[()]}") << " " << isValid("([)]")
         << endl;                           // true false

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Stack (BEST) ->  push opens; a close must match the top
│  ✔ Trick: push the EXPECTED closing bracket, then just compare
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
#include <stack>
using namespace std;

bool isValid(const string& s) {
    stack<char> st;
    for (char c : s) {
        if (c == '(') st.push(')');
        else if (c == '[') st.push(']');
        else if (c == '{') st.push('}');
        else {
            if (st.empty() || st.top() != c) return false;
            st.pop();
        }
    }
    return st.empty();
}

int main() {

    cout << boolalpha;
    cout << isValid("()[]{}") << " " << isValid("{[()]}") << " "
         << isValid("(]") << " " << isValid("([)]") << " "
         << isValid("((") << endl;          // true true false false false

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Related: longest valid parentheses (LeetCode 32) ->  stack of indexes
│  ✔ Keep the index of the last unmatched ')' at the bottom as a wall
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
#include <stack>
#include <algorithm>
using namespace std;

int main() {

    string s = ")()())";
    stack<int> st;
    st.push(-1);                            // wall before the start
    int best = 0;
    for (int i = 0; i < (int)s.size(); i++) {
        if (s[i] == '(') st.push(i);
        else {
            st.pop();
            if (st.empty()) st.push(i);     // new wall
            else best = max(best, i - st.top());
        }
    }
    cout << best << endl;                   // 4  ("()()")

    return 0;
}
