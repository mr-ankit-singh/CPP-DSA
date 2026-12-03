/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                             14.  REORDER LIST                             ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Middle + reverse + merge    Source : LeetCode 143
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ L0 → L1 → ... → Ln   becomes   L0 → Ln → L1 → Ln-1 → L2 → ...
 *    In place (change links, not values).
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        1 → 2 → 3 → 4 → 5    ──►    1 → 5 → 2 → 4 → 3
 *        1 → 2 → 3 → 4        ──►    1 → 4 → 2 → 3
 *
 *  How to identify  (WHICH LINKED LIST TECHNIQUE?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "first, last, second, second-last ..." on a singly list
 *  ✔ We need nodes from the END in order → reverse the second half.
 *    Then weave the two halves together. Three tools in a row:
 *        1) slow / fast   → split in the middle
 *        2) reverse       → second half backwards
 *        3) merge         → alternate one node from each half
 *
 *  Pointer pictures  (1 → 2 → 3 → 4 → 5)
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *   step 1: split at the middle
 *        first : 1 → 2 → 3 → null
 *        second: 4 → 5 → null
 *
 *   step 2: reverse the second half
 *        second: 5 → 4 → null
 *
 *   step 3: weave (take one from each)
 *        1 → 5 → 2 → 4 → 3 → null   ✔
 *
 *        p1 = 1, p2 = 5:   1 → 5 → (2 ...)
 *        p1 = 2, p2 = 4:   2 → 4 → (3)
 *        p2 = null → done
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME      SPACE
 *   ───────────────────────────────  ────────  ──────
 *   1. nodes in a vector, 2 pointers O(n)      O(n)
 *   2. middle + reverse + merge      O(n)      O(1)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Vector of nodes ->  link v[l] → v[r] → v[l+1] ... from both ends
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
    vector<ListNode*> v;
    for (ListNode* p = head; p; p = p->next) v.push_back(p);
    int l = 0, r = v.size() - 1;
    while (l < r) {
        v[l]->next = v[r];
        l++;
        if (l == r) break;
        v[r]->next = v[l];
        r--;
    }
    v[l]->next = nullptr;                   // new last node
    for (ListNode* p = head; p; p = p->next) cout << p->val << " ";
    cout << endl;                           // 1 5 2 4 3

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Middle + reverse + merge (BEST) ->  O(1) extra space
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

void reorderList(ListNode* head) {
    if (!head || !head->next) return;
    ListNode *slow = head, *fast = head;            // 1) middle
    while (fast->next && fast->next->next) {
        slow = slow->next;
        fast = fast->next->next;
    }
    ListNode *prev = nullptr, *cur = slow->next;    // 2) reverse half 2
    slow->next = nullptr;
    while (cur) {
        ListNode* n = cur->next;
        cur->next = prev;
        prev = cur;
        cur = n;
    }
    ListNode *p1 = head, *p2 = prev;                // 3) weave
    while (p2) {
        ListNode *n1 = p1->next, *n2 = p2->next;
        p1->next = p2;
        p2->next = n1;
        p1 = n1;
        p2 = n2;
    }
}

int main() {

    for (auto v : {vector<int>{1, 2, 3, 4, 5}, vector<int>{1, 2, 3, 4}}) {
        ListNode* h = build(v);
        reorderList(h);
        for (ListNode* p = h; p; p = p->next) cout << p->val << " ";
        cout << endl;
    }
    // 1 5 2 4 3
    // 1 4 2 3

    return 0;
}
