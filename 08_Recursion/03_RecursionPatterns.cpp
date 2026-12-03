/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                            RECURSION PATTERNS                             ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  The 5 shapes of recursion
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *   PATTERN               CALLS PER STEP    PICTURE         EXAMPLE
 *   ────────────────────  ────────────────  ──────────────  ─────────────
 *   1. linear             1                 a chain         sum, fact,
 *                                                           reverse
 *   2. tree (multiple)    2 or more         a tree          fib, subsets
 *   3. divide & conquer   2 on HALVES       balanced tree   merge sort,
 *                                                           binary search
 *   4. parameterized      1+, answer        chain / tree    print paths,
 *      (carry state down) passed DOWN                       subsets
 *   5. functional         1+, answer        chain / tree    height, sum,
 *      (return up)        RETURNED up                       count
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  LINEAR  —  one call, a chain                                        ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        reverse "abc":  rev("abc") = rev("bc") + 'a'
 *                                   = (rev("c") + 'b') + 'a'
 *                                   = ("c" + 'b') + 'a' = "cba"
 *
 *        rev("abc") ─► rev("bc") ─► rev("c") ─► rev("") base
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  TREE RECURSION  —  2+ calls → the work EXPLODES                     ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        fib(n) = fib(n-1) + fib(n-2)
 *
 *                            fib(4)
 *                         /          \
 *                    fib(3)            fib(2)
 *                   /      \          /      \
 *               fib(2)    fib(1)   fib(1)   fib(0)
 *               /    \
 *           fib(1)  fib(0)
 *
 *        9 calls for n = 4, ~2^n calls in general
 *        fib(2) is computed TWICE → repeated work → DP fixes this
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  DIVIDE & CONQUER  —  split in halves, solve, combine                ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        merge sort [5, 2, 4, 1]
 *
 *                    [5 2 4 1]
 *                   /         \            DIVIDE  (down)
 *               [5 2]         [4 1]
 *               /   \         /   \
 *             [5]   [2]     [4]   [1]      base: size 1
 *               \   /         \   /
 *               [2 5]         [1 4]        COMBINE (up): merge
 *                   \         /
 *                    [1 2 4 5]
 *
 *        depth log n, each level does O(n) work → O(n log n)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   4)  PARAMETERIZED vs FUNCTIONAL  (two ways to get the answer out)       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   PARAMETERIZED (carry DOWN)            FUNCTIONAL (return UP)
 *   ────────────────────────────────────  ─────────────────────────────
 *   void sum(int i, int acc)              int sum(int i)
 *     if (i == 0) print(acc)                if (i == 0) return 0
 *     sum(i-1, acc + i)                     return i + sum(i-1)
 *
 *   answer is READY at the base case      answer is BUILT while
 *                                         returning
 *   good for: print all paths/subsets     good for: counts, max, height,
 *                                         anything you combine
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   5)  HEAD vs TAIL RECURSION                                              ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ TAIL: the recursive call is the LAST thing done (nothing waits)
 *        void count(int n) { if (n==0) return; print(n); count(n-1); }
 *  ✔ HEAD: the call comes first, work is done after it returns
 *  ✔ Tail recursion can be turned into a loop easily (compilers may do
 *    it automatically with -O2)
 */


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Linear ->  reverse a string recursively
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
using namespace std;

string rev(const string& s) {
    if (s.empty()) return "";
    return rev(s.substr(1)) + s[0];
}

int main() {

    cout << rev("abc") << endl;             // cba

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Tree recursion ->  count how many calls fib(n) makes
│  ✔ The count itself grows like fibonacci → exponential
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
using namespace std;

long long calls = 0;

int fib(int n) {
    calls++;
    if (n <= 1) return n;
    return fib(n - 1) + fib(n - 2);
}

int main() {

    for (int n : {4, 10, 20, 30}) {
        calls = 0;
        int f = fib(n);
        cout << "fib(" << n << ") = " << f << "  calls = " << calls << endl;
    }
    // fib(4) = 3  calls = 9
    // fib(10) = 55  calls = 177
    // fib(20) = 6765  calls = 21891
    // fib(30) = 832040  calls = 2692537

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Divide & conquer ->  max of an array by splitting in halves
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int maxDC(const vector<int>& a, int l, int r) {
    if (l == r) return a[l];                // base: one element
    int m = (l + r) / 2;
    return max(maxDC(a, l, m), maxDC(a, m + 1, r));     // combine
}

int main() {

    vector<int> a = {3, 9, 2, 7, 5};
    cout << maxDC(a, 0, a.size() - 1) << endl;      // 9

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Parameterized vs functional ->  same sum, two styles
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
using namespace std;

void sumParam(int i, int acc) {             // carry the answer DOWN
    if (i == 0) { cout << acc << endl; return; }
    sumParam(i - 1, acc + i);
}

int sumFunc(int i) {                        // build the answer UP
    if (i == 0) return 0;
    return i + sumFunc(i - 1);
}

int main() {

    sumParam(5, 0);                         // 15
    cout << sumFunc(5) << endl;             // 15

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Check palindrome with two indexes ->  linear recursion, l and r
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
using namespace std;

bool isPal(const string& s, int l, int r) {
    if (l >= r) return true;                // base: met in the middle
    if (s[l] != s[r]) return false;
    return isPal(s, l + 1, r - 1);
}

int main() {

    cout << boolalpha << isPal("racecar", 0, 6) << " "
         << isPal("hello", 0, 4) << endl;   // true false

    return 0;
}
