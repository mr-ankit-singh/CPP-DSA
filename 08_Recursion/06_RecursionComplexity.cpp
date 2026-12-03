/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                   TIME / SPACE COMPLEXITY OF RECURSION                    ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  The one rule
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ TIME  = (number of calls) × (work done inside ONE call)
 *  ✔ SPACE = (maximum DEPTH of the recursion) × (memory per frame)
 *            + any extra arrays
 *  ✔ Number of calls ≈ (branches per call) ^ (depth)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  THE RECURSION-TREE METHOD  (draw, count each level, add up)         ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   LINEAR: f(n) → f(n-1)               1 call per level, n levels
 *
 *        f(n) ─ f(n-1) ─ f(n-2) ─ ... ─ f(0)        TIME O(n)
 *                                                   SPACE O(n)
 *
 *   TWO BRANCHES, n levels: fib
 *
 *        level 0:  1 call                       ●
 *        level 1:  2 calls                   ●     ●
 *        level 2:  4 calls                 ●   ●  ●   ●
 *        ...
 *        level n:  2^n calls               total ≈ 2^n   TIME O(2^n)
 *                                          depth n       SPACE O(n)
 *
 *   DIVIDE IN HALF, 1 branch: binary search
 *
 *        n → n/2 → n/4 → ... → 1          log n levels   TIME O(log n)
 *
 *   DIVIDE IN HALF, 2 branches + O(n) merge: merge sort
 *
 *        level 0:  [        n        ]          work n
 *        level 1:  [  n/2  ] [  n/2  ]          work n
 *        level 2:  [n/4][n/4][n/4][n/4]         work n
 *        ...  log n levels × n work           = O(n log n)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  CHEAT SHEET                                                         ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   RECURRENCE                      EXAMPLE              TIME
 *   ──────────────────────────────  ───────────────────  ────────────
 *   T(n) = T(n-1) + O(1)            sum, factorial       O(n)
 *   T(n) = T(n-1) + O(n)            selection sort rec.  O(n²)
 *   T(n) = T(n/2) + O(1)            binary search, pow   O(log n)
 *   T(n) = 2T(n/2) + O(n)           merge sort           O(n log n)
 *   T(n) = 2T(n/2) + O(1)           tree traversal       O(n)
 *   T(n) = 2T(n-1) + O(1)           fib, Hanoi           O(2^n)
 *   subsets (2 choices × n)                              O(2^n × n)
 *   permutations                                         O(n! × n)
 *   N-Queens                                             O(n!)
 *
 *  ✔ The extra "× n" in subsets / permutations = copying each answer
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  SPACE = DEPTH, NOT CALLS                                            ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ fib(5) makes 15 calls, but at most 5 frames are on the stack at
 *    the same time (one root-to-leaf path) → SPACE O(n)
 *
 *        stack at the deepest moment:   fib(5) → fib(4) → fib(3) →
 *                                       fib(2) → fib(1)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   4)  HOW TO MAKE IT FASTER                                               ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   PROBLEM                                 FIX
 *   ──────────────────────────────────────  ───────────────────────────
 *   same subproblem computed again (fib)    MEMOIZE → DP folder
 *   exploring branches that can't work      PRUNE early (backtracking)
 *   n → n-1 when n → n/2 is possible        halve the problem (pow)
 *   copying big strings / vectors per call  pass by REFERENCE + undo
 */


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Count calls ->  linear vs two-branch vs halving
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
using namespace std;

long long c1 = 0, c2 = 0, c3 = 0;

void linear(int n) { c1++; if (n > 0) linear(n - 1); }
void twoWay(int n) { c2++; if (n > 0) { twoWay(n - 1); twoWay(n - 1); } }
void halve(int n)  { c3++; if (n > 1) halve(n / 2); }

int main() {

    int n = 20;
    linear(n); twoWay(n); halve(1 << n);
    cout << "linear calls : " << c1 << endl;    // linear calls : 21
    cout << "two-way calls: " << c2 << endl;    // two-way calls: 2097151
    cout << "halving calls: " << c3 << endl;    // halving calls: 21

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Max depth vs total calls ->  fib(5): 15 calls, depth 5
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <algorithm>
using namespace std;

int calls = 0, maxDepth = 0;

int fib(int n, int depth) {
    calls++;
    maxDepth = max(maxDepth, depth);
    if (n <= 1) return n;
    return fib(n - 1, depth + 1) + fib(n - 2, depth + 1);
}

int main() {

    fib(5, 1);
    cout << "calls = " << calls << ", max depth = " << maxDepth << endl;
    // calls = 15, max depth = 5

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Pass by reference ->  avoid copying the path in every call
│  ✔ Same subsets, but the by-value version copies a vector per call
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int byValueCount = 0, byRefCount = 0;

void byValue(vector<int> path, int i, int n) {      // copy each call
    if (i == n) { byValueCount++; return; }
    path.push_back(i);
    byValue(path, i + 1, n);
    path.pop_back();
    byValue(path, i + 1, n);
}

void byRef(vector<int>& path, int i, int n) {       // no copy
    if (i == n) { byRefCount++; return; }
    path.push_back(i);
    byRef(path, i + 1, n);
    path.pop_back();
    byRef(path, i + 1, n);
}

int main() {

    vector<int> p;
    byValue({}, 0, 10);
    byRef(p, 0, 10);
    cout << byValueCount << " " << byRefCount << endl;  // 1024 1024

    return 0;
}
