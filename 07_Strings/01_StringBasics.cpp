/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║              01.  STRING BASICS  —  CHAR, ASCII, std::string              ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  A char is just a small number
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Every character is stored as a number (its ASCII code, 0..127)
 *
 *        char   code        char   code        char   code
 *        ────   ────        ────   ────        ────   ────
 *        '0'     48         'A'     65         'a'     97
 *        '1'     49         'B'     66         'b'     98
 *        '9'     57         'Z'     90         'z'    122
 *        ' '     32
 *
 *  ✔ Digits, upper case and lower case letters are each CONSECUTIVE
 *    → simple arithmetic gives you positions:
 *
 *        c - '0'        digit value        '7' - '0' = 55 - 48 = 7
 *        c - 'a'        letter index 0..25 'd' - 'a' = 100 - 97 = 3
 *        'a' + i        i-th letter        'a' + 2 = 'c'
 *        c - 'a' + 'A'  to upper case      'g' → 'G'
 *        c ^ 32         flip the case      'a'(97) ^ 32 = 'A'(65)
 *                       (upper and lower differ only in bit 5 = 32)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  std::string IN MEMORY                                               ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        string s = "code";
 *
 *          index:   0     1     2     3
 *                ┌─────┬─────┬─────┬─────┬──────┐
 *                │ 'c' │ 'o' │ 'd' │ 'e' │ '\0' │   size() = 4
 *                └─────┴─────┴─────┴─────┴──────┘
 *
 *  ✔ Works like vector<char>: s[i], size(), push_back, pop_back
 *  ✔ MUTABLE in C++ (s[0] = 'C' is fine) — unlike Java / Python
 *  ✔ s1 == s2, s1 < s2 compare letter by letter (dictionary order)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  ⚠ COST TRAPS                                                        ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   CODE                         COST          WHY
 *   ───────────────────────────  ────────────  ──────────────────────
 *   s += c                       O(1) amort.   like push_back ✔
 *   s = s + c                    O(n)          builds a NEW string ✘
 *   s = c + s  (in a loop)       O(n) each     → O(n²) total ✘
 *   s.substr(i, len)             O(len)        makes a copy
 *   s.find(t)                    O(n × m)      naive search
 *   pass by value f(string s)    O(n)          copy → use const &
 *
 *  ✔ Build backwards? push_back everything, reverse once at the end
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  CHARACTER CHECKS  (<cctype>)                                        ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        isdigit(c)  isalpha(c)  isalnum(c)  isspace(c)
 *        isupper(c)  islower(c)  toupper(c)  tolower(c)
 */


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  ASCII arithmetic ->  digits, letter index, case change
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
using namespace std;

int main() {

    cout << int('a') << " " << int('A') << " " << int('0') << endl;  // 97 65 48
    cout << '7' - '0' << " " << 'd' - 'a' << endl;          // 7 3
    cout << char('a' + 2) << " " << char('g' - 'a' + 'A') << endl;   // c G
    cout << char('a' ^ 32) << char('Q' ^ 32) << endl;       // Aq

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  std::string basics ->  index, modify, compare, build
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

int main() {

    string s = "code";
    s[0] = 'C';
    s += 's';
    cout << s << " " << s.size() << endl;   // Codes 5
    cout << (string("apple") < string("apply")) << endl;    // 1 ('e' < 'y')

    string built;
    for (char c = 'a'; c <= 'e'; c++) built.push_back(c);   // O(1) each
    reverse(built.begin(), built.end());                    // once
    cout << built << endl;                  // edcba

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  <cctype> helpers ->  count kinds of characters
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
#include <cctype>
using namespace std;

int main() {

    string s = "Hi 2 U!";
    int letters = 0, digits = 0, spaces = 0;
    for (char c : s) {
        if (isalpha(c)) letters++;
        else if (isdigit(c)) digits++;
        else if (isspace(c)) spaces++;
    }
    cout << letters << " " << digits << " " << spaces << endl;   // 3 1 2
    for (char& c : s) c = toupper(c);
    cout << s << endl;                      // HI 2 U!

    return 0;
}
