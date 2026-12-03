/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                         16.  ★ ONLINE STOCK SPAN                          ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Previous greater (stack of {price, span})  Source : LC 901
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Prices arrive one per day. The SPAN of today = number of
 *    consecutive days (ending today, going back) with price <= today's
 *    price. Return the span for each new price.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        price : 100  80  60  70  60  75  85
 *        span  :   1   1   1   2   1   4   6
 *
 *        day 5 (75): looking back: 60 ✔ 70 ✔ 60 ✔ 80 ✘ stop → span 4
 *
 *        price
 *        100 │ █
 *         85 │ █                 █
 *         80 │ █  █              █
 *         75 │ █  █           █  █
 *         70 │ █  █     █     █  █
 *         60 │ █  █  █  █  █  █  █
 *            └─────────────────────
 *              0  1  2  3  4  5  6
 *
 *  How to identify  (WHY MONOTONIC STACK?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "how far back until a GREATER value" = PREVIOUS
 *    GREATER element, and the data comes ONLINE (one at a time)
 *  ✔ Reason  : keep a DECREASING stack of {price, span}. A new price
 *    pops every price <= it and ABSORBS their spans (those days are
 *    covered by today forever). Whatever is left on top is the
 *    previous greater day, which stops the span.
 *
 *  Stack state step by step  ({price, span})
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        price   pop (<= price) and add their spans     stack after
 *        ─────   ────────────────────────────────────   ───────────────────
 *        100     -                         span 1       {100,1}
 *        80      -                         span 1       {100,1} {80,1}
 *        60      -                         span 1       ... {60,1}
 *        70      pop {60,1}                span 1+1=2   {100,1} {80,1} {70,2}
 *        60      -                         span 1       ... {70,2} {60,1}
 *        75      pop {60,1}, {70,2}        span 1+1+2=4 {100,1} {80,1} {75,4}
 *        85      pop {75,4}, {80,1}        span 1+4+1=6 {100,1} {85,6}
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME per call    SPACE
 *   ───────────────────────────────  ───────────────  ──────
 *   1. keep all prices, scan back    O(n)             O(n)
 *   2. monotonic stack with spans    O(1) amortized   O(n)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Brute force ->  store every price, walk back while <= today
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

class StockSpanner {
    vector<int> prices;
public:
    int next(int price) {
        prices.push_back(price);
        int span = 0;
        for (int i = prices.size() - 1; i >= 0 && prices[i] <= price; i--)
            span++;
        return span;
    }
};

int main() {

    StockSpanner s;
    for (int p : {100, 80, 60, 70, 60, 75, 85}) cout << s.next(p) << " ";
    cout << endl;                           // 1 1 1 2 1 4 6

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Monotonic stack of {price, span} (BEST) ->  absorb smaller spans
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

class StockSpanner {
    vector<pair<int, int>> st;              // {price, span}, decreasing
public:
    int next(int price) {
        int span = 1;
        while (!st.empty() && st.back().first <= price) {
            span += st.back().second;       // absorb
            st.pop_back();
        }
        st.push_back({price, span});
        return span;
    }
};

int main() {

    StockSpanner s;
    for (int p : {100, 80, 60, 70, 60, 75, 85}) cout << s.next(p) << " ";
    cout << endl;                           // 1 1 1 2 1 4 6

    StockSpanner t;
    for (int p : {31, 41, 48, 59, 79}) cout << t.next(p) << " ";
    cout << endl;                           // 1 2 3 4 5

    return 0;
}
