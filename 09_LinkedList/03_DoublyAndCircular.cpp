/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                     DOUBLY  +  CIRCULAR LINKED LISTS                      ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Doubly linked list
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Each node has TWO pointers: prev and next
 *  ✔ Walk both ways, and delete a node in O(1) when you have it
 *    (no need to search for the node before it)
 *
 *                head                                  tail
 *                 ▼                                     ▼
 *        null ◄─[prev| 1 |next]◄──►[prev| 2 |next]◄──►[prev| 3 |next]─► null
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  DELETE A NODE IN O(1)  (the main reason to use doubly)              ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        delete B from   A ◄──► B ◄──► C
 *
 *        ① B->prev->next = B->next        A ─────────► C
 *        ② B->next->prev = B->prev        A ◄───────── C
 *
 *        result:         A ◄──────► C        (B is free → delete it)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  INSERT X AFTER NODE A  (4 pointer changes)                          ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        before:   A ◄──► C
 *
 *        ① X->prev = A          ② X->next = C
 *        ③ C->prev = X          ④ A->next = X
 *
 *        after :   A ◄──► X ◄──► C
 *
 *  ✔ Tip: use 2 DUMMY nodes (head sentinel, tail sentinel). Then every
 *    real node has a prev and a next → no null checks (used in LRU
 *    cache, file 21)
 *
 *        [HEAD] ◄──► 1 ◄──► 2 ◄──► [TAIL]
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  CIRCULAR LINKED LIST                                                ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ The last node points back to the first. There is no null.
 *
 *                 ┌─────────────────────────┐
 *                 ▼                         │
 *        head → [1] ──► [2] ──► [3] ──► [4] ┘
 *
 *  ✔ Traverse with do-while and stop when you are back at head
 *  ✔ Use: round-robin scheduling, playlists on repeat, Josephus problem
 *  ⚠ A normal `while (cur)` loop never stops on a circular list!
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   4)  COMPARISON                                                          ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   FEATURE                   SINGLY     DOUBLY       CIRCULAR
 *   ────────────────────────  ─────────  ───────────  ─────────────
 *   pointers per node         1          2            1 (or 2)
 *   go backwards              no         yes          no (go around)
 *   delete given node         O(n)*      O(1)         O(n)*
 *   memory                    least      more         same as base
 *   end of list               nullptr    nullptr      back to head
 *        * need the previous node
 */


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Doubly list ->  push front / back, print forwards and backwards
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
using namespace std;

struct DNode {
    int val;
    DNode *prev, *next;
    DNode(int v) : val(v), prev(nullptr), next(nullptr) {}
};

int main() {

    DNode *head = nullptr, *tail = nullptr;
    for (int x : {1, 2, 3}) {               // push back
        DNode* n = new DNode(x);
        n->prev = tail;
        if (tail) tail->next = n; else head = n;
        tail = n;
    }
    DNode* f = new DNode(0);                // push front
    f->next = head; head->prev = f; head = f;

    for (DNode* c = head; c; c = c->next) cout << c->val << " ";
    cout << endl;                           // 0 1 2 3
    for (DNode* c = tail; c; c = c->prev) cout << c->val << " ";
    cout << endl;                           // 3 2 1 0

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Delete a node in O(1) ->  with head / tail sentinels, no null checks
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
using namespace std;

struct DNode {
    int val;
    DNode *prev, *next;
    DNode(int v) : val(v), prev(nullptr), next(nullptr) {}
};

DNode *H = new DNode(0), *T = new DNode(0);         // sentinels

void insertBefore(DNode* pos, DNode* x) {
    x->prev = pos->prev; x->next = pos;
    pos->prev->next = x; pos->prev = x;
}

void unlink(DNode* x) {
    x->prev->next = x->next;                // ①
    x->next->prev = x->prev;                // ②
}

void print() {
    for (DNode* c = H->next; c != T; c = c->next) cout << c->val << " ";
    cout << endl;
}

int main() {

    H->next = T; T->prev = H;
    DNode* nodes[4];
    for (int i = 0; i < 4; i++) {
        nodes[i] = new DNode(i + 1);
        insertBefore(T, nodes[i]);          // push back
    }
    print();                                // 1 2 3 4
    unlink(nodes[1]);                       // remove "2" directly
    delete nodes[1];
    print();                                // 1 3 4

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Circular list ->  build, traverse once with do-while
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
using namespace std;

struct Node {
    int val;
    Node* next;
    Node(int v) : val(v), next(nullptr) {}
};

int main() {

    Node* head = new Node(1);
    Node* cur = head;
    for (int v = 2; v <= 4; v++) { cur->next = new Node(v); cur = cur->next; }
    cur->next = head;                       // close the circle

    Node* p = head;
    do {
        cout << p->val << " ";
        p = p->next;
    } while (p != head);
    cout << endl;                           // 1 2 3 4

    cout << head->next->next->next->next->val << endl;  // 1 (back to start)

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Josephus problem with a circular list ->  n people, every k-th leaves
│
│        n = 5, k = 2:   1 2 3 4 5  → 2 out → 4 out → 1 out → 5 out
│        survivor = 3
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
using namespace std;

struct Node {
    int val;
    Node* next;
    Node(int v) : val(v), next(nullptr) {}
};

int main() {

    int n = 5, k = 2;
    Node* head = new Node(1);
    Node* tail = head;
    for (int i = 2; i <= n; i++) {
        tail->next = new Node(i);
        tail = tail->next;
    }
    tail->next = head;

    Node* prev = tail;
    Node* cur = head;
    while (cur->next != cur) {
        for (int i = 1; i < k; i++) { prev = cur; cur = cur->next; }
        cout << cur->val << " out, ";
        prev->next = cur->next;
        delete cur;
        cur = prev->next;
    }
    cout << "survivor " << cur->val << endl;
    // 2 out, 4 out, 1 out, 5 out, survivor 3

    return 0;
}
