/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                 HOW TO IDENTIFY A BINARY SEARCH QUESTION                  ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Signals
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ SIGNAL 1 — "sorted" array / rows / matrix, and O(log n) asked
 *  ✔ SIGNAL 2 — "first / last occurrence", "insert position",
 *    "smallest >= x", "count of x"
 *  ✔ SIGNAL 3 — "rotated sorted array", "peak", "bitonic", "mountain"
 *    (sorted in pieces)
 *  ✔ SIGNAL 4 — "minimum / maximum VALUE such that ..." with a
 *    yes/no check that is easy for a given value → search on ANSWER
 *  ✔ SIGNAL 5 — huge range (up to 10^9 or 10^18) but checking one
 *    value is cheap
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  KEYWORD → TYPE TABLE                                                ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   KEYWORD IN THE QUESTION            TYPE                    FILE
 *   ─────────────────────────────────  ──────────────────────  ──────
 *   find target in sorted              classic                 05
 *   first and last position            lower + upper bound     06
 *   insert position                    lower bound             07
 *   integer square root                answer search (max x)   08
 *   rotated sorted array               which half is sorted    09, 10
 *   peak element                       compare mid, mid + 1    11
 *   single element (pairs)             index parity            12
 *   sorted matrix                      flatten index           13
 *   minimum speed / capacity / days    answer search (min x)   14,15,18
 *   minimize the largest sum           answer search (min x)   16
 *   maximize the minimum distance      answer search (max x)   17
 *   kth missing number                 missing count at index  19
 *   median of two sorted arrays        partition search        20
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  DECISION FLOW                                                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *                    Is there something SORTED / MONOTONIC?
 *                ┌──────── NO ─────────┴──────── YES ────────┐
 *                ▼                                           ▼
 *      can I GUESS the answer and          Searching for a position
 *      check it easily (monotonic)?        in the data?
 *          │                              ┌──── YES ──┴── NO ──┐
 *       YES → binary search on            ▼                     ▼
 *             the ANSWER                exact → classic     "pieces" sorted
 *       NO  → not binary search         bound → lower/upper (rotated, peak)
 *                                                           → modified BS
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  THE 3 BUGS EVERYONE MAKES                                           ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ⚠ BUG 1  infinite loop: lo = mid with mid rounded DOWN
 *        fix: when you write lo = mid, use mid = lo + (hi - lo + 1) / 2
 *  ⚠ BUG 2  overflow: (lo + hi) / 2, or mid * mid in int
 *        fix: lo + (hi - lo) / 2, and long long for mid * mid
 *  ⚠ BUG 3  wrong bounds: hi = n - 1 when the answer can be n
 *        (insert at the end) → use half-open [0, n)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   4)  TEMPLATES  (below)                                                  ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 */


/*
┌── Template ───────────────────────────────────────────────────────────────┐
│  CLASSIC ->  exact match, closed interval
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {

    vector<int> a = {-1, 0, 3, 5, 9, 12};
    int t = 9, lo = 0, hi = a.size() - 1, ans = -1;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        if (a[mid] == t) { ans = mid; break; }
        if (a[mid] < t) lo = mid + 1; else hi = mid - 1;
    }
    cout << ans << endl;                    // 4

    return 0;
}


/*
┌── Template ───────────────────────────────────────────────────────────────┐
│  FIRST TRUE ->  half-open, hi = mid when true
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {

    vector<int> a = {1, 2, 2, 2, 5};
    int x = 2, lo = 0, hi = a.size();
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (a[mid] >= x) hi = mid; else lo = mid + 1;
    }
    cout << "first 2 at " << lo << endl;    // first 2 at 1

    return 0;
}


/*
┌── Template ───────────────────────────────────────────────────────────────┐
│  ANSWER SEARCH (min) ->  lo..hi over values, ok(mid) decides
│  ✔ Example: minimum days to make m products if machine i makes one
│    product every t[i] days
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {

    vector<int> t = {2, 3, 7};
    long long m = 10;
    auto ok = [&](long long days) {
        long long made = 0;
        for (int x : t) made += days / x;
        return made >= m;
    };
    long long lo = 1, hi = 1LL * t[0] * m;
    while (lo < hi) {
        long long mid = lo + (hi - lo) / 2;
        if (ok(mid)) hi = mid; else lo = mid + 1;
    }
    cout << lo << endl;                     // 12

    return 0;
}


/*
┌── Template ───────────────────────────────────────────────────────────────┐
│  ANSWER SEARCH (max) ->  round mid up, lo = mid when ok
│  ✔ Example: biggest equal piece length to cut k pieces from ropes
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {

    vector<int> ropes = {802, 743, 457, 539};
    int k = 11;
    auto ok = [&](int len) {
        long long pieces = 0;
        for (int r : ropes) pieces += r / len;
        return pieces >= k;
    };
    int lo = 1, hi = 802;
    while (lo < hi) {
        int mid = lo + (hi - lo + 1) / 2;
        if (ok(mid)) lo = mid; else hi = mid - 1;
    }
    cout << lo << endl;                     // 200

    return 0;
}
