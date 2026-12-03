/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                              08.  MIN STACK                               ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Stack that remembers the min  Source : LeetCode 155
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Design a stack with push, pop, top and getMin — ALL in O(1)
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        push(-2), push(0), push(-3)
 *        getMin() → -3
 *        pop()
 *        top()    → 0
 *        getMin() → -2
 *
 *  How to identify  (WHY STACK?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "stack" + "minimum in O(1)"
 *  ✔ Problem : after popping the min, how do we know the NEW min
 *    without scanning?
 *  ✔ Trick   : store, with every element, the MIN of the stack at the
 *    moment it was pushed. The min never changes until that element
 *    is popped, so the top pair always knows the current min.
 *
 *  Stack of (value, min so far)
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        operation    stack (bottom → top)               getMin
 *        ──────────   ─────────────────────────────────  ──────
 *        push(-2)     (-2,-2)                            -2
 *        push(0)      (-2,-2) (0,-2)                     -2
 *        push(-3)     (-2,-2) (0,-2) (-3,-3)             -3
 *        pop()        (-2,-2) (0,-2)                     -2  ✔ restored
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         getMin   SPACE
 *   ───────────────────────────────  ───────  ──────────
 *   1. scan the stack for min        O(n)     O(n)
 *   2. stack of (value, min)         O(1)     O(2n)
 *   3. second "min stack" (push only O(1)     O(n) worst,
 *      when value <= current min)             less usually
 */


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Stack of pairs (BEST, simplest) ->  each entry stores the min so far
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <stack>
#include <algorithm>
using namespace std;

class MinStack {
    stack<pair<int, int>> st;               // {value, min so far}
public:
    void push(int x) {
        int m = st.empty() ? x : min(x, st.top().second);
        st.push({x, m});
    }
    void pop() { st.pop(); }
    int top() { return st.top().first; }
    int getMin() { return st.top().second; }
};

int main() {

    MinStack s;
    s.push(-2); s.push(0); s.push(-3);
    cout << s.getMin() << " ";
    s.pop();
    cout << s.top() << " " << s.getMin() << endl;   // -3 0 -2

    return 0;
}


/*
┌── Approach 3 ─────────────────────────────────────────────────────────────┐
│  Two stacks ->  minSt gets a value only if it is <= the current min
│
│        push 5:  st [5]        minSt [5]
│        push 3:  st [5 3]      minSt [5 3]
│        push 7:  st [5 3 7]    minSt [5 3]      (7 > 3, not pushed)
│        pop 7 :  st [5 3]      minSt [5 3]
│        pop 3 :  st [5]        minSt [5]        (3 == min → pop too)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <stack>
using namespace std;

class MinStack {
    stack<int> st, minSt;
public:
    void push(int x) {
        st.push(x);
        if (minSt.empty() || x <= minSt.top()) minSt.push(x);   // <= dups
    }
    void pop() {
        if (st.top() == minSt.top()) minSt.pop();
        st.pop();
    }
    int top() { return st.top(); }
    int getMin() { return minSt.top(); }
};

int main() {

    MinStack s;
    s.push(5); s.push(3); s.push(7); s.push(3);
    cout << s.getMin() << " ";              // 3
    s.pop();
    cout << s.getMin() << " ";              // 3 (the other 3)
    s.pop(); s.pop();
    cout << s.getMin() << endl;             // 5

    return 0;
}
