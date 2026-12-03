/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                        09.  MERGE TWO SORTED LISTS                        ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Dummy + tail                Source : LeetCode 21
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Merge two sorted lists into one sorted list by RE-LINKING the
 *    existing nodes (no new nodes)
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        list1:  1 → 2 → 4
 *        list2:  1 → 3 → 4
 *        result: 1 → 1 → 2 → 3 → 4 → 4
 *
 *  How to identify  (WHICH LINKED LIST TECHNIQUE?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "merge", "two sorted lists", "build a new list"
 *  ✔ Idea    : DUMMY node as the start of the answer, and a TAIL pointer
 *    to its last node. Compare the two heads; attach the smaller one
 *    to tail; move that list forward. At the end attach whatever is
 *    left (it is already sorted).
 *  ✔ Why dummy? Without it, the first attach is a special case (the
 *    answer's head is unknown until the first comparison).
 *
 *  Pointer pictures, step by step
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        a: 1 → 2 → 4          b: 1 → 3 → 4
 *
 *        dummy                               a=1 b=1  take a (<=)
 *        dummy → 1a                          a=2 b=1  take b
 *        dummy → 1a → 1b                     a=2 b=3  take a
 *        dummy → 1a → 1b → 2                 a=4 b=3  take b
 *        dummy → 1a → 1b → 2 → 3             a=4 b=4  take a
 *        dummy → 1a → 1b → 2 → 3 → 4a        a=null   attach rest of b
 *        dummy → 1a → 1b → 2 → 3 → 4a → 4b   ✔ return dummy.next
 *                                        ▲
 *                                       tail moves here each step
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME        SPACE
 *   ───────────────────────────────  ──────────  ──────────
 *   1. collect values, sort, rebuild O((n+m)log) O(n + m)
 *   2. iterative dummy + tail (best) O(n + m)    O(1)
 *   3. recursive                     O(n + m)    O(n + m) stack
 */


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Iterative (BEST) ->  dummy + tail, attach the smaller head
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

ListNode* mergeTwo(ListNode* a, ListNode* b) {
    ListNode dummy(0);
    ListNode* tail = &dummy;
    while (a && b) {
        if (a->val <= b->val) { tail->next = a; a = a->next; }
        else { tail->next = b; b = b->next; }
        tail = tail->next;
    }
    tail->next = a ? a : b;                 // leftover is sorted
    return dummy.next;
}

int main() {

    for (ListNode* p = mergeTwo(build({1, 2, 4}), build({1, 3, 4})); p;
         p = p->next)
        cout << p->val << " ";
    cout << endl;                           // 1 1 2 3 4 4

    ListNode* e = mergeTwo(nullptr, build({0}));
    cout << e->val << endl;                 // 0

    return 0;
}


/*
┌── Approach 3 ─────────────────────────────────────────────────────────────┐
│  Recursive ->  smaller head + merge(rest)
│
│        merge(1→2→4, 1→3→4)
│          = 1a → merge(2→4, 1→3→4)
│                = 1b → merge(2→4, 3→4)
│                       = 2 → merge(4, 3→4) = 3 → merge(4, 4) ...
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

ListNode* mergeRec(ListNode* a, ListNode* b) {
    if (!a) return b;
    if (!b) return a;
    if (a->val <= b->val) { a->next = mergeRec(a->next, b); return a; }
    b->next = mergeRec(a, b->next);
    return b;
}

int main() {

    for (ListNode* p = mergeRec(build({1, 2, 4}), build({1, 3, 4})); p;
         p = p->next)
        cout << p->val << " ";
    cout << endl;                           // 1 1 2 3 4 4

    return 0;
}
