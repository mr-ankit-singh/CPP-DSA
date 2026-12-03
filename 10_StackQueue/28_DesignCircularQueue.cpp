/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                       28.  ★ DESIGN CIRCULAR QUEUE                        ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Array + front + count + modulo  Source : LeetCode 622
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Fixed-size queue of capacity k: enQueue, deQueue, Front, Rear,
 *    isEmpty, isFull. All in O(1).
 *
 *  How to identify  (WHY CIRCULAR?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "fixed size buffer", "ring buffer", "reuse the space"
 *  ✔ Problem with a plain array: after a few deQueues the free cells
 *    are at the START, but rear is stuck at the END → "full" while
 *    half the array is empty.
 *
 *        plain array, cap 4, after enQ 1 2 3 4, deQ, deQ:
 *          [ _ | _ | 3 | 4 ]    rear at the end → can't add ✘
 *
 *  ✔ Fix: wrap around with  index % capacity
 *        rear = (front + count) % cap      next free cell
 *        front moves: front = (front + 1) % cap
 *
 *        the ring (cap 4):
 *
 *                 [0]
 *              ┌───────┐
 *         [3]  │       │  [1]       indexes go 0 → 1 → 2 → 3 → 0 ...
 *              └───────┘
 *                 [2]
 *
 *  State step by step  (cap = 3)
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        operation   array          front  count  note
 *        ─────────   ─────────────  ─────  ─────  ─────────────────────
 *        enQ 1       [1 | _ | _]    0      1
 *        enQ 2       [1 | 2 | _]    0      2
 *        enQ 3       [1 | 2 | 3]    0      3      full
 *        enQ 4       [1 | 2 | 3]    0      3      false (full)
 *        deQ         [_ | 2 | 3]    1      2      front moves
 *        enQ 4       [4 | 2 | 3]    1      3      rear = (1+2)%3 = 0 ✔
 *        Rear()      → 4  (index (front+count-1)%cap = 0)
 *        Front()     → 2  (index front = 1)
 *
 *  ⚠ Why keep `count`? With only front and rear, "empty" and "full"
 *    both look like front == rear. A count (or one wasted cell)
 *    tells them apart.
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         enQ     deQ     SPACE
 *   ───────────────────────────────  ──────  ──────  ──────
 *   1. vector, erase the front       O(1)    O(k)    O(k)
 *   2. circular array (best)         O(1)    O(1)    O(k)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Plain vector ->  deQueue erases index 0, everything shifts left
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

class MyCircularQueue {
    vector<int> v;
    int cap;
public:
    MyCircularQueue(int k) : cap(k) {}
    bool enQueue(int x) {
        if ((int)v.size() == cap) return false;
        v.push_back(x);
        return true;
    }
    bool deQueue() {
        if (v.empty()) return false;
        v.erase(v.begin());                 // O(k) shift
        return true;
    }
    int Front() { return v.empty() ? -1 : v.front(); }
    int Rear() { return v.empty() ? -1 : v.back(); }
};

int main() {

    MyCircularQueue q(3);
    cout << q.enQueue(1) << q.enQueue(2) << q.enQueue(3) << q.enQueue(4);
    cout << " " << q.Rear() << " ";         // 1110 3
    q.deQueue();
    q.enQueue(4);
    cout << q.Front() << " " << q.Rear() << endl;   // 2 4

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Circular array (BEST) ->  front + count, every index % cap
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

class MyCircularQueue {
    vector<int> a;
    int front = 0, cnt = 0, cap;
public:
    MyCircularQueue(int k) : a(k), cap(k) {}
    bool enQueue(int x) {
        if (isFull()) return false;
        a[(front + cnt) % cap] = x;         // rear slot
        cnt++;
        return true;
    }
    bool deQueue() {
        if (isEmpty()) return false;
        front = (front + 1) % cap;
        cnt--;
        return true;
    }
    int Front() { return isEmpty() ? -1 : a[front]; }
    int Rear() { return isEmpty() ? -1 : a[(front + cnt - 1) % cap]; }
    bool isEmpty() { return cnt == 0; }
    bool isFull() { return cnt == cap; }
};

int main() {

    MyCircularQueue q(3);
    cout << q.enQueue(1) << q.enQueue(2) << q.enQueue(3) << q.enQueue(4);
    cout << " " << q.Rear() << " " << q.isFull() << " ";   // 1110 3 1
    cout << q.deQueue() << " ";             // 1
    cout << q.enQueue(4) << " ";            // 1
    cout << q.Front() << " " << q.Rear() << endl;          // 2 4

    return 0;
}
