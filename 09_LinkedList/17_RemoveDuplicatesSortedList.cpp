/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║            17.  REMOVE DUPLICATES FROM SORTED LIST  (I and II)            ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Skip equal neighbours       Source : LeetCode 83, 82
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ LC 83: keep ONE copy of each value
 *  ✔ LC 82: delete ALL nodes that have duplicates (keep only values
 *    that appear exactly once)
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        LC 83:  1 → 1 → 2 → 3 → 3   ──►   1 → 2 → 3
 *        LC 82:  1 → 2 → 3 → 3 → 4 → 4 → 5   ──►   1 → 2 → 5
 *
 *  How to identify  (WHICH LINKED LIST TECHNIQUE?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : SORTED list + duplicates → duplicates are NEIGHBOURS
 *  ✔ LC 83: if cur->next has the same value, skip it
 *    (cur->next = cur->next->next); else move cur
 *  ✔ LC 82: the head itself may be deleted → DUMMY node. prev points to
 *    the last SAFE node; when a run of equal values starts, skip the
 *    whole run.
 *
 *  Pointer pictures  (LC 83)
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        [1] → [1] → [2] → [3] → [3]
 *        cur   same → skip
 *        [1] ───────► [2] → [3] → [3]
 *        cur          different → cur moves to 2, then 3
 *                            [3] → [3]  same → skip
 *        result: 1 → 2 → 3 ✔
 *
 *  Pointer pictures  (LC 82)
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        dummy → 1 → 2 → 3 → 3 → 4 → 4 → 5
 *        prev
 *        1 unique  → prev = 1;   2 unique → prev = 2
 *        3 3 is a run → prev->next = (first node after the run) = 4
 *        dummy → 1 → 2 ──────────► 4 → 4 → 5
 *        4 4 is a run → prev->next = 5
 *        dummy → 1 → 2 ────────────────────► 5   ✔
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME      SPACE
 *   ───────────────────────────────  ────────  ──────
 *   1. LC 83: skip equal next        O(n)      O(1)
 *   2. LC 82: dummy + skip runs      O(n)      O(1)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  LC 83 ->  keep one copy: skip next while equal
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

ListNode* deleteDuplicates(ListNode* head) {
    ListNode* cur = head;
    while (cur && cur->next) {
        if (cur->val == cur->next->val) {
            ListNode* del = cur->next;
            cur->next = del->next;
            delete del;
        } else cur = cur->next;
    }
    return head;
}

int main() {

    for (ListNode* p = deleteDuplicates(build({1, 1, 2, 3, 3})); p;
         p = p->next)
        cout << p->val << " ";
    cout << endl;                           // 1 2 3

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  LC 82 ->  dummy + prev, skip whole runs of equal values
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

ListNode* deleteAllDuplicates(ListNode* head) {
    ListNode dummy(0);
    dummy.next = head;
    ListNode* prev = &dummy;
    while (prev->next) {
        ListNode* cur = prev->next;
        if (cur->next && cur->next->val == cur->val) {
            int v = cur->val;
            while (cur && cur->val == v) {          // skip the run
                ListNode* del = cur;
                cur = cur->next;
                delete del;
            }
            prev->next = cur;
        } else prev = cur;                          // cur is unique
    }
    return dummy.next;
}

void print(ListNode* h) {
    if (!h) cout << "(empty)";
    for (; h; h = h->next) cout << h->val << " ";
    cout << endl;
}

int main() {

    print(deleteAllDuplicates(build({1, 2, 3, 3, 4, 4, 5})));  // 1 2 5
    print(deleteAllDuplicates(build({1, 1, 1, 2, 3})));        // 2 3
    print(deleteAllDuplicates(build({1, 1})));                 // (empty)

    return 0;
}
