/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                        BINARY SEARCH ON THE ANSWER                        ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  What is it?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ We don't search INSIDE an array. We search the RANGE OF POSSIBLE
 *    ANSWERS (speed, capacity, days, distance ...).
 *  ✔ Needs a check function  ok(x) = "can we do it with value x?"
 *    that is MONOTONIC:
 *
 *        x     :  1    2    3    4    5    6    7    8
 *        ok(x) :  N    N    N    Y    Y    Y    Y    Y
 *                                ▲
 *                     answer = smallest x with ok(x) = YES
 *
 *  ✔ Binary search finds that first YES with O(log(range)) checks.
 *    Total = O(log(range) × cost of ok)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  HOW TO RECOGNISE IT                                                 ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ The question asks for a MINIMUM or MAXIMUM value
 *  ✔ For a GUESSED value, checking "is it possible?" is EASY (greedy
 *    O(n) scan), but computing the best value directly is HARD
 *  ✔ Words: "minimum speed / capacity / time / days so that ...",
 *    "minimize the maximum", "maximize the minimum", "at least / at
 *    most k"
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  TEMPLATE  (find the minimum x with ok(x) = true)                    ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        lo = smallest possible answer
 *        hi = largest possible answer   (ok(hi) is surely true)
 *        while (lo < hi):
 *            mid = lo + (hi - lo) / 2
 *            if ok(mid): hi = mid        ◄ mid works, try smaller
 *            else      : lo = mid + 1    ◄ mid fails, need bigger
 *        return lo
 *
 *  ✔ For the MAXIMUM x with ok(x) = true (YES ... YES NO NO):
 *        mid = lo + (hi - lo + 1) / 2    ◄ round UP or it loops forever
 *        if ok(mid): lo = mid
 *        else      : hi = mid - 1
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  EXAMPLE STORY  —  "Koko eats bananas"                               ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        piles = [3, 6, 7, 11], hours h = 8. Minimum speed k?
 *
 *        hours(k) = sum of ceil(pile / k)
 *
 *        k      :   1    2    3    4    5    6   ...   11
 *        hours  :  27   15   10    8    8    6   ...    4
 *        <= 8 ? :   N    N    N    Y    Y    Y          Y
 *                                  ▲ answer = 4
 *
 *        range of k = 1 .. max(pile) = 11 → ~4 checks instead of 11
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   4)  PICKING lo AND hi                                                   ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   QUESTION                       lo                hi
 *   ─────────────────────────────  ────────────────  ─────────────────
 *   min eating speed               1                 max pile
 *   min ship capacity              max weight        sum of weights
 *   split array, minimize max      max element       sum of array
 *   max min distance (cows)        1 (or 0)          max - min position
 *   min days for bouquets          min bloom day     max bloom day
 *   integer square root            0                 x
 */


/*
┌── Template ───────────────────────────────────────────────────────────────┐
│  Minimum x with ok(x) ->  Koko: smallest speed that finishes in h
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {

    vector<int> piles = {3, 6, 7, 11};
    int h = 8;
    auto ok = [&](int k) {                  // can finish at speed k?
        long long hours = 0;
        for (int p : piles) hours += (p + k - 1) / k;   // ceil
        return hours <= h;
    };

    int lo = 1, hi = *max_element(piles.begin(), piles.end());
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (ok(mid)) hi = mid;
        else lo = mid + 1;
    }
    cout << lo << endl;                     // 4

    return 0;
}


/*
┌── Template ───────────────────────────────────────────────────────────────┐
│  Maximum x with ok(x) ->  largest x with x * x <= n (integer sqrt)
│  ✔ Round mid UP: mid = lo + (hi - lo + 1) / 2
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
using namespace std;

int main() {

    long long n = 50;
    auto ok = [&](long long x) { return x * x <= n; };
    long long lo = 0, hi = n;
    while (lo < hi) {
        long long mid = lo + (hi - lo + 1) / 2;     // round up
        if (ok(mid)) lo = mid;
        else hi = mid - 1;
    }
    cout << lo << endl;                     // 7  (7² = 49 <= 50 < 64)

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  See the YES / NO line ->  print ok(k) for every k (Koko)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {

    vector<int> piles = {3, 6, 7, 11};
    int h = 8;
    for (int k = 1; k <= 11; k++) {
        long long hours = 0;
        for (int p : piles) hours += (p + k - 1) / k;
        cout << k << ":" << (hours <= h ? "Y" : "N") << " ";
    }
    cout << endl;   // 1:N 2:N 3:N 4:Y 5:Y 6:Y 7:Y 8:Y 9:Y 10:Y 11:Y

    return 0;
}
