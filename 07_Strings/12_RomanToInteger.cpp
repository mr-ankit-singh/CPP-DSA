/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                12.  ROMAN TO INTEGER  (+ INTEGER TO ROMAN)                ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : look ahead one char  /  greedy table  Source : LC 13, 12
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ (a) Convert a Roman numeral to an integer
 *  ✔ (b) Convert an integer (1..3999) to a Roman numeral
 *
 *        I=1  V=5  X=10  L=50  C=100  D=500  M=1000
 *        Subtract rule: a SMALLER symbol before a BIGGER one is
 *        subtracted:  IV=4  IX=9  XL=40  XC=90  CD=400  CM=900
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        "III" → 3      "LVIII" → 58      "MCMXCIV" → 1994
 *        1994 → "MCMXCIV"     3749 → "MMMDCCXLIX"
 *
 *  How to identify  (WHY LOOK AHEAD?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Roman → int: add each symbol, BUT if the next symbol is bigger,
 *    this one is subtracted
 *
 *        M   C   M   X   C   I   V
 *        1000 100 1000 10 100 1   5
 *
 *        i  sym  value  next bigger?   action    total
 *        ─  ───  ─────  ────────────   ───────   ─────
 *        0   M   1000   C no           +1000      1000
 *        1   C    100   M yes          -100        900
 *        2   M   1000   X no           +1000      1900
 *        3   X     10   C yes          -10        1890
 *        4   C    100   I no           +100       1990
 *        5   I      1   V yes          -1         1989
 *        6   V      5   (end)          +5         1994 ✔
 *
 *  ✔ Int → Roman: GREEDY with the 13 values (including the
 *    subtractive pairs), biggest first: take it while it fits
 *
 *        1994: M(1000) → 994: CM(900) → 94: XC(90) → 4: IV(4) → 0
 *              "M" + "CM" + "XC" + "IV" = "MCMXCIV" ✔
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME      SPACE
 *   ───────────────────────────────  ────────  ──────
 *   roman → int: compare with next   O(n)      O(1)
 *   int → roman: greedy 13 values    O(1)      O(1)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Roman to integer ->  subtract if the next symbol is bigger
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
using namespace std;

int val(char c) {
    switch (c) {
        case 'I': return 1;    case 'V': return 5;    case 'X': return 10;
        case 'L': return 50;   case 'C': return 100;  case 'D': return 500;
        default: return 1000;
    }
}

int romanToInt(const string& s) {
    int total = 0;
    for (int i = 0; i < (int)s.size(); i++) {
        int v = val(s[i]);
        if (i + 1 < (int)s.size() && v < val(s[i + 1])) total -= v;
        else total += v;
    }
    return total;
}

int main() {

    cout << romanToInt("III") << " " << romanToInt("LVIII") << " "
         << romanToInt("MCMXCIV") << endl;  // 3 58 1994

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Integer to Roman ->  greedy over the 13 values
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
using namespace std;

string intToRoman(int num) {
    int v[] = {1000, 900, 500, 400, 100, 90, 50, 40, 10, 9, 5, 4, 1};
    string s[] = {"M", "CM", "D", "CD", "C", "XC", "L", "XL", "X", "IX",
                  "V", "IV", "I"};
    string res;
    for (int i = 0; i < 13; i++)
        while (num >= v[i]) { res += s[i]; num -= v[i]; }
    return res;
}

int main() {

    cout << intToRoman(1994) << " " << intToRoman(3749) << " "
         << intToRoman(58) << endl;         // MCMXCIV MMMDCCXLIX LVIII

    return 0;
}
