/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                       20.  REVERSE NODES IN K-GROUP                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Reverse blocks + reconnect  Source : LeetCode 25 (Hard)
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Reverse the list k nodes at a time. If the last group has fewer
 *    than k nodes, leave it as it is.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        1 → 2 → 3 → 4 → 5,  k = 2   ──►   2 → 1 → 4 → 3 → 5
 *        1 → 2 → 3 → 4 → 5,  k = 3   ──►   3 → 2 → 1 → 4 → 5
 *
 *        k = 3:  [1 2 3] [4 5]
 *                 └ rev ┘ └ too short, keep ┘
 *
 *  How to identify  (WHICH LINKED LIST TECHNIQUE?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "reverse in groups of k"
 *  ✔ Tools   : DUMMY (the first group's head changes) + REVERSE
 *    (file 07) on each block + careful RECONNECTION.
 *  ✔ For each group keep:
 *        groupPrev = node just BEFORE the group (starts at dummy)
 *        kth       = last node of the group (check k nodes exist!)
 *        groupNext = node just AFTER the group
 *
 *  Pointer pictures  (k = 3)
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *   before:
 *        dummy → [1] → [2] → [3] → [4] → [5]
 *        gPrev                kth   gNext
 *
 *   reverse 1..3 (prev starts at gNext so 1 points to 4):
 *        [3] → [2] → [1] → [4] → [5]
 *
 *   reconnect:   gPrev->next = 3 (old kth),  gPrev = 1 (old first)
 *        dummy → [3] → [2] → [1] → [4] → [5]
 *                            gPrev
 *
 *   next group: only 2 nodes (4, 5) < k → stop  ✔
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME      SPACE
 *   ───────────────────────────────  ────────  ──────────
 *   1. copy values, reverse blocks   O(n)      O(n)
 *   2. recursive (reverse k, recurse O(n)      O(n / k) stack
 *      on the rest)
 *   3. iterative with dummy  (best)  O(n)      O(1)
 */


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Recursive ->  check k nodes exist, reverse them, attach the rest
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

ListNode* reverseKGroup(ListNode* head, int k) {
    ListNode* p = head;
    for (int i = 0; i < k; i++) {           // enough nodes?
        if (!p) return head;
        p = p->next;
    }
    ListNode *prev = reverseKGroup(p, k), *cur = head;  // rest first
    for (int i = 0; i < k; i++) {           // reverse this block
        ListNode* nxt = cur->next;
        cur->next = prev;
        prev = cur;
        cur = nxt;
    }
    return prev;
}

int main() {

    for (ListNode* q = reverseKGroup(build({1, 2, 3, 4, 5}), 2); q;
         q = q->next)
        cout << q->val << " ";
    cout << endl;                           // 2 1 4 3 5

    return 0;
}


/*
┌── Approach 3 ─────────────────────────────────────────────────────────────┐
│  Iterative with dummy (BEST) ->  groupPrev / kth / groupNext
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

ListNode* reverseKGroup(ListNode* head, int k) {
    ListNode dummy(0);
    dummy.next = head;
    ListNode* groupPrev = &dummy;
    while (true) {
        ListNode* kth = groupPrev;
        for (int i = 0; i < k && kth; i++) kth = kth->next;
        if (!kth) break;                    // fewer than k left
        ListNode* groupNext = kth->next;

        ListNode *prev = groupNext, *cur = groupPrev->next;
        while (cur != groupNext) {          // reverse the block
            ListNode* nxt = cur->next;
            cur->next = prev;
            prev = cur;
            cur = nxt;
        }
        ListNode* oldFirst = groupPrev->next;
        groupPrev->next = kth;              // kth is the new first
        groupPrev = oldFirst;               // old first is the new last
    }
    return dummy.next;
}

int main() {

    for (int k : {2, 3}) {
        for (ListNode* q = reverseKGroup(build({1, 2, 3, 4, 5}), k); q;
             q = q->next)
            cout << q->val << " ";
        cout << endl;
    }
    // 2 1 4 3 5
    // 3 2 1 4 5

    return 0;
}
