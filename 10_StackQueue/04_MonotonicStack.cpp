/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                 ★ MONOTONIC STACK  —  THE COMPLETE GUIDE                  ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  What is it?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ A normal stack with ONE rule: the values inside stay SORTED
 *    (always increasing, or always decreasing, from bottom to top).
 *  ✔ Before pushing x, POP every element that would break the order.
 *  ✔ The magic: when an element is POPPED, the element that popped it
 *    is its "next greater" (or "next smaller"). We find the answer for
 *    every element in ONE pass → O(n) instead of O(n²).
 *
 *  Real-life picture: people in a line looking right
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        heights:  5   3   1   4   6
 *                  │   │   │   │   │
 *                  each person asks: "who is the first TALLER person
 *                  to my right?"
 *
 *        1 sees 4 first   (4 > 1)
 *        3 sees 4 first   (4 > 3)
 *        4 sees 6
 *        5 sees 6
 *        6 sees nobody → -1
 *
 *        When 4 arrives, it "answers" everyone shorter waiting in
 *        front of it (1 and 3) — that is exactly the stack pop.
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  NEXT GREATER ELEMENT  —  full step-by-step trace                    ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        a     = [2, 1, 5, 3, 4]
 *        index =  0  1  2  3  4
 *
 *        stack holds INDEXES of elements still waiting for an answer.
 *        Values in the stack are DECREASING (bottom → top).
 *
 *   i  a[i]  while a[top] < a[i]: pop & answer     stack after   ans
 *   ─  ────  ──────────────────────────────────    ───────────   ─────────────
 *   0   2    (empty)                               [2]           . . . . .
 *   1   1    1 < 2 no pop                          [2, 1]        . . . . .
 *   2   5    pop 1 → ans[1]=5, pop 2 → ans[0]=5    [5]           5 5 . . .
 *   3   3    3 < 5 no pop                          [5, 3]        5 5 . . .
 *   4   4    pop 3 → ans[3]=4; 5 > 4 stop          [5, 4]        5 5 . 4 .
 *   end      still in stack → no greater → -1                    5 5 -1 4 -1
 *
 *        answer: [5, 5, -1, 4, -1]  ✔
 *
 *        stack picture at i = 4 (before popping):
 *
 *          │ 3 │ ◄ top  (3 < 4 → popped, its answer is 4)
 *          │ 5 │        (5 > 4 → stays)
 *          └───┘
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  WHY IS IT O(n)?                                                     ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ The inner while loop LOOKS like O(n) per element → O(n²)?
 *    No: every index is PUSHED exactly once and POPPED at most once.
 *    Total pushes + pops <= 2n → O(n) overall (amortized).
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  THE 4 VARIANTS  (one table to remember)                             ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   WANT                     LOOP DIRECTION   POP WHILE            STACK IS
 *   ───────────────────────  ───────────────  ───────────────────  ──────────
 *   NEXT greater (right)     left → right     a[top] <  a[i]       decreasing
 *   NEXT smaller (right)     left → right     a[top] >  a[i]       increasing
 *   PREVIOUS greater (left)  left → right     a[top] <= a[i]       decreasing
 *                            (answer = top after popping)
 *   PREVIOUS smaller (left)  left → right     a[top] >= a[i]       increasing
 *                            (answer = top after popping)
 *
 *  ✔ "NEXT"     → answer is given to the POPPED element (by a[i])
 *  ✔ "PREVIOUS" → answer for a[i] is whatever is on TOP after popping
 *  ✔ "greater"  → keep a DECREASING stack (small ones get popped)
 *  ✔ "smaller"  → keep an INCREASING stack (big ones get popped)
 *
 *        a = [2, 1, 5, 3, 4]
 *
 *        next greater     : [ 5,  5, -1,  4, -1]
 *        next smaller     : [ 1, -1,  3, -1, -1]
 *        previous greater : [-1,  2, -1,  5,  5]
 *        previous smaller : [-1, -1,  1,  1,  3]
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   4)  STORE INDEXES, NOT VALUES                                           ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ With indexes you can get BOTH the value (a[i]) and the DISTANCE
 *    (j - i) — needed for daily temperatures, spans, rectangle widths.
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   5)  WHERE IT IS USED  (the famous questions)                            ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   QUESTION                          WHAT IS NEEDED              FILE
 *   ────────────────────────────────  ──────────────────────────  ─────
 *   next greater element I / II       next greater                13,14
 *   daily temperatures                distance to next greater    15
 *   stock span                        previous greater            16
 *   largest rectangle in histogram    previous + next SMALLER     17
 *   maximal rectangle (matrix)        histogram per row           18
 *   sum of subarray minimums          prev + next smaller (count) 19
 *   remove k digits                   increasing stack, greedy    20
 *   car fleet                         stack of times              21
 *   remove duplicate letters          increasing stack, greedy    22
 *   132 pattern                       stack from the right        23
 *   trapping rain water               (02_TwoPointers/11, approach 4)
 */


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Brute force first ->  for each i, scan to the right (O(n²))
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {

    vector<int> a = {2, 1, 5, 3, 4};
    int n = a.size();
    for (int i = 0; i < n; i++) {
        int ans = -1;
        for (int j = i + 1; j < n; j++)
            if (a[j] > a[i]) { ans = a[j]; break; }
        cout << ans << " ";                 // 5 5 -1 4 -1
    }
    cout << endl;

    return 0;
}


/*
┌── Template ───────────────────────────────────────────────────────────────┐
│  NEXT GREATER (monotonic decreasing stack) ->  answer the popped ones
│  ✔ Prints the stack after every step, to see it working
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {

    vector<int> a = {2, 1, 5, 3, 4};
    int n = a.size();
    vector<int> ans(n, -1), st;             // st holds indexes
    for (int i = 0; i < n; i++) {
        while (!st.empty() && a[st.back()] < a[i]) {
            ans[st.back()] = a[i];          // a[i] answers the popped one
            st.pop_back();
        }
        st.push_back(i);
        cout << "i=" << i << " stack(values): ";
        for (int idx : st) cout << a[idx] << " ";
        cout << endl;
    }
    // i=0 stack(values): 2
    // i=1 stack(values): 2 1
    // i=2 stack(values): 5
    // i=3 stack(values): 5 3
    // i=4 stack(values): 5 4
    for (int x : ans) cout << x << " ";     // 5 5 -1 4 -1
    cout << endl;

    return 0;
}


/*
┌── Template ───────────────────────────────────────────────────────────────┐
│  All 4 variants ->  next greater / next smaller / prev greater / prev smaller
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

void show(const char* name, const vector<int>& v) {
    cout << name;
    for (int x : v) cout << x << " ";
    cout << endl;
}

int main() {

    vector<int> a = {2, 1, 5, 3, 4};
    int n = a.size();
    vector<int> ng(n, -1), ns(n, -1), pg(n, -1), ps(n, -1), st;

    for (int i = 0; i < n; i++) {           // next greater
        while (!st.empty() && a[st.back()] < a[i]) {
            ng[st.back()] = a[i];
            st.pop_back();
        }
        st.push_back(i);
    }
    st.clear();
    for (int i = 0; i < n; i++) {           // next smaller
        while (!st.empty() && a[st.back()] > a[i]) {
            ns[st.back()] = a[i];
            st.pop_back();
        }
        st.push_back(i);
    }
    st.clear();
    for (int i = 0; i < n; i++) {           // previous greater
        while (!st.empty() && a[st.back()] <= a[i]) st.pop_back();
        if (!st.empty()) pg[i] = a[st.back()];
        st.push_back(i);
    }
    st.clear();
    for (int i = 0; i < n; i++) {           // previous smaller
        while (!st.empty() && a[st.back()] >= a[i]) st.pop_back();
        if (!st.empty()) ps[i] = a[st.back()];
        st.push_back(i);
    }
    show("next greater    : ", ng);         // 5 5 -1 4 -1
    show("next smaller    : ", ns);         // 1 -1 3 -1 -1
    show("previous greater: ", pg);         // -1 2 -1 5 5
    show("previous smaller: ", ps);         // -1 -1 1 1 3

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Right-to-left style ->  next greater by scanning from the END
│  ✔ Stack keeps candidates to the right; pop the useless smaller ones,
│    then the top IS the answer for a[i]
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {

    vector<int> a = {2, 1, 5, 3, 4};
    int n = a.size();
    vector<int> ans(n), st;                 // st holds values
    for (int i = n - 1; i >= 0; i--) {
        while (!st.empty() && st.back() <= a[i]) st.pop_back();
        ans[i] = st.empty() ? -1 : st.back();
        st.push_back(a[i]);
    }
    for (int x : ans) cout << x << " ";     // 5 5 -1 4 -1
    cout << endl;

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Count the work ->  pushes + pops never exceed 2n
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {

    vector<int> a = {9, 8, 7, 6, 5, 4, 3, 2, 1, 10};   // worst-looking case
    int pushes = 0, pops = 0;
    vector<int> st;
    for (int i = 0; i < (int)a.size(); i++) {
        while (!st.empty() && a[st.back()] < a[i]) { st.pop_back(); pops++; }
        st.push_back(i); pushes++;
    }
    cout << "n = " << a.size() << ", pushes = " << pushes
         << ", pops = " << pops << endl;    // n = 10, pushes = 10, pops = 9

    return 0;
}
