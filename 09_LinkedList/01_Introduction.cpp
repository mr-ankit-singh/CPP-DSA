/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                       LINKED LIST  —  INTRODUCTION                        ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  What is a linked list?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ A chain of NODES. Each node holds a VALUE and a POINTER to the
 *    next node. The last node points to nullptr.
 *  ✔ We only keep a pointer to the FIRST node: the HEAD.
 *  ✔ Nodes can be ANYWHERE in memory (not side by side like an array).
 *
 *        head
 *         │
 *         ▼
 *        ┌────┬───┐    ┌────┬───┐    ┌────┬───┐    ┌────┬───┐
 *        │ 10 │ ●─┼───►│ 20 │ ●─┼───►│ 30 │ ●─┼───►│ 40 │ ∅ │
 *        └────┴───┘    └────┴───┘    └────┴───┘    └────┴───┘
 *         data next                                      nullptr
 *
 *  Memory picture: array vs list
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        ARRAY (one block, side by side)
 *        address: 1000  1004  1008  1012
 *                ┌─────┬─────┬─────┬─────┐
 *                │ 10  │ 20  │ 30  │ 40  │       a[2] = base + 2×4
 *                └─────┴─────┴─────┴─────┘       → O(1)
 *
 *        LINKED LIST (scattered, joined by pointers)
 *        address 5000: [10 | 7200]
 *        address 7200: [20 | 3100]          to reach the 3rd node you
 *        address 3100: [30 | 9400]          MUST walk 10 → 20 → 30
 *        address 9400: [40 | null]          → O(n)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  TYPES                                                               ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        SINGLY        A ──► B ──► C ──► ∅
 *
 *        DOUBLY   ∅ ◄── A ◄──► B ◄──► C ──► ∅      (prev + next)
 *
 *        CIRCULAR      A ──► B ──► C
 *                      ▲           │
 *                      └───────────┘               (last → first)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  LINKED LIST vs ARRAY / VECTOR                                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   OPERATION                        ARRAY / VECTOR    LINKED LIST
 *   ───────────────────────────────  ────────────────  ───────────────
 *   access k-th element              O(1)              O(n)
 *   search a value                   O(n)              O(n)
 *   insert / delete at the FRONT     O(n) (shift)      O(1)
 *   insert / delete at the END       O(1) amortized    O(1) with tail
 *   insert / delete in the middle    O(n) (shift)      O(1) if you have
 *   (given the position)                               the node pointer
 *   memory per element               just the value    value + pointer(s)
 *   cache friendliness               excellent         poor (scattered)
 *
 *        insert X after B — no shifting, only 2 pointer changes:
 *
 *        before:  A ──► B ──────────► C
 *        after :  A ──► B ──► X ──► C
 *                         └─①─┘  └─②─┘
 *                 ① X->next = B->next      ② B->next = X
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  WHY USE A LINKED LIST?                                              ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ O(1) insert / delete when you already hold the node (no shifting)
 *  ✔ Size grows one node at a time (no big re-allocation / copying)
 *  ✔ Pointers to nodes stay valid when others are inserted / removed
 *    (vector iterators can break after push_back)
 *  ✔ Building block of: LRU cache, hash table chaining, adjacency
 *    lists, deques, undo / redo history, music playlists, OS memory
 *    free-lists
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   4)  WHERE TO USE / WHERE NOT                                            ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   USE A LINKED LIST WHEN                 DON'T, USE INSTEAD
 *   ─────────────────────────────────────  ─────────────────────────────
 *   many inserts / deletes in the middle   need index access a[i]
 *   at known positions (LRU, editors)      → vector
 *   need stable node addresses             mostly scanning / sorting
 *                                          → vector (much faster cache)
 *   splice / move whole chains in O(1)     small data → vector is
 *                                          faster even for inserts
 *
 *  ✔ In interviews, linked lists test your POINTER handling, not
 *    performance. In real C++ code, vector is the default.
 */


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  First linked list ->  create 3 nodes by hand and walk them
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

    Node* head = new Node(10);
    head->next = new Node(20);
    head->next->next = new Node(30);

    for (Node* cur = head; cur != nullptr; cur = cur->next)
        cout << cur->val << " -> ";
    cout << "null" << endl;                 // 10 -> 20 -> 30 -> null

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Nodes are scattered in memory ->  print each node's address
│  ✔ Addresses are NOT 4 bytes apart like an array
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

struct Node {
    int val;
    Node* next;
    Node(int v) : val(v), next(nullptr) {}
};

int main() {

    Node* head = new Node(10);
    head->next = new Node(20);
    head->next->next = new Node(30);

    vector<int> arr = {10, 20, 30};
    cout << "array gap : " << (char*)&arr[1] - (char*)&arr[0] << " bytes"
         << endl;                           // array gap : 4 bytes
    cout << "nodes are separate objects joined by pointers" << endl;
    cout << (head->next != head + 1 ? "list: not side by side" : "?")
         << endl;                           // list: not side by side

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Insert in the middle ->  2 pointer changes, nothing shifts
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
using namespace std;

struct Node {
    int val;
    Node* next;
    Node(int v) : val(v), next(nullptr) {}
};

void print(Node* h) {
    for (; h; h = h->next) cout << h->val << " ";
    cout << endl;
}

int main() {

    Node* a = new Node(1);
    Node* b = new Node(2);
    Node* c = new Node(4);
    a->next = b; b->next = c;
    print(a);                               // 1 2 4

    Node* x = new Node(3);                  // insert 3 after b
    x->next = b->next;                      // ① x points to c
    b->next = x;                            // ② b points to x
    print(a);                               // 1 2 3 4

    return 0;
}
