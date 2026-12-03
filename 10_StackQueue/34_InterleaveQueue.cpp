/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║            34.  INTERLEAVE THE FIRST HALF WITH THE SECOND HALF            ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Queue rotation + stack  Source : GFG (classic)
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Queue of even length. Interleave the first half with the second
 *    half:  [1 2 3 4 | 5 6 7 8]  →  [1 5 2 6 3 7 4 8]
 *
 *  How to identify  (WHY QUEUE / STACK?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : rearrange a queue using only queue (+ stack) operations
 *  ✔ Easy way: move the first half into a HELPER QUEUE, then take one
 *    from the helper, one from the main queue, again and again.
 *  ✔ Stack-only way (classic interview trick): a stack reverses, so we
 *    reverse TWICE to get the first half back in the right order.
 *
 *  Helper queue way
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        step                       main queue        helper queue
 *        ─────────────────────────  ────────────────  ────────────
 *        start                      [1 2 3 4 5 6 7 8] []
 *        move first half            [5 6 7 8]         [1 2 3 4]
 *        take helper, take main ×4  [1 5 2 6 3 7 4 8] [] ✔
 *
 *  Stack-only way  (front on the left, stack top on the right)
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        step                                queue              stack
 *        ──────────────────────────────────  ─────────────────  ───────
 *        1. first half → stack               [5 6 7 8]          [1 2 3 4]
 *        2. stack → queue                    [5 6 7 8 4 3 2 1]  []
 *        3. rotate half (5..8 to the back)   [4 3 2 1 5 6 7 8]  []
 *        4. first half → stack               [5 6 7 8]          [4 3 2 1]
 *        5. pop stack, pop queue, push both  [1 5 2 6 3 7 4 8] ✔
 *             (stack top = 1 now, right order)
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME      SPACE
 *   ───────────────────────────────  ────────  ──────
 *   1. helper queue                  O(n)      O(n)
 *   2. one stack only                O(n)      O(n)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Helper queue ->  first half aside, then alternate
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <queue>
using namespace std;

void interleave(queue<int>& q) {
    int half = q.size() / 2;
    queue<int> first;
    for (int i = 0; i < half; i++) { first.push(q.front()); q.pop(); }
    while (!first.empty()) {
        q.push(first.front()); first.pop(); // one from the first half
        q.push(q.front()); q.pop();         // one from the second half
    }
}

int main() {

    queue<int> q;
    for (int x = 1; x <= 8; x++) q.push(x);
    interleave(q);
    while (!q.empty()) { cout << q.front() << " "; q.pop(); }
    cout << endl;                           // 1 5 2 6 3 7 4 8

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Stack only ->  reverse the first half twice, then alternate
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <queue>
#include <stack>
using namespace std;

void interleave(queue<int>& q) {
    int half = q.size() / 2;
    stack<int> st;
    for (int i = 0; i < half; i++) { st.push(q.front()); q.pop(); }   // 1
    while (!st.empty()) { q.push(st.top()); st.pop(); }               // 2
    for (int i = 0; i < half; i++) { q.push(q.front()); q.pop(); }    // 3
    for (int i = 0; i < half; i++) { st.push(q.front()); q.pop(); }   // 4
    while (!st.empty()) {                                             // 5
        q.push(st.top()); st.pop();
        q.push(q.front()); q.pop();
    }
}

int main() {

    queue<int> q;
    for (int x : {11, 12, 13, 14, 15, 16}) q.push(x);
    interleave(q);
    while (!q.empty()) { cout << q.front() << " "; q.pop(); }
    cout << endl;                           // 11 14 12 15 13 16

    return 0;
}
