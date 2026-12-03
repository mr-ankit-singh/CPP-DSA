/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                           16.  MAJORITY ELEMENT                           ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Boyer-Moore voting          Source : LeetCode 169
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Return the element that appears MORE than n/2 times (it always
 *    exists). Try O(n) time and O(1) space.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        [2, 2, 1, 1, 1, 2, 2]     → 2   (4 times out of 7)
 *
 *  How to identify  (WHICH ARRAY TECHNIQUE?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal    : "more than n/2 times", "O(1) space"
 *  ✔ Hash map counts work (O(n) space). For O(1) space use
 *    BOYER-MOORE VOTING: pair up each majority vote with a different
 *    vote and cancel both. The majority has more than half the votes,
 *    so it is the one LEFT at the end.
 *
 *        a         :  2   2   1   1   1   2   2
 *        candidate :  2   2   2   2   1   1   2
 *        count     :  1   2   1   0   1   0   1
 *                                 ▲       ▲ count 0 → next is new cand
 *        answer = 2 ✔
 *
 *  ✔ Follow-up "more than n/3": at most 2 such elements → keep 2
 *    candidates (block 4)
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME          SPACE
 *   ───────────────────────────────  ────────────  ──────
 *   1. hash map counts               O(n)          O(n)
 *   2. sort, take middle             O(n log n)    O(1)
 *   3. Boyer-Moore  (best)           O(n)          O(1)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Hash map ->  first count that goes above n/2
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <unordered_map>
using namespace std;

int main() {

    vector<int> a = {2, 2, 1, 1, 1, 2, 2};
    unordered_map<int, int> cnt;
    for (int x : a)
        if (++cnt[x] > (int)a.size() / 2) { cout << x << endl; break; }
    // 2

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Sort ->  the majority always covers the middle index
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {

    vector<int> a = {2, 2, 1, 1, 1, 2, 2};
    sort(a.begin(), a.end());               // 1 1 1 2 2 2 2
    cout << a[a.size() / 2] << endl;        // 2

    return 0;
}


/*
┌── Approach 3 ─────────────────────────────────────────────────────────────┐
│  Boyer-Moore voting (BEST) ->  candidate + count
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int majority(const vector<int>& a) {
    int cand = 0, cnt = 0;
    for (int x : a) {
        if (cnt == 0) cand = x;
        cnt += (x == cand) ? 1 : -1;
    }
    return cand;
}

int main() {

    cout << majority({2, 2, 1, 1, 1, 2, 2}) << endl;    // 2
    cout << majority({3, 2, 3}) << endl;                // 3

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Follow-up: elements more than n/3 times ->  2 candidates, then verify
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {

    vector<int> a = {1, 1, 1, 3, 3, 2, 2, 2};
    int c1 = 0, c2 = 1, n1 = 0, n2 = 0;     // different start values
    for (int x : a) {
        if (x == c1) n1++;
        else if (x == c2) n2++;
        else if (n1 == 0) { c1 = x; n1 = 1; }
        else if (n2 == 0) { c2 = x; n2 = 1; }
        else { n1--; n2--; }
    }
    int f1 = 0, f2 = 0;                     // verify the candidates
    for (int x : a) { f1 += x == c1; f2 += x == c2; }
    if (f1 > (int)a.size() / 3) cout << c1 << " ";
    if (f2 > (int)a.size() / 3) cout << c2 << " ";
    cout << endl;                           // 2 1

    return 0;
}
