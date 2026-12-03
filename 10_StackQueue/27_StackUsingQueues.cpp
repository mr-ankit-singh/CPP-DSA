/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                     27.  IMPLEMENT STACK USING QUEUES                     ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Queue rotation  Source : LeetCode 225
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Build a stack (push, pop, top, empty) using ONLY queue operations
 *    (push to back, pop from front, front, size, empty)
 *
 *  How to identify  (WHY QUEUE ROTATION?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "implement X using only Y" → design / interview warm-up
 *  ✔ Problem : queue gives the OLDEST element, stack needs the NEWEST
 *  ✔ Fix     : keep the newest element at the FRONT of the queue.
 *    Either do the work in push (rotate) or in pop (move n-1 out).
 *
 *        stack we want:          queue we keep (front on the left):
 *
 *          │ 3 │  ← top            front → [ 3 | 2 | 1 ] ← back
 *          │ 2 │
 *          │ 1 │                   front = newest = stack top ✔
 *          └───┘
 *
 *  One queue, push 3 into [2, 1]  (rotate size-1 = 2 times)
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        step                     queue (front → back)
 *        ───────────────────────  ────────────────────
 *        start                    [2, 1]
 *        push 3 to the back       [2, 1, 3]
 *        rotate: pop 2, push 2    [1, 3, 2]
 *        rotate: pop 1, push 1    [3, 2, 1]   ← 3 at the front ✔
 *
 *  Two queues, pop costly  (q1 holds data, q2 is a helper)
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        q1 = [1, 2, 3]   pop():
 *          move 1, 2 to q2 → q1 = [3], q2 = [1, 2]
 *          remove 3 (the last one = top) → swap q1, q2 → q1 = [1, 2]
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         PUSH    POP     SPACE
 *   ───────────────────────────────  ──────  ──────  ──────
 *   1. two queues, pop costly        O(1)    O(n)    O(n)
 *   2. two queues, push costly       O(n)    O(1)    O(n)
 *   3. ONE queue, rotate on push     O(n)    O(1)    O(n)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Two queues, pop costly ->  move n-1 elements out, the last is the top
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <queue>
using namespace std;

class MyStack {
    queue<int> q1, q2;
public:
    void push(int x) { q1.push(x); }
    int pop() {
        while (q1.size() > 1) { q2.push(q1.front()); q1.pop(); }
        int top = q1.front();
        q1.pop();
        swap(q1, q2);
        return top;
    }
    int top() {
        int t = pop();
        push(t);                            // put it back
        return t;
    }
    bool isEmpty() { return q1.empty(); }
};

int main() {

    MyStack s;
    s.push(1); s.push(2); s.push(3);
    cout << s.top() << " ";                 // 3
    cout << s.pop() << " ";                 // 3
    cout << s.pop() << " ";                 // 2
    cout << s.isEmpty() << endl;            // 0

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Two queues, push costly ->  new element goes into the EMPTY q2,
│                              then pour q1 behind it, swap
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <queue>
using namespace std;

class MyStack {
    queue<int> q1, q2;                      // q1 front = top
public:
    void push(int x) {
        q2.push(x);
        while (!q1.empty()) { q2.push(q1.front()); q1.pop(); }
        swap(q1, q2);
    }
    int pop() { int t = q1.front(); q1.pop(); return t; }
    int top() { return q1.front(); }
    bool isEmpty() { return q1.empty(); }
};

int main() {

    MyStack s;
    s.push(1); s.push(2); s.push(3);
    cout << s.pop() << " " << s.pop() << " " << s.top() << endl;  // 3 2 1

    return 0;
}


/*
┌── Approach 3 ─────────────────────────────────────────────────────────────┐
│  ONE queue (BEST, interview favourite) ->  push, then rotate size-1
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <queue>
using namespace std;

class MyStack {
    queue<int> q;
public:
    void push(int x) {
        q.push(x);
        for (int i = 0; i + 1 < (int)q.size(); i++) {
            q.push(q.front());              // move older ones behind x
            q.pop();
        }
    }
    int pop() { int t = q.front(); q.pop(); return t; }
    int top() { return q.front(); }
    bool isEmpty() { return q.empty(); }
};

int main() {

    MyStack s;
    s.push(1); s.push(2); s.push(3);
    cout << s.pop() << " ";                 // 3
    s.push(4);
    cout << s.pop() << " " << s.pop() << " " << s.pop() << " ";  // 4 2 1
    cout << s.isEmpty() << endl;            // 1

    return 0;
}
