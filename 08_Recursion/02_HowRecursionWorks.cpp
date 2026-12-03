/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                  HOW RECURSION WORKS  —  THE CALL STACK                   ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  What is the call stack?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Every time a function is called, the computer creates a FRAME
 *    (a box) holding that call's parameters, local variables and
 *    "where to continue" when it returns. Frames are stacked like
 *    plates: last called = first to finish (LIFO).
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  fact(3) FRAME BY FRAME                                              ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        int fact(int n) {
 *            if (n <= 1) return 1;
 *            return n * fact(n - 1);     ◄ waits here for the answer
 *        }
 *
 *   STEP 1         STEP 2          STEP 3          STEP 4 (base)
 *
 *                                                  ┌──────────────┐
 *                                  ┌────────────┐  │ fact(1)      │
 *                  ┌────────────┐  │ fact(2)    │  │ returns 1    │
 *   ┌────────────┐ │ fact(2)    │  │ waits for  │  ├──────────────┤
 *   │ fact(3)    │ │ waits ...  │  │ fact(1)    │  │ fact(2) waits│
 *   │ waits for  │ ├────────────┤  ├────────────┤  ├──────────────┤
 *   │ fact(2)    │ │ fact(3)    │  │ fact(3)    │  │ fact(3) waits│
 *   └────────────┘ └────────────┘  └────────────┘  └──────────────┘
 *     main           main            main            main
 *
 *   STEP 5                 STEP 6                  STEP 7
 *
 *   ┌───────────────────┐
 *   │ fact(2) = 2×1 = 2 │  ┌───────────────────┐
 *   ├───────────────────┤  │ fact(3) = 3×2 = 6 │   main gets 6 ✔
 *   │ fact(3) waits     │  └───────────────────┘
 *   └───────────────────┘
 *
 *  ✔ GOING DOWN : frames are PUSHED (problem gets smaller)
 *  ✔ COMING UP  : frames are POPPED, each one finishes its "waiting"
 *    line using the answer from the frame above it
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  CODE BEFORE vs AFTER THE CALL                                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Code BEFORE the recursive call runs on the way DOWN
 *  ✔ Code AFTER the recursive call runs on the way UP (in reverse!)
 *
 *        void f(int n) {
 *            if (n == 0) return;
 *            cout << n;        ◄ down:  3 2 1
 *            f(n - 1);
 *            cout << n;        ◄ up  :  1 2 3
 *        }
 *        f(3) prints:  3 2 1 1 2 3
 *
 *        f(3) ─ print 3 ─► f(2) ─ print 2 ─► f(1) ─ print 1 ─► f(0) stop
 *        f(3) ◄ print 3 ── f(2) ◄ print 2 ── f(1) ◄ print 1 ──┘
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  EACH FRAME HAS ITS OWN VARIABLES                                    ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ The `n` in fact(3) and the `n` in fact(2) are DIFFERENT variables
 *    (different frames). Changing one does not change the other.
 *  ✔ A variable passed by REFERENCE (or a global) is SHARED by all
 *    frames → this is what backtracking must "undo"
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   4)  STACK OVERFLOW                                                      ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Each frame costs memory (often 50-200 bytes). The stack is small
 *    (1 - 8 MB). Depth ~ 10^5 is usually OK, 10^6+ may crash.
 *  ✔ Missing / wrong base case → infinite depth → crash every time
 *
 *        depth 10        → fine
 *        depth 100,000   → usually fine
 *        depth 10,000,000 → stack overflow → use a loop
 */


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Code before vs after the call ->  down order vs up order
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
using namespace std;

void f(int n) {
    if (n == 0) return;
    cout << n << " ";                       // on the way down
    f(n - 1);
    cout << n << " ";                       // on the way up
}

int main() {

    f(3);                                   // 3 2 1 1 2 3
    cout << endl;

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Print 1..N and N..1 ->  same function, print before or after
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
using namespace std;

void upTo(int n) {                          // 1 2 ... n
    if (n == 0) return;
    upTo(n - 1);
    cout << n << " ";                       // AFTER → increasing
}

void downFrom(int n) {                      // n ... 2 1
    if (n == 0) return;
    cout << n << " ";                       // BEFORE → decreasing
    downFrom(n - 1);
}

int main() {

    upTo(5);   cout << endl;                // 1 2 3 4 5
    downFrom(5); cout << endl;              // 5 4 3 2 1

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Watch the frames ->  print the stack depth on enter and exit
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
using namespace std;

long long fact(int n, int depth) {
    cout << string(depth * 4, ' ') << "push fact(" << n << ")" << endl;
    long long r = (n <= 1) ? 1 : n * fact(n - 1, depth + 1);
    cout << string(depth * 4, ' ') << "pop  fact(" << n << ") = " << r
         << endl;
    return r;
}

int main() {

    fact(3, 0);
    // push fact(3)
    //     push fact(2)
    //         push fact(1)
    //         pop  fact(1) = 1
    //     pop  fact(2) = 2
    // pop  fact(3) = 6

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Own variables vs shared variable ->  value param vs reference param
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
using namespace std;

void byValue(int x, int depth) {
    if (depth == 3) return;
    x++;                                    // only this frame's x
    byValue(x, depth + 1);
    cout << x << " ";
}

void byRef(int& x, int depth) {
    if (depth == 3) return;
    x++;                                    // the SAME x for all
    byRef(x, depth + 1);
    cout << x << " ";
}

int main() {

    byValue(0, 0); cout << endl;            // 3 2 1
    int s = 0;
    byRef(s, 0);   cout << endl;            // 3 3 3

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Recursion with your own stack ->  factorial without recursion
│  ✔ Shows what the computer does: push going down, pop coming up
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <stack>
using namespace std;

int main() {

    int n = 5;
    stack<int> st;
    for (int i = n; i >= 1; i--) st.push(i);    // going down
    long long result = 1;
    while (!st.empty()) {                       // coming up
        result *= st.top();
        st.pop();
    }
    cout << result << endl;                     // 120

    return 0;
}
