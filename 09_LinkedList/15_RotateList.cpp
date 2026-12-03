/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                             15.  ROTATE LIST                              ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Make a ring, cut it         Source : LeetCode 61
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Rotate the list to the RIGHT by k places
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        1 → 2 → 3 → 4 → 5,  k = 2    ──►    4 → 5 → 1 → 2 → 3
 *        0 → 1 → 2,          k = 4    ──►    2 → 0 → 1   (4 % 3 = 1)
 *
 *  How to identify  (WHICH LINKED LIST TECHNIQUE?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "rotate by k", k may be bigger than the length
 *  ✔ Idea    : rotating right by k = the last k nodes move to the
 *    front. Easiest with pointers:
 *        1) find the length n and the TAIL
 *        2) k %= n  (rotating n times does nothing)
 *        3) connect tail → head  (make a RING)
 *        4) walk to node (n - k) — it becomes the new tail
 *        5) new head = newTail->next, then CUT: newTail->next = null
 *
 *  Pointer pictures  (k = 2, n = 5)
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *   step 3: ring
 *                ┌───────────────────────────┐
 *                ▼                           │
 *        head → [1] → [2] → [3] → [4] → [5] ─┘
 *
 *   step 4: walk n - k = 3 nodes from head → newTail = [3]
 *
 *   step 5: cut after [3]
 *        newHead → [4] → [5] → [1] → [2] → [3] → null  ✔
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME        SPACE
 *   ───────────────────────────────  ──────────  ──────
 *   1. move last node to front, k    O(n × k)    O(1)
 *      times
 *   2. ring + cut  (best)            O(n)        O(1)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  k times: move the last node to the front ->  slow when k is big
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

int main() {

    ListNode* head = build({1, 2, 3, 4, 5});
    int k = 2;
    for (int t = 0; t < k; t++) {
        ListNode* prev = head;
        while (prev->next->next) prev = prev->next;     // second last
        ListNode* last = prev->next;
        prev->next = nullptr;
        last->next = head;
        head = last;
    }
    for (ListNode* p = head; p; p = p->next) cout << p->val << " ";
    cout << endl;                           // 4 5 1 2 3

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Ring + cut (BEST) ->  length, k %= n, tail->next = head, cut at n-k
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

ListNode* rotateRight(ListNode* head, int k) {
    if (!head || !head->next) return head;
    int n = 1;
    ListNode* tail = head;
    while (tail->next) { tail = tail->next; n++; }
    k %= n;
    if (k == 0) return head;
    tail->next = head;                      // ring
    ListNode* newTail = head;
    for (int i = 1; i < n - k; i++) newTail = newTail->next;
    ListNode* newHead = newTail->next;
    newTail->next = nullptr;                // cut
    return newHead;
}

int main() {

    for (ListNode* p = rotateRight(build({1, 2, 3, 4, 5}), 2); p; p = p->next)
        cout << p->val << " ";
    cout << endl;                           // 4 5 1 2 3
    for (ListNode* p = rotateRight(build({0, 1, 2}), 4); p; p = p->next)
        cout << p->val << " ";
    cout << endl;                           // 2 0 1

    return 0;
}
