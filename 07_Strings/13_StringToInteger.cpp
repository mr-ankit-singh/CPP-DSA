/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                      13.  STRING TO INTEGER  (atoi)                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : careful parsing + overflow check  Source : LeetCode 8
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Convert s to a 32-bit int like C's atoi:
 *        1. skip leading spaces
 *        2. read an optional '+' or '-'
 *        3. read digits until a non-digit
 *        4. clamp to [INT_MIN, INT_MAX] on overflow
 *        5. no digits → 0
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        "42"            → 42
 *        "   -042"       → -42
 *        "1337c0d3"      → 1337          (stops at 'c')
 *        "0-1"           → 0
 *        "words 987"     → 0             (first char not a digit)
 *        "-91283472332"  → -2147483648   (clamped)
 *
 *  How to identify  (WHY A STATE-BY-STATE PARSE?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "parse / convert / validate" → walk with ONE index
 *    through clear phases, handle each edge case on purpose
 *
 *        "   -042abc"
 *         ^^^ │ │││ └─ stop: not a digit
 *         │   │ └┴┴─ digits: res = res*10 + d
 *         │   └ sign = -1
 *         └ spaces skipped
 *
 *  ✔ Overflow check BEFORE multiplying:
 *        res * 10 + d > INT_MAX
 *        ⟺ res > (INT_MAX - d) / 10
 *    (or keep res in long long and stop once it passes INT_MAX)
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME      SPACE
 *   ───────────────────────────────  ────────  ──────
 *   1. long long accumulator         O(n)      O(1)
 *   2. int with pre-check            O(n)      O(1)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  long long accumulator ->  clamp as soon as it leaves int range
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
#include <climits>
using namespace std;

int myAtoi(const string& s) {
    int i = 0, n = s.size(), sign = 1;
    while (i < n && s[i] == ' ') i++;                       // 1. spaces
    if (i < n && (s[i] == '+' || s[i] == '-'))              // 2. sign
        sign = (s[i++] == '-') ? -1 : 1;
    long long res = 0;
    while (i < n && isdigit(s[i])) {                        // 3. digits
        res = res * 10 + (s[i++] - '0');
        if (sign * res > INT_MAX) return INT_MAX;           // 4. clamp
        if (sign * res < INT_MIN) return INT_MIN;
    }
    return sign * res;
}

int main() {

    for (string s : {"42", "   -042", "1337c0d3", "0-1", "words 987",
                     "-91283472332", "+-12", ""})
        cout << myAtoi(s) << " ";
    cout << endl;   // 42 -42 1337 0 0 -2147483648 0 0

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  int only ->  check overflow before res * 10 + d
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
#include <climits>
using namespace std;

int myAtoi(const string& s) {
    int i = 0, n = s.size(), sign = 1, res = 0;
    while (i < n && s[i] == ' ') i++;
    if (i < n && (s[i] == '+' || s[i] == '-')) sign = (s[i++] == '-') ? -1 : 1;
    while (i < n && isdigit(s[i])) {
        int d = s[i++] - '0';
        if (res > (INT_MAX - d) / 10)                       // would overflow
            return sign == 1 ? INT_MAX : INT_MIN;
        res = res * 10 + d;
    }
    return sign * res;
}

int main() {

    for (string s : {"42", "   -042", "2147483647", "2147483648",
                     "-2147483648", "-2147483649"})
        cout << myAtoi(s) << " ";
    cout << endl;   // 42 -42 2147483647 2147483647 -2147483648 -2147483648

    return 0;
}
