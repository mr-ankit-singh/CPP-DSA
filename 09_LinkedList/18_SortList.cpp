/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║               18.  SORT LIST  (merge sort on a linked list)               ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Split (slow/fast) + merge   Source : LeetCode 148
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Sort a linked list in O(n log n) time
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        4 → 2 → 1 → 3    ──►    1 → 2 → 3 → 4
 *
 *  How to identify  (WHICH LINKED LIST TECHNIQUE?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "sort a linked list", O(n log n)
 *  ✔ Why merge sort? Quick sort needs random access for pivots; heap
 *    sort needs indexes. Merge sort only needs:
 *        SPLIT in half   → slow / fast  (file 08)
 *        MERGE two sorted → dummy + tail (file 09)
 *    and merging lists needs NO extra array (just re-link nodes).
 *
 *  Recursion picture
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *                     4 → 2 → 1 → 3
 *                    /              \          split (slow / fast)
 *               4 → 2                1 → 3
 *              /     \              /     \
 *             4       2            1       3   single nodes = sorted
 *              \     /              \     /
 *               2 → 4                1 → 3     merge
 *                    \              /
 *                     1 → 2 → 3 → 4   ✔        merge
 *
 *  ✔ Split detail: use fast = head->next so that for 2 nodes the
 *    split is 1 + 1 (otherwise it may loop forever)
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME          SPACE
 *   ───────────────────────────────  ────────────  ─────────────
 *   1. copy values, std::sort, write O(n log n)    O(n)
 *   2. top-down merge sort           O(n log n)    O(log n) stack
 *   3. bottom-up merge sort          O(n log n)    O(1)
 *      (sizes 1, 2, 4 ... no recursion)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Copy + std::sort ->  quick to write, O(n) extra memory
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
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

    ListNode* head = build({4, 2, 1, 3});
    vector<int> v;
    for (ListNode* p = head; p; p = p->next) v.push_back(p->val);
    sort(v.begin(), v.end());
    int i = 0;
    for (ListNode* p = head; p; p = p->next) p->val = v[i++];
    for (ListNode* p = head; p; p = p->next) cout << p->val << " ";
    cout << endl;                           // 1 2 3 4

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Top-down merge sort ->  split with slow / fast, sort halves, merge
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

ListNode* merge(ListNode* a, ListNode* b) {
    ListNode dummy(0), *t = &dummy;
    while (a && b) {
        if (a->val <= b->val) { t->next = a; a = a->next; }
        else { t->next = b; b = b->next; }
        t = t->next;
    }
    t->next = a ? a : b;
    return dummy.next;
}

ListNode* sortList(ListNode* head) {
    if (!head || !head->next) return head;
    ListNode *slow = head, *fast = head->next;
    while (fast && fast->next) { slow = slow->next; fast = fast->next->next; }
    ListNode* second = slow->next;
    slow->next = nullptr;                   // cut into two halves
    return merge(sortList(head), sortList(second));
}

int main() {

    for (ListNode* p = sortList(build({4, 2, 1, 3})); p; p = p->next)
        cout << p->val << " ";
    cout << endl;                           // 1 2 3 4
    for (ListNode* p = sortList(build({-1, 5, 3, 4, 0})); p; p = p->next)
        cout << p->val << " ";
    cout << endl;                           // -1 0 3 4 5

    return 0;
}


/*
┌── Approach 3 ─────────────────────────────────────────────────────────────┐
│  Bottom-up merge sort ->  merge runs of size 1, 2, 4, ... in place
│
│        size 1:  [4][2][1][3]  → [2 4][1 3]
│        size 2:  [2 4][1 3]    → [1 2 3 4]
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

ListNode* cut(ListNode* head, int n) {      // cut after n nodes, return rest
    while (--n && head) head = head->next;
    if (!head) return nullptr;
    ListNode* rest = head->next;
    head->next = nullptr;
    return rest;
}

ListNode* mergeInto(ListNode* a, ListNode* b, ListNode* tail) {
    while (a && b) {
        if (a->val <= b->val) { tail->next = a; a = a->next; }
        else { tail->next = b; b = b->next; }
        tail = tail->next;
    }
    tail->next = a ? a : b;
    while (tail->next) tail = tail->next;
    return tail;                            // last node of the merged run
}

int main() {

    ListNode dummy(0);
    dummy.next = build({4, 2, 1, 3, 0});
    int n = 0;
    for (ListNode* p = dummy.next; p; p = p->next) n++;
    for (int size = 1; size < n; size *= 2) {
        ListNode *cur = dummy.next, *tail = &dummy;
        while (cur) {
            ListNode* left = cur;
            ListNode* right = cut(left, size);
            cur = cut(right, size);
            tail = mergeInto(left, right, tail);
        }
    }
    for (ListNode* p = dummy.next; p; p = p->next) cout << p->val << " ";
    cout << endl;                           // 0 1 2 3 4

    return 0;
}
