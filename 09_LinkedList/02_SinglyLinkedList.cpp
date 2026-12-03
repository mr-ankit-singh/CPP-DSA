/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                   SINGLY LINKED LIST  —  IMPLEMENTATION                   ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  The node and the helpers used in EVERY question file
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        struct ListNode {
 *            int val;
 *            ListNode* next;
 *            ListNode(int v) : val(v), next(nullptr) {}
 *        };
 *
 *        build({1, 2, 3})  →  1 → 2 → 3 → null
 *        print(head)       →  prints "1 2 3"
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  ALL OPERATIONS                                                      ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   OPERATION               HOW                                 TIME
 *   ──────────────────────  ──────────────────────────────────  ──────
 *   traverse / print        cur = cur->next until null          O(n)
 *   length                  count while walking                 O(n)
 *   search(x)               walk, compare                       O(n)
 *   insert at head          new->next = head; head = new        O(1)
 *   insert at tail          walk to last (or keep a tail ptr)   O(n)/O(1)
 *   insert at position k    walk to node k-1, link              O(k)
 *   delete head             head = head->next, free old         O(1)
 *   delete value x          find the node BEFORE x, skip it     O(n)
 *   delete at position k    walk to node k-1, skip              O(k)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  INSERT AT HEAD                                                      ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        before:        head
 *                         ▼
 *                        [1] → [2] → null
 *
 *        new node [0]:   [0]                 ① node->next = head
 *                         │
 *                         └──► [1] → [2] → null
 *
 *        ② head = node:  head
 *                         ▼
 *                        [0] → [1] → [2] → null
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  DELETE A VALUE  (needs the node BEFORE it)                          ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        delete 2 from  [1] → [2] → [3] → null
 *                        prev  del
 *
 *        prev->next = del->next:
 *
 *                        [1] ────────► [3] → null
 *                              [2] ─┘   (now unreachable → delete it)
 *
 *  ⚠ Deleting the HEAD is a special case (no node before it) → use a
 *    DUMMY node in front (file 05) to remove all special cases
 *  ⚠ Always `delete` removed nodes in C++ (or memory leaks)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   4)  COMMON BUGS                                                         ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ⚠ Dereferencing nullptr: check `cur` / `cur->next` before ->
 *  ⚠ Losing the rest of the list: save `next` BEFORE changing pointers
 *  ⚠ Forgetting to update `head` when the first node changes
 *  ⚠ Using a node after `delete`
 */


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  build() + print() helpers ->  used in every question file
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

struct ListNode {
    int val;
    ListNode* next;
    ListNode(int v) : val(v), next(nullptr) {}
};

ListNode* build(const vector<int>& v) {
    ListNode dummy(0), *t = &dummy;
    for (int x : v) { t->next = new ListNode(x); t = t->next; }
    return dummy.next;
}

void print(ListNode* h) {
    for (; h; h = h->next) cout << h->val << (h->next ? " -> " : "");
    cout << endl;
}

int main() {

    ListNode* head = build({1, 2, 3, 4});
    print(head);                            // 1 -> 2 -> 3 -> 4

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  length / search ->  walk the list once
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

struct ListNode {
    int val;
    ListNode* next;
    ListNode(int v) : val(v), next(nullptr) {}
};

ListNode* build(const vector<int>& v) {
    ListNode dummy(0), *t = &dummy;
    for (int x : v) { t->next = new ListNode(x); t = t->next; }
    return dummy.next;
}

int length(ListNode* h) {
    int n = 0;
    for (; h; h = h->next) n++;
    return n;
}

int search(ListNode* h, int x) {            // position or -1
    for (int pos = 0; h; h = h->next, pos++)
        if (h->val == x) return pos;
    return -1;
}

int main() {

    ListNode* head = build({5, 8, 2, 9});
    cout << length(head) << endl;           // 4
    cout << search(head, 2) << " " << search(head, 7) << endl;  // 2 -1

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Insert at head / tail / position ->  pointer changes in order
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

struct ListNode {
    int val;
    ListNode* next;
    ListNode(int v) : val(v), next(nullptr) {}
};

void print(ListNode* h) {
    for (; h; h = h->next) cout << h->val << " ";
    cout << endl;
}

ListNode* insertHead(ListNode* head, int x) {
    ListNode* node = new ListNode(x);
    node->next = head;                      // ①
    return node;                            // ② new head
}

ListNode* insertTail(ListNode* head, int x) {
    ListNode* node = new ListNode(x);
    if (!head) return node;
    ListNode* cur = head;
    while (cur->next) cur = cur->next;      // walk to the last node
    cur->next = node;
    return head;
}

ListNode* insertAt(ListNode* head, int pos, int x) {    // pos 0 = head
    if (pos == 0) return insertHead(head, x);
    ListNode* prev = head;
    for (int i = 0; i < pos - 1 && prev; i++) prev = prev->next;
    if (!prev) return head;                 // position too big
    ListNode* node = new ListNode(x);
    node->next = prev->next;
    prev->next = node;
    return head;
}

int main() {

    ListNode* head = nullptr;
    head = insertTail(head, 2);
    head = insertTail(head, 4);
    print(head);                            // 2 4
    head = insertHead(head, 1);
    print(head);                            // 1 2 4
    head = insertAt(head, 2, 3);
    print(head);                            // 1 2 3 4

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Delete head / value / position ->  find the node BEFORE, skip, free
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

struct ListNode {
    int val;
    ListNode* next;
    ListNode(int v) : val(v), next(nullptr) {}
};

ListNode* build(const vector<int>& v) {
    ListNode dummy(0), *t = &dummy;
    for (int x : v) { t->next = new ListNode(x); t = t->next; }
    return dummy.next;
}

void print(ListNode* h) {
    for (; h; h = h->next) cout << h->val << " ";
    cout << endl;
}

ListNode* deleteValue(ListNode* head, int x) {
    if (!head) return nullptr;
    if (head->val == x) {                   // special case: head
        ListNode* nh = head->next;
        delete head;
        return nh;
    }
    ListNode* prev = head;
    while (prev->next && prev->next->val != x) prev = prev->next;
    if (prev->next) {
        ListNode* del = prev->next;
        prev->next = del->next;             // skip it
        delete del;
    }
    return head;
}

int main() {

    ListNode* head = build({1, 2, 3, 4});
    head = deleteValue(head, 3);  print(head);      // 1 2 4
    head = deleteValue(head, 1);  print(head);      // 2 4
    head = deleteValue(head, 9);  print(head);      // 2 4

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Full class ->  head + tail + size, O(1) push_front / push_back,
│                 destructor frees every node
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
using namespace std;

class LinkedList {
    struct Node {
        int val;
        Node* next;
        Node(int v) : val(v), next(nullptr) {}
    };
    Node *head = nullptr, *tail = nullptr;
    int sz = 0;

public:
    ~LinkedList() {
        while (head) {
            Node* nxt = head->next;
            delete head;
            head = nxt;
        }
    }
    void pushFront(int x) {
        Node* n = new Node(x);
        n->next = head;
        head = n;
        if (!tail) tail = n;
        sz++;
    }
    void pushBack(int x) {
        Node* n = new Node(x);
        if (tail) tail->next = n;
        else head = n;
        tail = n;
        sz++;
    }
    bool popFront() {
        if (!head) return false;
        Node* old = head;
        head = head->next;
        if (!head) tail = nullptr;
        delete old;
        sz--;
        return true;
    }
    int size() const { return sz; }
    void print() const {
        for (Node* c = head; c; c = c->next) cout << c->val << " ";
        cout << endl;
    }
};

int main() {

    LinkedList l;
    l.pushBack(2); l.pushBack(3); l.pushFront(1);
    l.print();                              // 1 2 3
    l.popFront();
    l.print();                              // 2 3
    cout << l.size() << endl;               // 2

    return 0;
}
