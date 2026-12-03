/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                 HOW TO IDENTIFY THE LINKED LIST TECHNIQUE                 ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Ask these 5 questions
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Q1. Can the HEAD change (delete first node, build a new list,
 *        merge)?                                   → DUMMY node
 *  ✔ Q2. Does the question say "reverse", "backwards", "from the end
 *        compare with the start"?                  → REVERSE
 *  ✔ Q3. Do I need the MIDDLE, half of the list, or a cycle?
 *                                                  → SLOW / FAST
 *  ✔ Q4. Do I need the n-th node FROM THE END in one pass?
 *                                                  → GAP of n
 *  ✔ Q5. Do I need to remember nodes / map old → new?
 *                                                  → HASH MAP
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  KEYWORD → TECHNIQUE TABLE                                           ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   KEYWORD IN THE QUESTION            TECHNIQUE                FILE
 *   ─────────────────────────────────  ───────────────────────  ──────
 *   reverse the list                   prev / cur / next        07
 *   middle node                        slow / fast              08
 *   merge two sorted lists             dummy + tail             09
 *   remove n-th from end               dummy + gap of n         10
 *   palindrome list (O(1) space)       middle + reverse half    11
 *   where two lists meet               switch heads             12
 *   add numbers stored as lists        dummy + carry            13
 *   L0 → Ln → L1 → Ln-1 ...            middle + reverse + merge 14
 *   rotate right by k                  ring + cut               15
 *   group odd / even positions         two chains               16
 *   remove duplicates (sorted)         skip equal next          17
 *   sort a list in O(n log n)          merge sort (split + merge) 18
 *   copy list with random pointers     hash map / interleave    19
 *   reverse in groups of k             reverse + reconnect      20
 *   O(1) get / put cache               hash map + doubly list   21
 *   swap every two nodes               k-group with k = 2       22
 *   cycle / cycle start                Floyd (02_TwoPointers/12)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  THE GOLDEN RULES  (draw these on paper every time)                  ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ RULE 1  Before changing cur->next, SAVE it:  next = cur->next
 *  ✔ RULE 2  Check for null BEFORE using ->      while (fast && fast->next)
 *  ✔ RULE 3  If the head can change, use a DUMMY and return dummy.next
 *  ✔ RULE 4  After building a list, the last node's next MUST be null
 *            (or you create a cycle by mistake)
 *  ✔ RULE 5  Test on: empty list, 1 node, 2 nodes, odd / even length
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  COMPLEXITY                                                          ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Almost every linked list solution is O(n) time, O(1) extra space
 *    (that is usually what the interviewer wants)
 *  ✔ Using a vector copy of the values = O(n) space → OK as a first
 *    brute force, then improve to in-place pointer changes
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   4)  TEMPLATES  (below)                                                  ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 */


/*
┌── Template ───────────────────────────────────────────────────────────────┐
│  Dummy + prev ->  delete / insert anywhere, head included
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

    ListNode dummy(0);
    dummy.next = build({1, 2, 3});
    ListNode* prev = &dummy;                // insert 0 at the front
    ListNode* node = new ListNode(0);
    node->next = prev->next;
    prev->next = node;
    for (ListNode* p = dummy.next; p; p = p->next) cout << p->val << " ";
    cout << endl;                           // 0 1 2 3

    return 0;
}


/*
┌── Template ───────────────────────────────────────────────────────────────┐
│  Reverse ->  while (cur) { next; flip; move prev; move cur }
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

ListNode* reverse(ListNode* cur) {
    ListNode* prev = nullptr;
    while (cur) {
        ListNode* nxt = cur->next;
        cur->next = prev;
        prev = cur;
        cur = nxt;
    }
    return prev;
}

int main() {

    for (ListNode* p = reverse(build({1, 2, 3, 4})); p; p = p->next)
        cout << p->val << " ";
    cout << endl;                           // 4 3 2 1

    return 0;
}


/*
┌── Template ───────────────────────────────────────────────────────────────┐
│  Slow / fast -> split a list into two halves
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
    ListNode *slow = head, *fast = head->next;      // slow = end of half 1
    while (fast && fast->next) { slow = slow->next; fast = fast->next->next; }
    ListNode* second = slow->next;
    slow->next = nullptr;                           // cut
    for (ListNode* p = head; p; p = p->next) cout << p->val << " ";
    cout << "| ";
    for (ListNode* p = second; p; p = p->next) cout << p->val << " ";
    cout << endl;                                   // 1 2 3 | 4 5

    return 0;
}
