/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║               33.  REVERSE THE FIRST K ELEMENTS OF A QUEUE                ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Stack reverses, queue rotates  Source : GFG (classic)
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Reverse the first k elements of a queue, keep the rest in the
 *    same order. Use only queue (and stack) operations.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        q = [1, 2, 3, 4, 5],  k = 3     → [3, 2, 1, 4, 5]
 *
 *  How to identify  (WHY STACK + QUEUE?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "reverse part of a queue / stack"
 *  ✔ Reason  : a STACK reverses order (LIFO). A QUEUE can rotate:
 *    pop from the front and push at the back brings the front
 *    elements to the end without changing their order.
 *
 *  Three steps  (front on the left)
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        step                           queue            stack
 *        ─────────────────────────────  ───────────────  ─────────
 *        start                          [1 2 3 4 5]      []
 *        1. pop k=3 into the stack      [4 5]            [1 2 3] ← top
 *        2. pop stack, push to queue    [4 5 3 2 1]      []
 *        3. rotate n-k = 2 times        [3 2 1 4 5] ✔
 *             (move 4, 5 to the back)
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME      SPACE
 *   ───────────────────────────────  ────────  ──────
 *   1. copy to a vector, reverse     O(n)      O(n)
 *      the first k, copy back
 *   2. stack + rotate (expected)     O(n)      O(k)
 *   3. recursion as the stack        O(n)      O(k) call stack
 */


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Stack + rotate (EXPECTED in interviews)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <queue>
#include <stack>
using namespace std;

void reverseFirstK(queue<int>& q, int k) {
    stack<int> st;
    for (int i = 0; i < k; i++) { st.push(q.front()); q.pop(); }
    while (!st.empty()) { q.push(st.top()); st.pop(); }
    int rest = q.size() - k;
    for (int i = 0; i < rest; i++) { q.push(q.front()); q.pop(); }
}

int main() {

    queue<int> q;
    for (int x : {1, 2, 3, 4, 5}) q.push(x);
    reverseFirstK(q, 3);
    while (!q.empty()) { cout << q.front() << " "; q.pop(); }
    cout << endl;                           // 3 2 1 4 5

    return 0;
}


/*
┌── Approach 3 ─────────────────────────────────────────────────────────────┐
│  Recursion ->  the call stack holds the first k elements
│  ✔ pop one, recurse for k-1, push it back on the way out
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <queue>
using namespace std;

void pushReversed(queue<int>& q, int k) {
    if (k == 0) return;
    int x = q.front();
    q.pop();
    pushReversed(q, k - 1);
    q.push(x);                              // pushed in reverse order
}

void reverseFirstK(queue<int>& q, int k) {
    pushReversed(q, k);
    int rest = q.size() - k;
    for (int i = 0; i < rest; i++) { q.push(q.front()); q.pop(); }
}

int main() {

    queue<int> q;
    for (int x : {10, 20, 30, 40, 50, 60}) q.push(x);
    reverseFirstK(q, 4);
    while (!q.empty()) { cout << q.front() << " "; q.pop(); }
    cout << endl;                           // 40 30 20 10 50 60

    return 0;
}
