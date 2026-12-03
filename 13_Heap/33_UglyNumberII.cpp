/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                            33.  UGLY NUMBER II                            ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Min-heap generator          Source : LeetCode 264
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ An ugly number has only 2, 3, 5 as prime factors (1 counts too).
 *    Return the nth ugly number.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        ugly numbers : 1 2 3 4 5 6 8 9 10 12 15 16 ...
 *        Input  : n = 10        Output : 12
 *
 *  How to identify  (WHY HEAP?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal : "nth smallest" of numbers we GENERATE ourselves
 *  ✔ Reason : every ugly number x creates 3 new ones: 2x, 3x, 5x.
 *    The next ugly number is always the SMALLEST one we have created
 *    but not used yet. "Smallest again and again while new numbers
 *    keep coming in" → MIN-heap. A set stops duplicates (6 = 2*3 = 3*2).
 *  ✔ Which heap? smallest next → MIN-heap (+ set for duplicates)
 *  ⚠ The DP with 3 pointers is faster (O(N)) → heap is the "easy to
 *    think" answer, DP is the best answer
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME              SPACE
 *   ───────────────────────────────  ────────────────  ──────
 *   1. test every number             very slow         O(1)
 *   2. min-heap + set                O(N log N)        O(N)
 *   3. DP with 3 pointers  (best)    O(N)              O(N)
 *
 *  Dry run of approach 2
 *  ────────────────────────────────────────────────────────────────────────────
 *   pop   push 2x, 3x, 5x      heap after (min first)
 *   ───   ─────────────────    ─────────────────────────
 *    1    2, 3, 5              [2, 3, 5]
 *    2    4, 6, 10             [3, 4, 5, 6, 10]
 *    3    6(dup), 9, 15        [4, 5, 6, 9, 10, 15]
 *    4    8, 12, 20            [5, 6, 8, 9, 10, 12, 15, 20]
 *   ... the 10th pop is 12  ✔
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Brute force ->  check 1, 2, 3, ... by dividing out 2, 3, 5
│  ✔ Very slow for big n (ugly numbers get rare)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
using namespace std;

bool isUgly(long long x) {
    for (int p : {2, 3, 5})
        while (x % p == 0) x /= p;
    return x == 1;
}

int nthUgly(int n) {
    long long x = 0;
    while (n > 0) {
        x++;
        if (isUgly(x)) n--;
    }
    return x;
}

int main() {

    cout << nthUgly(10) << endl;            // 12
    cout << nthUgly(1) << endl;             // 1

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Min-heap + set (heap answer) ->  pop smallest, push 2x, 3x, 5x
│  ✔ long long: the numbers grow fast
│  ✔ Time O(N log N)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <queue>
#include <vector>
#include <set>
#include <functional>
using namespace std;

int nthUgly(int n) {
    priority_queue<long long, vector<long long>, greater<long long>> pq;
    set<long long> seen;
    pq.push(1);
    seen.insert(1);
    long long x = 1;
    for (int i = 0; i < n; i++) {
        x = pq.top();
        pq.pop();
        for (int f : {2, 3, 5}) {
            if (!seen.count(x * f)) {
                seen.insert(x * f);
                pq.push(x * f);
            }
        }
    }
    return x;
}

int main() {

    cout << nthUgly(10) << endl;            // 12
    cout << nthUgly(1) << endl;             // 1
    cout << nthUgly(1690) << endl;          // 2123366400

    return 0;
}


/*
┌── Approach 3 ─────────────────────────────────────────────────────────────┐
│  DP with 3 pointers (when NOT heap) ->  ugly[i] = min(2*a, 3*b, 5*c)
│  ✔ Each pointer walks forward once → O(N)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int nthUgly(int n) {
    vector<long long> u(n);
    u[0] = 1;
    int i2 = 0, i3 = 0, i5 = 0;
    for (int i = 1; i < n; i++) {
        u[i] = min({u[i2] * 2, u[i3] * 3, u[i5] * 5});
        if (u[i] == u[i2] * 2) i2++;        // all matches move (no dup)
        if (u[i] == u[i3] * 3) i3++;
        if (u[i] == u[i5] * 5) i5++;
    }
    return u[n - 1];
}

int main() {

    cout << nthUgly(10) << endl;            // 12
    cout << nthUgly(1690) << endl;          // 2123366400

    return 0;
}
