/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                 02.  STL STRING FUNCTIONS  —  CHEAT SHEET                 ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   FUNCTION                     WHAT IT DOES                 COST
 *   ───────────────────────────  ───────────────────────────  ─────────
 *   s.size(), s.empty()          length, is empty             O(1)
 *   s.substr(pos, len)           copy of a piece              O(len)
 *   s.find(t), s.find(c, pos)    first index or npos          O(n × m)
 *   s.rfind(t)                   last index or npos           O(n × m)
 *   s.insert(pos, t)             insert                       O(n)
 *   s.erase(pos, len)            delete a piece               O(n)
 *   s.replace(pos, len, t)       replace a piece              O(n)
 *   s.compare(t)                 <0, 0, >0                    O(n)
 *   s.back(), s.front()          last / first char            O(1)
 *   to_string(42)                "42"                         O(digits)
 *   stoi("42"), stoll, stod      text → number                O(digits)
 *   reverse(b, e), sort(b, e)    <algorithm>                  O(n), O(n log n)
 *   count(b, e, c)               how many c                   O(n)
 *   stringstream ss(s); ss >> w  split by spaces              O(n)
 *   getline(ss, part, ',')       split by any char            O(n)
 *
 *  ✔ npos = "not found" (a huge number). Always compare:
 *        if (s.find(t) != string::npos) ...
 *
 *  substr picture
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        s = "interview"
 *             0 1 2 3 4 5 6 7 8
 *             i n t e r v i e w
 *                   └──────┘
 *        s.substr(3, 4) = "ervi"     (start 3, take 4 chars)
 *        s.substr(5)    = "view"     (start 5, till the end)
 */


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  substr / find / erase / insert / replace
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
using namespace std;

int main() {

    string s = "interview";
    cout << s.substr(3, 4) << " " << s.substr(5) << endl;   // ervi view
    cout << s.find("view") << " " << s.find('e') << " "
         << s.rfind('e') << endl;                           // 5 3 7
    cout << (s.find("xyz") == string::npos) << endl;        // 1

    string t = "hello world";
    t.erase(5, 6);                          // "hello"
    t.insert(0, ">> ");                     // ">> hello"
    t.replace(3, 5, "HELLO");               // ">> HELLO"
    cout << t << endl;                      // >> HELLO

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Numbers <-> strings, reverse, sort, count
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

int main() {

    string n = to_string(2024);
    cout << n + "!" << " " << stoi("123") + 1 << endl;      // 2024! 124

    string s = "banana";
    cout << count(s.begin(), s.end(), 'a') << endl;         // 3
    reverse(s.begin(), s.end());
    cout << s << endl;                      // ananab
    sort(s.begin(), s.end());
    cout << s << endl;                      // aaabnn

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Split a string ->  stringstream by spaces, getline by any char
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
#include <sstream>
#include <vector>
using namespace std;

int main() {

    stringstream ss("  the   sky is  blue ");
    string w;
    while (ss >> w) cout << "[" << w << "]";   // skips extra spaces
    cout << endl;                           // [the][sky][is][blue]

    stringstream cs("10,20,,30");
    string part;
    vector<string> parts;
    while (getline(cs, part, ',')) parts.push_back(part);
    cout << parts.size() << " [" << parts[2] << "]" << endl;    // 4 []

    return 0;
}
