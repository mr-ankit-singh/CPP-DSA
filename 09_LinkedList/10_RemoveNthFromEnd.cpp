/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                  10.  REMOVE N-TH NODE FROM END OF LIST                   ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Dummy + gap of n            Source : LeetCode 19
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Remove the n-th node from the END and return the head. Try one
 *    pass.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        1 → 2 → 3 → [4] → 5,  n = 2    →   1 → 2 → 3 → 5
 *                     ▲ 2nd from end
 *
 *  How to identify  (WHICH LINKED LIST TECHNIQUE?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "n-th from the end", "one pass"
 *  ✔ Idea    : keep two pointers exactly n+1 nodes apart. When the
 *    front one falls off the end, the back one is right BEFORE the node
 *    to delete.
 *  ✔ Dummy: if we must remove the HEAD (n = length), we still need a
 *    node before it → start both pointers at a dummy.
 *
 *  Pointer pictures  (n = 2)
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        dummy → 1 → 2 → 3 → 4 → 5 → null
 *        s,f
 *
 *        move fast n+1 = 3 times:
 *        dummy → 1 → 2 → 3 → 4 → 5 → null
 *        s               f
 *
 *        move both until fast == null:
 *        dummy → 1 → 2 → 3 → 4 → 5 → null
 *                        s               f
 *
 *        s->next (= 4) is the target:  s->next = s->next->next
 *        dummy → 1 → 2 → 3 ──────► 5 → null  ✔
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME      SPACE
 *   ───────────────────────────────  ────────  ──────
 *   1. count length, delete L-n      O(n)      O(1)   (2 passes)
 *   2. dummy + gap  (best)           O(n)      O(1)   (1 pass)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Two passes ->  count L, then stop at node L-n (dummy at index 0)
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

ListNode* removeNth(ListNode* head, int n) {
    int L = 0;
    for (ListNode* p = head; p; p = p->next) L++;
    ListNode dummy(0);
    dummy.next = head;
    ListNode* prev = &dummy;
    for (int i = 0; i < L - n; i++) prev = prev->next;
    ListNode* del = prev->next;
    prev->next = del->next;
    delete del;
    return dummy.next;
}

int main() {

    for (ListNode* p = removeNth(build({1, 2, 3, 4, 5}), 2); p; p = p->next)
        cout << p->val << " ";
    cout << endl;                           // 1 2 3 5

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Dummy + gap (BEST) ->  fast goes n+1 ahead, then both move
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

ListNode* removeNth(ListNode* head, int n) {
    ListNode dummy(0);
    dummy.next = head;
    ListNode *slow = &dummy, *fast = &dummy;
    for (int i = 0; i <= n; i++) fast = fast->next;     // gap of n+1
    while (fast) { slow = slow->next; fast = fast->next; }
    ListNode* del = slow->next;
    slow->next = del->next;
    delete del;
    return dummy.next;
}

void print(ListNode* h) {
    if (!h) cout << "(empty)";
    for (; h; h = h->next) cout << h->val << " ";
    cout << endl;
}

int main() {

    print(removeNth(build({1, 2, 3, 4, 5}), 2));    // 1 2 3 5
    print(removeNth(build({1, 2}), 2));             // 2   (head removed)
    print(removeNth(build({1}), 1));                // (empty)

    return 0;
}
