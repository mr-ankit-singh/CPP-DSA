/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                        29.  DESIGN CIRCULAR DEQUE                         ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Circular array, front moves BOTH ways  Source : LC 641
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Fixed capacity k. insertFront, insertLast, deleteFront,
 *    deleteLast, getFront, getRear, isEmpty, isFull — all O(1).
 *
 *  How to identify  (WHY CIRCULAR ARRAY?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "add / remove at BOTH ends" with fixed size
 *  ✔ Same ring as file 28, plus ONE new move: front goes BACKWARDS
 *        front = (front - 1 + cap) % cap     (+cap avoids negatives)
 *
 *        the 4 moves (cap = 4):
 *
 *        insertFront : front = (front - 1 + cap) % cap, a[front] = x
 *        deleteFront : front = (front + 1) % cap
 *        insertLast  : a[(front + cnt) % cap] = x
 *        deleteLast  : just cnt--  (the last cell is forgotten)
 *
 *  State step by step  (cap = 4)
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        operation       array              front  cnt  deque (F→R)
 *        ─────────────   ─────────────────  ─────  ───  ───────────
 *        insertLast 1    [1 | _ | _ | _]    0      1    1
 *        insertLast 2    [1 | 2 | _ | _]    0      2    1 2
 *        insertFront 3   [1 | 2 | _ | 3]    3      3    3 1 2
 *                         front = (0-1+4)%4 = 3 → wraps to the end
 *        insertFront 4   [1 | 2 | 4 | 3]    2      4    4 3 1 2
 *        deleteLast      [1 | _ | 4 | 3]    2      3    4 3 1
 *        getRear         → a[(2+3-1)%4] = a[0] = 1
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME per op   SPACE
 *   ───────────────────────────────  ────────────  ──────
 *   1. vector, insert at begin()     O(k) front    O(k)
 *   2. circular array (best)         O(1)          O(k)
 */


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Circular array (BEST) ->  front can step back with (front-1+cap)%cap
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

class MyCircularDeque {
    vector<int> a;
    int front = 0, cnt = 0, cap;
public:
    MyCircularDeque(int k) : a(k), cap(k) {}
    bool insertFront(int x) {
        if (isFull()) return false;
        front = (front - 1 + cap) % cap;
        a[front] = x;
        cnt++;
        return true;
    }
    bool insertLast(int x) {
        if (isFull()) return false;
        a[(front + cnt) % cap] = x;
        cnt++;
        return true;
    }
    bool deleteFront() {
        if (isEmpty()) return false;
        front = (front + 1) % cap;
        cnt--;
        return true;
    }
    bool deleteLast() {
        if (isEmpty()) return false;
        cnt--;
        return true;
    }
    int getFront() { return isEmpty() ? -1 : a[front]; }
    int getRear() { return isEmpty() ? -1 : a[(front + cnt - 1) % cap]; }
    bool isEmpty() { return cnt == 0; }
    bool isFull() { return cnt == cap; }
};

int main() {

    MyCircularDeque d(4);
    d.insertLast(1); d.insertLast(2);
    d.insertFront(3); d.insertFront(4);
    cout << d.isFull() << " " << d.insertLast(9) << endl;     // 1 0
    cout << d.getFront() << " " << d.getRear() << endl;       // 4 2
    d.deleteLast();
    cout << d.getRear() << endl;                              // 1
    d.deleteFront();
    cout << d.getFront() << endl;                             // 3

    return 0;
}
