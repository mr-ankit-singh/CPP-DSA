/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                      08.  MIDDLE OF THE LINKED LIST                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Slow / fast                 Source : LeetCode 876
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Return the middle node. If there are two middles (even length),
 *    return the SECOND one.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        1 → 2 → [3] → 4 → 5           → 3
 *        1 → 2 → 3 → [4] → 5 → 6       → 4  (second middle)
 *
 *  How to identify  (WHICH LINKED LIST TECHNIQUE?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "middle", "half", "split into two halves"
 *  ✔ We don't know the length. Counting first = 2 passes. Instead:
 *    fast moves 2 steps while slow moves 1. When fast reaches the end,
 *    slow has walked HALF the distance → the middle.
 *
 *  Pointer pictures  (odd length)
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        [1] → [2] → [3] → [4] → [5] → null
 *        s f
 *              s     f                       after move 1
 *                    s           f           after move 2
 *        fast->next == null → stop → slow = [3] ✔
 *
 *  Pointer pictures  (even length)
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        [1] → [2] → [3] → [4] → [5] → [6] → null
 *        s f
 *              s     f
 *                    s           f
 *                          s                 f = null → stop
 *        slow = [4] (second middle) ✔
 *
 *  ✔ Want the FIRST middle instead? start fast at head->next
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME      SPACE
 *   ───────────────────────────────  ────────  ──────
 *   1. copy nodes into a vector      O(n)      O(n)
 *   2. count length, walk n/2        O(n)      O(1)   (2 passes)
 *   3. slow / fast  (best)           O(n)      O(1)   (1 pass)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Vector of nodes ->  answer = nodes[n / 2]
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

    vector<ListNode*> nodes;
    for (ListNode* p = build({1, 2, 3, 4, 5, 6}); p; p = p->next)
        nodes.push_back(p);
    cout << nodes[nodes.size() / 2]->val << endl;   // 4

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Count, then walk n/2 steps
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
    int n = 0;
    for (ListNode* p = head; p; p = p->next) n++;
    ListNode* mid = head;
    for (int i = 0; i < n / 2; i++) mid = mid->next;
    cout << mid->val << endl;               // 3

    return 0;
}


/*
┌── Approach 3 ─────────────────────────────────────────────────────────────┐
│  Slow / fast (BEST) ->  one pass, O(1) space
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

ListNode* middleNode(ListNode* head) {
    ListNode *slow = head, *fast = head;
    while (fast && fast->next) {
        slow = slow->next;
        fast = fast->next->next;
    }
    return slow;
}

int main() {

    cout << middleNode(build({1, 2, 3, 4, 5}))->val << " "
         << middleNode(build({1, 2, 3, 4, 5, 6}))->val << " "
         << middleNode(build({7}))->val << endl;    // 3 4 7

    return 0;
}
