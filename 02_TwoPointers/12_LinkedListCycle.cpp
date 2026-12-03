/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                12.  LINKED LIST CYCLE  (+ find the start)                 ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Slow / fast (Floyd)         Source : LeetCode 141, 142
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Part A: does the linked list have a cycle?
 *  ✔ Part B: if yes, return the node where the cycle STARTS
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        3 ──► 2 ──► 0 ──► -4
 *              ▲            │
 *              └────────────┘          cycle starts at node 2
 *
 *  How to identify  (WHY TWO POINTERS?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : linked list + "cycle / loop", O(1) memory
 *  ✔ Reason  : slow moves 1 step, fast moves 2 steps. Without a cycle
 *    fast reaches null. With a cycle, fast gains 1 step per move and
 *    must CATCH slow inside the loop (like a faster runner on a
 *    circular track).
 *  ✔ Part B trick: after they meet, put one pointer back at head and
 *    move BOTH 1 step at a time. They meet at the cycle start.
 *    (distance head→start == distance meet→start, going around)
 *
 *        a = head to start, b = start to meeting point, c = rest of loop
 *
 *        head ──a──► start ──b──► meet
 *                      ▲            │
 *                      └─────c──────┘
 *
 *        slow walked a + b, fast walked a + b + (b + c) = 2(a + b)
 *        → a = c   → walking a from head and c from meet ends together
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME      SPACE
 *   ───────────────────────────────  ────────  ──────
 *   1. hash set of visited nodes     O(n)      O(n)
 *   2. Floyd slow / fast  (best)     O(n)      O(1)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Hash set ->  seen this node before? → cycle (and that's the start)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <unordered_set>
using namespace std;

struct Node {
    int val;
    Node* next;
    Node(int v) : val(v), next(nullptr) {}
};

int main() {

    Node *a = new Node(3), *b = new Node(2), *c = new Node(0),
         *d = new Node(-4);
    a->next = b; b->next = c; c->next = d; d->next = b;     // cycle

    unordered_set<Node*> seen;
    for (Node* p = a; p; p = p->next) {
        if (seen.count(p)) {
            cout << "cycle starts at " << p->val << endl;   // ... at 2
            break;
        }
        seen.insert(p);
    }

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Floyd (BEST) ->  meet inside the loop, then walk from head and meet
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
using namespace std;

struct Node {
    int val;
    Node* next;
    Node(int v) : val(v), next(nullptr) {}
};

Node* cycleStart(Node* head) {
    Node *slow = head, *fast = head;
    while (fast && fast->next) {
        slow = slow->next;
        fast = fast->next->next;
        if (slow == fast) {                 // Part A: cycle found
            Node* p = head;
            while (p != slow) { p = p->next; slow = slow->next; }
            return p;                       // Part B: start node
        }
    }
    return nullptr;                         // no cycle
}

int main() {

    Node *a = new Node(3), *b = new Node(2), *c = new Node(0),
         *d = new Node(-4);
    a->next = b; b->next = c; c->next = d; d->next = b;
    Node* s = cycleStart(a);
    cout << (s ? s->val : -1) << endl;      // 2

    Node* x = new Node(1);
    x->next = new Node(2);                  // no cycle
    cout << (cycleStart(x) == nullptr) << endl;     // 1

    return 0;
}
