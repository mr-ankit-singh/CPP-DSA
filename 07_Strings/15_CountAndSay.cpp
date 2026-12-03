/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                            15.  COUNT AND SAY                             ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : run-length encoding, repeated n times  Source : LC 38
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ term(1) = "1". term(n) = "read aloud" term(n-1): for each group
 *    of equal digits say COUNT then DIGIT.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        1:  1
 *        2:  11          "one 1"
 *        3:  21          "two 1s"
 *        4:  1211        "one 2, one 1"
 *        5:  111221      "one 1, one 2, two 1s"
 *        6:  312211
 *
 *  How to identify  (WHY RUN-LENGTH?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "describe consecutive groups" = run-length encoding
 *  ✔ Reason  : scan with two pointers: i = group start, j moves while
 *    the digit is the same. Append (j - i) and the digit.
 *
 *        "1211":
 *         i=0: group "1"  (len 1)  → "11"
 *         i=1: group "2"  (len 1)  → "12"
 *         i=2: group "11" (len 2)  → "21"
 *                                    "11" + "12" + "21" = "111221" ✔
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME                SPACE
 *   ───────────────────────────────  ──────────────────  ──────
 *   1. recursion                     O(total length)     O(n) stack
 *   2. iterative RLE  (best)         O(total length)     O(len)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Recursion ->  say(term(n - 1))
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
using namespace std;

string countAndSay(int n) {
    if (n == 1) return "1";
    string prev = countAndSay(n - 1), res;
    for (int i = 0; i < (int)prev.size(); ) {
        int j = i;
        while (j < (int)prev.size() && prev[j] == prev[i]) j++;
        res += to_string(j - i) + prev[i];
        i = j;
    }
    return res;
}

int main() {

    cout << countAndSay(4) << " " << countAndSay(5) << endl;   // 1211 111221

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Iterative (BEST) ->  build term 2, 3, ..., n
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
using namespace std;

string countAndSay(int n) {
    string cur = "1";
    for (int t = 2; t <= n; t++) {
        string next;
        for (int i = 0; i < (int)cur.size(); ) {
            int j = i;
            while (j < (int)cur.size() && cur[j] == cur[i]) j++;
            next += char('0' + (j - i));    // counts are always <= 3
            next += cur[i];
            i = j;
        }
        cur = next;
    }
    return cur;
}

int main() {

    for (int n = 1; n <= 6; n++) cout << countAndSay(n) << " ";
    cout << endl;                           // 1 11 21 1211 111221 312211

    return 0;
}
