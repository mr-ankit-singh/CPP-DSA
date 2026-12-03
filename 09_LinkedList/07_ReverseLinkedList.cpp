/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                         07.  REVERSE LINKED LIST                          ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Reverse (prev / cur / next)  Source : LeetCode 206
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Reverse a singly linked list and return the new head
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        1 → 2 → 3 → 4 → 5 → null    ──►    5 → 4 → 3 → 2 → 1 → null
 *
 *  How to identify  (WHICH LINKED LIST TECHNIQUE?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "reverse", and it appears INSIDE many other questions
 *    (palindrome, reorder, k-group, add numbers)
 *  ✔ Idea    : walk once and turn every arrow around. Keep 3 pointers:
 *        prev = the already-reversed part
 *        cur  = the node we are flipping now
 *        next = the rest of the list (saved BEFORE flipping, or lost!)
 *
 *  Pointer pictures, step by step
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *   start      prev=null   cur
 *                           ▼
 *              null        [1] → [2] → [3] → null
 *
 *   step 1     next = 2,  1->next = null,  prev = 1,  cur = 2
 *              null ← [1]   [2] → [3] → null
 *                     prev   cur
 *
 *   step 2     next = 3,  2->next = 1,     prev = 2,  cur = 3
 *              null ← [1] ← [2]   [3] → null
 *                           prev   cur
 *
 *   step 3     next = null, 3->next = 2,   prev = 3,  cur = null
 *              null ← [1] ← [2] ← [3]
 *                                 prev   cur = null → STOP
 *
 *   new head = prev = [3]  ✔
 *
 *  Recursive idea
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        reverse(1 → 2 → 3):
 *            newHead = reverse(2 → 3)  →  3 → 2,  and 2->next is null
 *            now make 2 point back to 1:  1->next->next = 1  (2 → 1)
 *            cut 1's old arrow:           1->next = null
 *            result: 3 → 2 → 1
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME      SPACE
 *   ───────────────────────────────  ────────  ──────
 *   1. copy values to a stack/vector O(n)      O(n)
 *   2. iterative 3 pointers  (best)  O(n)      O(1)
 *   3. recursive                     O(n)      O(n) stack
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Stack of values ->  push all, pop back into the nodes
│  ✔ Easy, but O(n) extra space and only swaps VALUES, not nodes
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <stack>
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
    stack<int> st;
    for (ListNode* p = head; p; p = p->next) st.push(p->val);
    for (ListNode* p = head; p; p = p->next) { p->val = st.top(); st.pop(); }
    for (ListNode* p = head; p; p = p->next) cout << p->val << " ";
    cout << endl;                           // 5 4 3 2 1

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Iterative (BEST) ->  next = cur->next; cur->next = prev; move both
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

ListNode* reverseList(ListNode* head) {
    ListNode *prev = nullptr, *cur = head;
    while (cur) {
        ListNode* nxt = cur->next;          // 1) save the rest
        cur->next = prev;                   // 2) flip the arrow
        prev = cur;                         // 3) move prev
        cur = nxt;                          // 4) move cur
    }
    return prev;
}

int main() {

    for (ListNode* p = reverseList(build({1, 2, 3, 4, 5})); p; p = p->next)
        cout << p->val << " ";
    cout << endl;                           // 5 4 3 2 1
    cout << (reverseList(nullptr) == nullptr) << endl;     // 1

    return 0;
}


/*
┌── Approach 3 ─────────────────────────────────────────────────────────────┐
│  Recursive ->  reverse the rest, then hook the current node at the end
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

ListNode* reverseRec(ListNode* head) {
    if (!head || !head->next) return head;  // 0 or 1 node
    ListNode* newHead = reverseRec(head->next);
    head->next->next = head;                // the next node points back
    head->next = nullptr;                   // cut the old arrow
    return newHead;
}

int main() {

    for (ListNode* p = reverseRec(build({1, 2, 3})); p; p = p->next)
        cout << p->val << " ";
    cout << endl;                           // 3 2 1

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Follow-up: reverse only positions left..right (LeetCode 92)
│
│        1 → [2 → 3 → 4] → 5,  left = 2, right = 4  →  1 → 4 → 3 → 2 → 5
│        move "front insertion": take the node after `start`, put it
│        right after `before`, repeat (right - left) times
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

ListNode* reverseBetween(ListNode* head, int left, int right) {
    ListNode dummy(0);
    dummy.next = head;
    ListNode* before = &dummy;
    for (int i = 1; i < left; i++) before = before->next;
    ListNode* start = before->next;
    for (int i = 0; i < right - left; i++) {
        ListNode* move = start->next;       // node to move
        start->next = move->next;
        move->next = before->next;
        before->next = move;
    }
    return dummy.next;
}

int main() {

    for (ListNode* p = reverseBetween(build({1, 2, 3, 4, 5}), 2, 4); p;
         p = p->next)
        cout << p->val << " ";
    cout << endl;                           // 1 4 3 2 5

    return 0;
}
