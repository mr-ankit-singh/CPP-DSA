/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║            26.  BEST TIME TO BUY AND SELL STOCK WITH COOLDOWN             ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : State machine DP            Source : LeetCode 309
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ prices[i] = price on day i. Buy and sell as many times as you
 *    like, but hold at most ONE share, and after SELLING you must rest
 *    one day (cooldown). Maximum profit?
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        prices = [1, 2, 3, 0, 2]   → 3
 *
 *        day:    0     1     2     3     4
 *        price:  1     2     3     0     2
 *               buy  sell  cool   buy  sell     (2-1) + (2-0) = 3
 *
 *  How to identify  (WHY DP?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : buy / sell with RULES (cooldown, fee, at most k trades)
 *  ✔ What do I need to know on each day to decide? Whether I HOLD a
 *    share, or just SOLD (so today is cooldown), or am free (REST).
 *    That small "situation" is the STATE → state machine DP.
 *
 *  The state machine
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *                  buy (-price)
 *          ┌──────────────────────────┐
 *          │                          ▼
 *        ┌──────┐                 ┌──────┐
 *        │ REST │                 │ HOLD │ ◄─┐ keep holding
 *        └──────┘                 └──────┘ ──┘
 *          ▲  ▲ │ rest                │
 *          │  └─┘                     │ sell (+price)
 *          │                          ▼
 *          │      cooldown        ┌──────┐
 *          └──────────────────────│ SOLD │
 *                                 └──────┘
 *
 *  STATE + RECURRENCE  (profit at the END of day i)
 *  ────────────────────────────────────────────────────────────────────────────
 *        hold[i] = max(hold[i-1],              keep holding
 *                      rest[i-1] - price[i])   buy today (only from rest)
 *        sold[i] = hold[i-1] + price[i]        sell today
 *        rest[i] = max(rest[i-1], sold[i-1])   do nothing / cooldown ends
 *        base  : hold = -price[0], sold = -INF, rest = 0
 *        answer: max(sold[n-1], rest[n-1])
 *
 *  Table filled day by day
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        day  price   hold            sold           rest
 *        ───  ─────   ─────────────   ────────────   ──────────────
 *         0     1     -1              -inf            0
 *         1     2     max(-1, 0-2)=-1 -1+2 = 1        max(0,-inf)= 0
 *         2     3     max(-1, 0-3)=-1 -1+3 = 2        max(0, 1)  = 1
 *         3     0     max(-1, 1-0)= 1 -1+0 = -1       max(1, 2)  = 2
 *         4     2     max(1, 2-2) = 1  1+2 = 3        max(2, -1) = 2
 *                                      ▲ answer max(3, 2) = 3 ✔
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME      SPACE
 *   ───────────────────────────────  ────────  ──────
 *   1. recursion (day, holding)      O(2^n)    O(n)
 *   2. memoization (day, holding)    O(n)      O(n)
 *   3. tabulation (3 state arrays)   O(n)      O(n)
 *   4. 3 variables                   O(n)      O(1)
 */


/*
┌── Version 1 ──────────────────────────────────────────────────────────────┐
│  Recursion ->  f(day, holding): buy / sell / skip
│  ✔ After selling, jump to day + 2 (cooldown)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

vector<int> p = {1, 2, 3, 0, 2};

int f(int day, bool holding) {
    if (day >= (int)p.size()) return 0;
    int skip = f(day + 1, holding);
    if (holding) return max(skip, p[day] + f(day + 2, false));   // sell
    return max(skip, -p[day] + f(day + 1, true));                // buy
}

int main() {

    cout << f(0, false) << endl;            // 3

    return 0;
}


/*
┌── Version 2 ──────────────────────────────────────────────────────────────┐
│  Memoization ->  memo[day][holding]
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <climits>
#include <algorithm>
using namespace std;

vector<int> p = {6, 1, 6, 4, 3, 0, 2};
vector<vector<int>> memo;

int f(int day, int holding) {
    if (day >= (int)p.size()) return 0;
    int& m = memo[day][holding];
    if (m != INT_MIN) return m;
    int skip = f(day + 1, holding);
    if (holding) return m = max(skip, p[day] + f(day + 2, 0));
    return m = max(skip, -p[day] + f(day + 1, 1));
}

int main() {

    memo.assign(p.size(), vector<int>(2, INT_MIN));
    cout << f(0, 0) << endl;                // 7  (buy 1 sell 6, buy 0 sell 2)

    return 0;
}


/*
┌── Version 3 ──────────────────────────────────────────────────────────────┐
│  Tabulation ->  hold[], sold[], rest[] arrays, print the table
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <climits>
#include <algorithm>
using namespace std;

int main() {

    vector<int> p = {1, 2, 3, 0, 2};
    int n = p.size();
    const int NEG = INT_MIN / 2;
    vector<int> hold(n), sold(n), rest(n);
    hold[0] = -p[0]; sold[0] = NEG; rest[0] = 0;
    for (int i = 1; i < n; i++) {
        hold[i] = max(hold[i - 1], rest[i - 1] - p[i]);
        sold[i] = hold[i - 1] + p[i];
        rest[i] = max(rest[i - 1], sold[i - 1]);
    }
    for (int i = 0; i < n; i++)
        cout << "day " << i << ": hold " << hold[i] << ", sold "
             << (sold[i] == NEG ? -999 : sold[i]) << ", rest " << rest[i]
             << endl;
    // day 0: hold -1, sold -999, rest 0
    // day 1: hold -1, sold 1, rest 0
    // day 2: hold -1, sold 2, rest 1
    // day 3: hold 1, sold -1, rest 2
    // day 4: hold 1, sold 3, rest 2
    cout << max(sold[n - 1], rest[n - 1]) << endl;  // 3

    return 0;
}


/*
┌── Version 4 ──────────────────────────────────────────────────────────────┐
│  3 variables (BEST) ->  update all states from yesterday's values
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <climits>
#include <algorithm>
using namespace std;

int maxProfit(const vector<int>& p) {
    int hold = INT_MIN / 2, sold = INT_MIN / 2, rest = 0;
    for (int price : p) {
        int prevSold = sold;
        sold = hold + price;                // sell today
        hold = max(hold, rest - price);     // keep or buy
        rest = max(rest, prevSold);         // cooldown over
    }
    return max(sold, rest);
}

int main() {

    cout << maxProfit({1, 2, 3, 0, 2}) << " " << maxProfit({1}) << " "
         << maxProfit({6, 1, 6, 4, 3, 0, 2}) << endl;   // 3 0 7

    return 0;
}
