/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                    19.  COPY LIST WITH RANDOM POINTER                     ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Hash map old → new / interleave  Source : LeetCode 138
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Each node has `next` and `random` (random points to ANY node or
 *    null). Make a DEEP copy: all new nodes, with the same next and
 *    random structure.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        next  :  [7] ──► [13] ──► [11] ──► [10] ──► [1] ──► null
 *        random:   7 → null
 *                  13 → 7
 *                  11 → 1
 *                  10 → 11
 *                  1 → 7
 *
 *  How to identify  (WHICH LINKED LIST TECHNIQUE?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "deep copy" + extra pointers that jump anywhere
 *  ✔ Problem : when copying node X, X->random may point to a node we
 *    haven't copied YET. We need a way to find "the copy of node Y".
 *  ✔ Way 1 (hash map): pass 1 make a copy of every node, store
 *    map[old] = new. Pass 2 set new->next = map[old->next] and
 *    new->random = map[old->random].
 *  ✔ Way 2 (O(1) space): put each copy RIGHT AFTER its original.
 *    Then "copy of Y" = Y->next, no map needed.
 *
 *  Interleave trick, step by step
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *   step 1: insert copies after each node
 *        7 → 7' → 13 → 13' → 11 → 11' → 10 → 10' → 1 → 1'
 *
 *   step 2: set random of copies
 *        X'->random = X->random ? X->random->next : null
 *        e.g. 13->random = 7  →  13'->random = 7->next = 7' ✔
 *
 *   step 3: separate the two lists
 *        original: 7 → 13 → 11 → 10 → 1        (restored)
 *        copy    : 7'→ 13'→ 11'→ 10'→ 1'       ✔
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME      SPACE
 *   ───────────────────────────────  ────────  ──────
 *   1. hash map old → new  (2 pass)  O(n)      O(n)
 *   2. interleave (3 pass)  (best)   O(n)      O(1)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Hash map ->  map[old] = new, then wire next and random
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <unordered_map>
using namespace std;

struct Node {
    int val;
    Node *next, *random;
    Node(int v) : val(v), next(nullptr), random(nullptr) {}
};

Node* copyRandomList(Node* head) {
    unordered_map<Node*, Node*> mp;
    for (Node* p = head; p; p = p->next) mp[p] = new Node(p->val);
    for (Node* p = head; p; p = p->next) {
        mp[p]->next = p->next ? mp[p->next] : nullptr;
        mp[p]->random = p->random ? mp[p->random] : nullptr;
    }
    return head ? mp[head] : nullptr;
}

int main() {

    vector<Node*> n;
    for (int v : {7, 13, 11, 10, 1}) n.push_back(new Node(v));
    for (int i = 0; i + 1 < 5; i++) n[i]->next = n[i + 1];
    n[1]->random = n[0]; n[2]->random = n[4];
    n[3]->random = n[2]; n[4]->random = n[0];

    Node* c = copyRandomList(n[0]);
    for (Node* p = c; p; p = p->next)
        cout << p->val << "(" << (p->random ? p->random->val : -1) << ") ";
    cout << endl;               // 7(-1) 13(7) 11(1) 10(11) 1(7)
    cout << (c != n[0]) << endl;            // 1 (really new nodes)

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Interleave (BEST) ->  copy after original, set random, split
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

struct Node {
    int val;
    Node *next, *random;
    Node(int v) : val(v), next(nullptr), random(nullptr) {}
};

Node* copyRandomList(Node* head) {
    if (!head) return nullptr;
    for (Node* p = head; p; p = p->next->next) {    // 1) interleave
        Node* c = new Node(p->val);
        c->next = p->next;
        p->next = c;
    }
    for (Node* p = head; p; p = p->next->next)      // 2) random
        p->next->random = p->random ? p->random->next : nullptr;
    Node* copyHead = head->next;                    // 3) split
    for (Node* p = head; p; p = p->next) {
        Node* c = p->next;
        p->next = c->next;
        c->next = c->next ? c->next->next : nullptr;
    }
    return copyHead;
}

int main() {

    vector<Node*> n;
    for (int v : {7, 13, 11, 10, 1}) n.push_back(new Node(v));
    for (int i = 0; i + 1 < 5; i++) n[i]->next = n[i + 1];
    n[1]->random = n[0]; n[2]->random = n[4];
    n[3]->random = n[2]; n[4]->random = n[0];

    Node* c = copyRandomList(n[0]);
    for (Node* p = c; p; p = p->next)
        cout << p->val << "(" << (p->random ? p->random->val : -1) << ") ";
    cout << endl;               // 7(-1) 13(7) 11(1) 10(11) 1(7)
    for (Node* p = n[0]; p; p = p->next) cout << p->val << " ";
    cout << endl;               // 7 13 11 10 1  (original restored)

    return 0;
}
