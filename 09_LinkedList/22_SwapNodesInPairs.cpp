/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                         22.  SWAP NODES IN PAIRS                          ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Dummy + re-link pairs       Source : LeetCode 24
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Swap every two adjacent nodes (change the LINKS, not the values)
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        1 → 2 → 3 → 4      ──►   2 → 1 → 4 → 3
 *        1 → 2 → 3          ──►   2 → 1 → 3
 *
 *  How to identify  (WHICH LINKED LIST TECHNIQUE?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "swap pairs" = reverse in groups of k = 2 (file 20)
 *  ✔ The head changes (2 becomes first) → DUMMY. For each pair
 *    (first, second) with `prev` before them, 3 pointer changes:
 *
 *  Pointer pictures
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *   before:   prev → [1] → [2] → [3] → [4]
 *                    first second
 *
 *   ① first->next  = second->next      [1] → [3]
 *   ② second->next = first             [2] → [1]
 *   ③ prev->next   = second            prev → [2]
 *
 *   after:    prev → [2] → [1] → [3] → [4]
 *                          prev (move here: the new second of the pair)
 *
 *   repeat with first = 3, second = 4:
 *             dummy → 2 → 1 → 4 → 3   ✔
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME      SPACE
 *   ───────────────────────────────  ────────  ──────
 *   1. swap values (not allowed in   O(n)      O(1)
 *      the real problem, but easy)
 *   2. recursive                     O(n)      O(n) stack
 *   3. iterative dummy  (best)       O(n)      O(1)
 */


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Recursive ->  second becomes head, first->next = swap(rest)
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

ListNode* swapPairs(ListNode* head) {
    if (!head || !head->next) return head;
    ListNode* second = head->next;
    head->next = swapPairs(second->next);
    second->next = head;
    return second;
}

int main() {

    for (ListNode* p = swapPairs(build({1, 2, 3, 4})); p; p = p->next)
        cout << p->val << " ";
    cout << endl;                           // 2 1 4 3

    return 0;
}


/*
┌── Approach 3 ─────────────────────────────────────────────────────────────┐
│  Iterative dummy (BEST) ->  the 3 pointer changes per pair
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

ListNode* swapPairs(ListNode* head) {
    ListNode dummy(0);
    dummy.next = head;
    ListNode* prev = &dummy;
    while (prev->next && prev->next->next) {
        ListNode *first = prev->next, *second = first->next;
        first->next = second->next;         // ①
        second->next = first;               // ②
        prev->next = second;                // ③
        prev = first;
    }
    return dummy.next;
}

int main() {

    for (auto v : {vector<int>{1, 2, 3, 4}, vector<int>{1, 2, 3},
                   vector<int>{1}}) {
        for (ListNode* p = swapPairs(build(v)); p; p = p->next)
            cout << p->val << " ";
        cout << endl;
    }
    // 2 1 4 3
    // 2 1 3
    // 1

    return 0;
}
