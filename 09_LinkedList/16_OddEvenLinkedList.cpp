/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                         16.  ODD EVEN LINKED LIST                         ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Two chains, then join       Source : LeetCode 328
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Group all nodes at ODD positions (1st, 3rd, ...) first, then the
 *    nodes at EVEN positions. Keep the order inside each group.
 *    O(1) extra space.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        1 → 2 → 3 → 4 → 5   ──►   1 → 3 → 5 → 2 → 4
 *        pos 1   2   3   4   5
 *
 *  How to identify  (WHICH LINKED LIST TECHNIQUE?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "split into groups and join", "keep relative order"
 *  ✔ Idea    : walk once, building TWO chains by re-linking:
 *        odd chain : 1 → 3 → 5
 *        even chain: 2 → 4
 *    then attach the even chain after the last odd node.
 *    (Same idea: "partition list around x" — smaller chain + bigger
 *     chain, block 2.)
 *
 *  Pointer pictures
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        odd = 1, even = 2, evenHead = 2
 *
 *        odd->next = even->next (3);  odd = 3
 *        even->next = odd->next (4);  even = 4
 *        odd->next = even->next (5);  odd = 5
 *        even->next = odd->next (null); even = null → stop
 *
 *        odd chain : 1 → 3 → 5
 *        even chain: 2 → 4 → null
 *        join      : 5->next = evenHead
 *        result    : 1 → 3 → 5 → 2 → 4 → null  ✔
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME      SPACE
 *   ───────────────────────────────  ────────  ──────
 *   1. two chains, join  (best)      O(n)      O(1)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Two chains ->  odd and even pointers jump over each other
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

ListNode* oddEvenList(ListNode* head) {
    if (!head) return head;
    ListNode *odd = head, *even = head->next, *evenHead = even;
    while (even && even->next) {
        odd->next = even->next;
        odd = odd->next;
        even->next = odd->next;
        even = even->next;
    }
    odd->next = evenHead;                   // join
    return head;
}

int main() {

    for (ListNode* p = oddEvenList(build({1, 2, 3, 4, 5})); p; p = p->next)
        cout << p->val << " ";
    cout << endl;                           // 1 3 5 2 4
    for (ListNode* p = oddEvenList(build({2, 1, 3, 5, 6, 4, 7})); p;
         p = p->next)
        cout << p->val << " ";
    cout << endl;                           // 2 3 6 7 1 5 4

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Same pattern: partition list (LeetCode 86) ->  nodes < x first
│  ✔ Two dummy chains: "less" and "greater or equal", then join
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

ListNode* partition(ListNode* head, int x) {
    ListNode lessD(0), moreD(0);
    ListNode *less = &lessD, *more = &moreD;
    for (; head; head = head->next) {
        if (head->val < x) { less->next = head; less = head; }
        else { more->next = head; more = head; }
    }
    more->next = nullptr;                   // end the list (avoid cycle!)
    less->next = moreD.next;
    return lessD.next;
}

int main() {

    for (ListNode* p = partition(build({1, 4, 3, 2, 5, 2}), 3); p;
         p = p->next)
        cout << p->val << " ";
    cout << endl;                           // 1 2 2 4 3 5

    return 0;
}
