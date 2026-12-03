/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                     17.  ADD STRINGS  (+ ADD BINARY)                      ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : add from the right with a carry  Source : LC 415, LC 67
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Add two non-negative numbers given as strings (decimal), and the
 *    same for binary strings. No conversion to int (too long).
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        "11" + "123"     → "134"
 *        "456" + "77"     → "533"
 *        binary "1010" + "1011" → "10101"
 *
 *  How to identify  (WHY RIGHT TO LEFT?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "big number as a string", "add / sum of strings"
 *  ✔ Reason  : exactly like adding on paper: start at the LAST digits,
 *    keep a carry, move left; a missing digit counts as 0
 *
 *            4 5 6
 *        +     7 7
 *        ─────────
 *        col  i  j   a  b  carry in  sum  digit  carry out
 *        ───  ─  ─   ─  ─  ────────  ───  ─────  ─────────
 *        1    2  1   6  7     0       13    3        1
 *        2    1  0   5  7     1       13    3        1
 *        3    0  -   4  0     1        5    5        0
 *                                             → "533" ✔
 *
 *  ✔ Binary: same loop with base 2 (sum % 2, sum / 2)
 *  ✔ Digits come out right-to-left → push_back, reverse once
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME            SPACE
 *   ───────────────────────────────  ──────────────  ──────────
 *   1. two pointers + carry          O(max(m, n))    O(max) out
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Any base ->  digits from the right, carry, reverse at the end
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

string addBase(const string& a, const string& b, int base) {
    int i = a.size() - 1, j = b.size() - 1, carry = 0;
    string res;
    while (i >= 0 || j >= 0 || carry) {
        int sum = carry;
        if (i >= 0) sum += a[i--] - '0';
        if (j >= 0) sum += b[j--] - '0';
        res.push_back('0' + sum % base);
        carry = sum / base;
    }
    reverse(res.begin(), res.end());
    return res;
}

int main() {

    cout << addBase("11", "123", 10) << " " << addBase("456", "77", 10)
         << " " << addBase("0", "0", 10) << endl;       // 134 533 0
    cout << addBase("1010", "1011", 2) << " " << addBase("11", "1", 2)
         << endl;                                       // 10101 100

    return 0;
}
