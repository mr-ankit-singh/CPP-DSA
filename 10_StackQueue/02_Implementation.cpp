/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                     STACK + QUEUE  —  IMPLEMENTATION                      ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  4 ways to build them
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *   STRUCTURE   WITH AN ARRAY                  WITH A LINKED LIST
 *   ──────────  ─────────────────────────────  ─────────────────────────
 *   stack       top index, push = a[++top]     push / pop at the HEAD
 *   queue       CIRCULAR array: front, rear    push at TAIL, pop at HEAD
 *               wrap with % capacity
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  STACK WITH AN ARRAY                                                 ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        capacity 5, top = -1 (empty)
 *
 *        push 10: top=0   [10][  ][  ][  ][  ]
 *        push 20: top=1   [10][20][  ][  ][  ]
 *        pop    : top=0   [10][20][  ][  ][  ]   (20 is just ignored)
 *                          ▲ top
 *
 *  ✔ Overflow: push when top == capacity - 1
 *  ✔ Underflow: pop when top == -1
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  QUEUE WITH A CIRCULAR ARRAY                                         ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ A plain array queue wastes the front after pops. A CIRCULAR queue
 *    wraps around: next index = (i + 1) % capacity
 *
 *        capacity 4
 *        push 1,2,3   front=0 rear=2   [1][2][3][ ]
 *        pop, pop     front=2 rear=2   [ ][ ][3][ ]
 *        push 4, 5    rear wraps:      [5][ ][3][4]
 *                                        ▲     ▲
 *                                       rear  front
 *
 *        keep a `count` to tell FULL from EMPTY (front == rear+1 in
 *        both cases otherwise)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  WITH A LINKED LIST                                                  ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        stack : push / pop at the head          head → [3] → [2] → [1]
 *        queue : push at tail, pop at head       head → [1] → [2] → [3] ← tail
 *
 *  ✔ No capacity limit, every operation O(1)
 */


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Stack with an array ->  push, pop, top, overflow / underflow checks
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
using namespace std;

class ArrayStack {
    int a[100];
    int topIdx = -1, cap;
public:
    ArrayStack(int c) : cap(c) {}
    bool push(int x) {
        if (topIdx == cap - 1) { cout << "overflow\n"; return false; }
        a[++topIdx] = x;
        return true;
    }
    bool pop() {
        if (topIdx == -1) { cout << "underflow\n"; return false; }
        topIdx--;
        return true;
    }
    int top() const { return a[topIdx]; }
    bool empty() const { return topIdx == -1; }
};

int main() {

    ArrayStack s(2);
    s.push(10); s.push(20);
    s.push(30);                             // overflow
    cout << s.top() << endl;                // 20
    s.pop(); s.pop();
    s.pop();                                // underflow
    cout << boolalpha << s.empty() << endl; // true

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Circular queue with an array ->  front, rear, count, % capacity
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

class CircularQueue {
    vector<int> a;
    int front = 0, rear = -1, count = 0;
public:
    CircularQueue(int cap) : a(cap) {}
    bool push(int x) {
        if (count == (int)a.size()) return false;   // full
        rear = (rear + 1) % a.size();
        a[rear] = x;
        count++;
        return true;
    }
    bool pop() {
        if (count == 0) return false;               // empty
        front = (front + 1) % a.size();
        count--;
        return true;
    }
    int peek() const { return a[front]; }
    bool empty() const { return count == 0; }
};

int main() {

    CircularQueue q(4);
    q.push(1); q.push(2); q.push(3);
    q.pop(); q.pop();                       // front moves to 3
    q.push(4); q.push(5);                   // 5 wraps to index 0
    cout << boolalpha << q.push(6) << " " << q.push(7) << endl;
    // true false   (6 fits, then full)
    while (!q.empty()) { cout << q.peek() << " "; q.pop(); }
    cout << endl;                           // 3 4 5 6

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Stack with a linked list ->  push / pop at the head
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
using namespace std;

class ListStack {
    struct Node { int val; Node* next; };
    Node* head = nullptr;
public:
    ~ListStack() { while (head) pop(); }
    void push(int x) { head = new Node{x, head}; }
    void pop() { Node* t = head; head = head->next; delete t; }
    int top() const { return head->val; }
    bool empty() const { return !head; }
};

int main() {

    ListStack s;
    for (int x : {1, 2, 3}) s.push(x);
    while (!s.empty()) { cout << s.top() << " "; s.pop(); }
    cout << endl;                           // 3 2 1

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Queue with a linked list ->  push at tail, pop at head
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
using namespace std;

class ListQueue {
    struct Node { int val; Node* next; };
    Node *head = nullptr, *tail = nullptr;
public:
    ~ListQueue() { while (head) pop(); }
    void push(int x) {
        Node* n = new Node{x, nullptr};
        if (tail) tail->next = n; else head = n;
        tail = n;
    }
    void pop() {
        Node* t = head;
        head = head->next;
        if (!head) tail = nullptr;
        delete t;
    }
    int front() const { return head->val; }
    bool empty() const { return !head; }
};

int main() {

    ListQueue q;
    for (int x : {1, 2, 3}) q.push(x);
    while (!q.empty()) { cout << q.front() << " "; q.pop(); }
    cout << endl;                           // 1 2 3

    return 0;
}
