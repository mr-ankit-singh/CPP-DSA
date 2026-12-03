/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║              10.  QUEUE USING STACKS  (+ stack using queues)              ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Two stacks (in / out)       Source : LeetCode 232, 225
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ LC 232: build a FIFO queue using only stacks (push, pop, peek,
 *    empty). Amortized O(1).
 *  ✔ LC 225: build a LIFO stack using only queues
 *
 *  How to identify  (WHY TWO STACKS?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "implement X using Y"
 *  ✔ Reason  : pouring one stack into another REVERSES the order. LIFO
 *    reversed = FIFO.
 *        IN  stack : receives every push
 *        OUT stack : serves pop / peek. Only when OUT is EMPTY, pour
 *                    everything from IN into OUT.
 *
 *  Picture
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        push 1, 2, 3:      IN: [1 2 3]       OUT: []
 *
 *        pop → OUT empty → pour IN into OUT (order flips):
 *                           IN: []            OUT: [3 2 1]   top = 1
 *        pop returns 1 ✔ (the oldest)
 *
 *        push 4:            IN: [4]           OUT: [3 2]
 *        pop → OUT not empty → returns 2 ✔ (no pouring needed)
 *
 *  ✔ Amortized O(1): each element is moved from IN to OUT at most ONCE
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         push      pop / peek
 *   ───────────────────────────────  ────────  ───────────────
 *   1. queue via 2 stacks (lazy)     O(1)      O(1) amortized
 *   2. stack via 1 queue (rotate)    O(n)      O(1)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Queue with two stacks ->  pour IN → OUT only when OUT is empty
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <stack>
using namespace std;

class MyQueue {
    stack<int> in, out;
    void pour() {
        if (out.empty())
            while (!in.empty()) { out.push(in.top()); in.pop(); }
    }
public:
    void push(int x) { in.push(x); }
    int pop() { pour(); int x = out.top(); out.pop(); return x; }
    int peek() { pour(); return out.top(); }
    bool empty() const { return in.empty() && out.empty(); }
};

int main() {

    MyQueue q;
    q.push(1); q.push(2); q.push(3);
    cout << q.pop() << " ";                 // 1
    q.push(4);
    cout << q.pop() << " " << q.peek() << endl;     // 2 3

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Stack with one queue ->  after push, rotate the older elements
│                           behind the new one
│
│        push 3 into [1 2]:  [1 2 3] → rotate 2 times → [3 1 2]
│        front = 3 = the newest = stack top ✔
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
            q.push(q.front());
            q.pop();
        }
    }
    int pop() { int x = q.front(); q.pop(); return x; }
    int top() { return q.front(); }
    bool empty() const { return q.empty(); }
};

int main() {

    MyStack s;
    s.push(1); s.push(2); s.push(3);
    cout << s.pop() << " " << s.top() << endl;  // 3 2

    return 0;
}
