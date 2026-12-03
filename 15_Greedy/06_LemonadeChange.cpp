/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                           06.  LEMONADE CHANGE                            ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : give the biggest notes as change first  Source : LC 860
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Lemonade costs 5. Customers pay with 5, 10 or 20, in order. You
 *    start with no money. Can you give correct change to everyone?
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        [5, 5, 5, 10, 20]     → true
 *        [5, 5, 10, 10, 20]    → false
 *
 *  How to identify  (WHY GREEDY?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "make change", process customers in order
 *  ✔ Reason  : for a 20 we need 15 change: 10+5 or 5+5+5. Prefer
 *    10+5 — a 5 is MORE useful later (it can serve both 10 and 20
 *    payers), a 10 can only help with a 20.
 *
 *        pay   action                       fives  tens  ok?
 *        ───   ──────────────────────────   ─────  ────  ───
 *         5    keep                           1     0     ✔
 *         5    keep                           2     0     ✔
 *        10    give 5                         1     1     ✔
 *        10    give 5                         0     2     ✔
 *        20    need 10+5: no 5! 5+5+5: no     0     2     ✘ false
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME      SPACE
 *   ───────────────────────────────  ────────  ──────
 *   1. count 5s and 10s, greedy      O(n)      O(1)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Count notes ->  for 20 try 10+5 before 5+5+5
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

bool lemonadeChange(const vector<int>& bills) {
    int five = 0, ten = 0;
    for (int b : bills) {
        if (b == 5) five++;
        else if (b == 10) {
            if (five == 0) return false;
            five--; ten++;
        } else {
            if (ten > 0 && five > 0) { ten--; five--; }     // best change
            else if (five >= 3) five -= 3;
            else return false;
        }
    }
    return true;
}

int main() {

    cout << lemonadeChange({5, 5, 5, 10, 20})
         << lemonadeChange({5, 5, 10, 10, 20})
         << lemonadeChange({5, 5, 5, 5, 20, 20}) << endl;   // 100

    return 0;
}
