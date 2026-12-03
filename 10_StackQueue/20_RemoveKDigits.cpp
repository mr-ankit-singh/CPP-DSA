/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                          20.  ★ REMOVE K DIGITS                           ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Increasing stack + greedy   Source : LeetCode 402
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ num is a string of digits. Remove exactly k digits so that the
 *    remaining number is as SMALL as possible. No leading zeros
 *    (return "0" if empty).
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        num = "1432219",  k = 3   → "1219"
 *        num = "10200",    k = 1   → "200"     (leading 0 removed)
 *        num = "10",       k = 2   → "0"
 *
 *  How to identify  (WHY MONOTONIC STACK?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "remove k characters to get the smallest / largest
 *    result" (order of the rest stays the same)
 *  ✔ Greedy  : the LEFTMOST digits matter most. If a digit is bigger
 *    than the digit right after it, removing it makes the number
 *    smaller (a "peak" should go).
 *        keep digits in an INCREASING stack: while the top is bigger
 *        than the new digit and we can still remove (k > 0), pop.
 *    If k is still > 0 at the end, remove from the BACK (biggest tail).
 *
 *  Stack state step by step  ("1432219", k = 3)
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        digit  pop while top > digit (k left)     stack     k
 *        ─────  ──────────────────────────────     ───────   ─
 *        1      -                                   1         3
 *        4      -                                   1 4       3
 *        3      pop 4                               1 3       2
 *        2      pop 3                               1 2       1
 *        2      - (2 == 2)                          1 2 2     1
 *        1      pop 2                               1 2 1     0
 *        9      k = 0, no more pops                 1 2 1 9   0
 *
 *        result "1219" ✔
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME      SPACE
 *   ───────────────────────────────  ────────  ──────
 *   1. k times: remove the first     O(n × k)  O(n)
 *      "peak" digit
 *   2. increasing stack  (best)      O(n)      O(n)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  k passes ->  each pass removes the first digit bigger than its next
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
using namespace std;

string removeK(string num, int k) {
    while (k--) {
        int i = 0;
        while (i + 1 < (int)num.size() && num[i] <= num[i + 1]) i++;
        num.erase(i, 1);                    // remove the first peak
    }
    int start = 0;
    while (start < (int)num.size() - 1 && num[start] == '0') start++;
    num = num.substr(start);
    return num.empty() ? "0" : num;
}

int main() {

    cout << removeK("1432219", 3) << " " << removeK("10200", 1) << " "
         << removeK("10", 2) << endl;       // 1219 200 0

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Increasing stack (BEST) ->  pop bigger tops while k > 0
│  ✔ A string works as the stack (push_back / pop_back / back)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
using namespace std;

string removeKdigits(const string& num, int k) {
    string st;
    for (char d : num) {
        while (k > 0 && !st.empty() && st.back() > d) {
            st.pop_back();
            k--;
        }
        st.push_back(d);
    }
    while (k-- > 0 && !st.empty()) st.pop_back();       // trim the tail
    int start = 0;
    while (start < (int)st.size() && st[start] == '0') start++;
    string res = st.substr(start);
    return res.empty() ? "0" : res;
}

int main() {

    cout << removeKdigits("1432219", 3) << endl;    // 1219
    cout << removeKdigits("10200", 1) << endl;      // 200
    cout << removeKdigits("10", 2) << endl;         // 0
    cout << removeKdigits("12345", 2) << endl;      // 123

    return 0;
}
