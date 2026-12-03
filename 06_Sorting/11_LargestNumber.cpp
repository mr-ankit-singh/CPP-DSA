/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                           11.  ★ LARGEST NUMBER                           ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : comparator  a + b > b + a  Source : LeetCode 179
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Arrange non-negative integers to form the LARGEST number; return
 *    it as a string
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        [10, 2]              → "210"
 *        [3, 30, 34, 5, 9]    → "9534330"
 *        [0, 0]               → "0"
 *
 *  How to identify  (WHY THIS COMPARATOR?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "arrange / concatenate to get the largest / smallest"
 *  ✔ Plain string sort fails:  "3" vs "30" — "30" > "3" as strings,
 *    but "3"+"30" = "330" is bigger than "30"+"3" = "303"
 *  ✔ Rule: put a before b  ⟺  a + b > b + a   (try both orders!)
 *
 *        a     b     a+b     b+a     a first?
 *        ──    ──    ─────   ─────   ────────
 *        3     30    330     303     yes
 *        3     34    334     343     no  → 34 first
 *        9     5     95      59      yes
 *        34    30    3430    3034    yes
 *
 *        sorted: 9 5 34 3 30  → "9534330" ✔
 *
 *  ✔ This order is consistent (transitive), so sort works
 *  ✔ Edge: all zeros → "000" must become "0"
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME                  SPACE
 *   ───────────────────────────────  ────────────────────  ──────
 *   1. try all permutations          O(n! × n)             O(n)
 *   2. sort with a+b > b+a  (best)   O(n log n × digits)   O(n)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  All permutations ->  only for tiny inputs
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

string largestNumber(vector<int> a) {
    sort(a.begin(), a.end());
    string best;
    do {
        string s;
        for (int x : a) s += to_string(x);
        if (s.size() > best.size() || s > best) best = s;
    } while (next_permutation(a.begin(), a.end()));
    return best[0] == '0' ? "0" : best;
}

int main() {

    cout << largestNumber({10, 2}) << " " << largestNumber({3, 30, 34, 5, 9})
         << endl;                           // 210 9534330

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Comparator a+b > b+a (BEST)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

string largestNumber(const vector<int>& nums) {
    vector<string> s;
    for (int x : nums) s.push_back(to_string(x));
    sort(s.begin(), s.end(), [](const string& a, const string& b) {
        return a + b > b + a;
    });
    if (s[0] == "0") return "0";            // everything is zero
    string res;
    for (auto& t : s) res += t;
    return res;
}

int main() {

    cout << largestNumber({10, 2}) << " " << largestNumber({3, 30, 34, 5, 9})
         << " " << largestNumber({0, 0}) << endl;      // 210 9534330 0

    return 0;
}
