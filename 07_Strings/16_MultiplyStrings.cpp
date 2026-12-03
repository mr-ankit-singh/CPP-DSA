/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                          16.  ★ MULTIPLY STRINGS                          ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : grade-school multiplication  Source : LeetCode 43
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Multiply two non-negative numbers given as strings (they can be
 *    200 digits long, so no int / long long). Return the product as a
 *    string.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        "123" × "456"   → "56088"
 *        "2" × "3"       → "6"
 *        "0" × "9133"    → "0"
 *
 *  How to identify  (WHY POSITION ARRAY?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "big numbers as strings", "without converting"
 *  ✔ Reason  : digit i of a (from the left) times digit j of b lands
 *    at positions [i + j, i + j + 1] of the result (length m + n)
 *
 *              1   2   3            a (indexes 0 1 2)
 *          ×   4   5   6            b (indexes 0 1 2)
 *          ─────────────
 *        pos: 0   1   2   3   4     result has m + n = 6 slots (0..5)
 *
 *        a[2]·b[2] = 3·6 = 18 → goes to pos 5 (+ carry to 4)
 *        a[i]·b[j]          → add to pos i+j+1, carry into pos i+j
 *
 *  Filling the position array (right to left)
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        i j  a·b   pos i+j+1 gets      array after (pos 0..5)
 *        ─ ─  ───   ──────────────────  ──────────────────────
 *        2 2  18    18 → 8, carry 1     0 0 0 0 1 8
 *        2 1  15    15+1=16 → 6, c 1    0 0 0 1 6 8
 *        2 0  12    12+1=13 → 3, c 1    0 0 1 3 6 8
 *        1 2  12    12+6=18 → 8, c 1    0 0 1 4 8 8
 *        1 1  10    10+4=14 → 4, c 1    0 0 2 4 8 8
 *        1 0   8     8+2=10 → 0, c 1    0 1 0 4 8 8
 *        0 2   6     6+4=10 → 0, c 1    0 1 1 0 8 8
 *        0 1   5     5+1= 6 → 6, c 0    0 1 6 0 8 8
 *        0 0   4     4+1= 5 → 5, c 0    0 5 6 0 8 8
 *
 *        skip leading zeros → "56088" ✔
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME      SPACE
 *   ───────────────────────────────  ────────  ──────
 *   1. multiply by each digit, add   O(m × n)  O(m + n)
 *      the partial rows as strings
 *   2. position array  (best)        O(m × n)  O(m + n)
 */


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Position array (BEST) ->  a[i]·b[j] goes to slots i+j and i+j+1
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
#include <vector>
using namespace std;

string multiply(const string& a, const string& b) {
    int m = a.size(), n = b.size();
    vector<int> pos(m + n, 0);
    for (int i = m - 1; i >= 0; i--)
        for (int j = n - 1; j >= 0; j--) {
            int mul = (a[i] - '0') * (b[j] - '0');
            int sum = mul + pos[i + j + 1];
            pos[i + j + 1] = sum % 10;
            pos[i + j] += sum / 10;         // carry
        }
    string res;
    for (int d : pos)
        if (!(res.empty() && d == 0)) res += char('0' + d);    // skip zeros
    return res.empty() ? "0" : res;
}

int main() {

    cout << multiply("123", "456") << " " << multiply("2", "3") << " "
         << multiply("0", "9133") << endl;  // 56088 6 0
    cout << multiply("99999999999", "99999999999") << endl;
    // 9999999999800000000001

    return 0;
}
