/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                  17.  ★ LONGEST WELL-PERFORMING INTERVAL                  ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : +1 / -1 prefix, first index of (P - 1)  Source : LC 1124
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ A day is "tiring" if hours > 8. An interval is well-performing if
 *    tiring days are STRICTLY MORE than non-tiring days. Longest one?
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        hours = [9, 9, 6, 0, 6, 6, 9]   → 3     ([9, 9, 6])
 *        hours = [6, 6, 6]               → 0
 *
 *  How to identify  (WHY P - 1?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "more X than Y", longest
 *  ✔ Reason  : score +1 for a tiring day, -1 otherwise. Need a
 *    subarray with sum > 0.
 *        if P (sum of 0..j) > 0 → the whole prefix works: length j + 1
 *        else we need an earlier prefix P[i] < P. Because P changes
 *        by ±1 each step, the EARLIEST index with a smaller value is
 *        the first index of P - 1 (smaller values appear after P - 1
 *        first appears) → length j - first[P - 1]
 *
 *        hours :   9   9   6   0   6   6   9
 *        score :  +1  +1  -1  -1  -1  -1  +1
 *        P     :   1   2   1   0  -1  -2  -1
 *        j     :   0   1   2   3   4   5   6
 *
 *        j  P    P > 0?   else first[P-1]       length   best
 *        ─  ──   ──────   ───────────────────   ──────   ────
 *        0   1    yes                             1        1
 *        1   2    yes                             2        2
 *        2   1    yes                             3        3
 *        3   0    no      first[-1]: none         -        3
 *        4  -1    no      first[-2]: none         -        3
 *        5  -2    no      first[-3]: none         -        3
 *        6  -1    no      first[-2] = 5           1        3   → 3 ✔
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME      SPACE
 *   ───────────────────────────────  ────────  ──────
 *   1. every interval, running sum   O(n²)     O(1)
 *   2. prefix + first index of P-1   O(n)      O(n)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Brute force ->  every start, extend, keep score
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int longestWPI(const vector<int>& h) {
    int best = 0;
    for (int i = 0; i < (int)h.size(); i++) {
        int s = 0;
        for (int j = i; j < (int)h.size(); j++) {
            s += h[j] > 8 ? 1 : -1;
            if (s > 0) best = max(best, j - i + 1);
        }
    }
    return best;
}

int main() {

    cout << longestWPI({9, 9, 6, 0, 6, 6, 9}) << " " << longestWPI({6, 6, 6})
         << endl;                           // 3 0

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Prefix + first index of P - 1 (BEST)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <unordered_map>
#include <algorithm>
using namespace std;

int longestWPI(const vector<int>& h) {
    unordered_map<int, int> first;
    int P = 0, best = 0;
    for (int j = 0; j < (int)h.size(); j++) {
        P += h[j] > 8 ? 1 : -1;
        if (P > 0) best = j + 1;
        else if (first.count(P - 1)) best = max(best, j - first[P - 1]);
        if (!first.count(P)) first[P] = j;
    }
    return best;
}

int main() {

    cout << longestWPI({9, 9, 6, 0, 6, 6, 9}) << " " << longestWPI({6, 6, 6})
         << " " << longestWPI({6, 9, 9}) << endl;      // 3 0 3

    return 0;
}
