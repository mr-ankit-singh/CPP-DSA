/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                     22.  MERGE K SORTED LINKED LISTS                      ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : K-way merge                 Source : LeetCode 23
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Given k sorted linked lists, merge them into one sorted list
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        Input  : [1→4→5,  1→3→4,  2→6]
 *        Output : 1→1→2→3→4→4→5→6
 *
 *  How to identify  (WHY HEAP?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal : "merge k sorted lists"
 *  ✔ Reason : same as file 21. The next node of the answer is the smallest
 *    of the k current heads. Pop it, attach it, push its ->next.
 *    Min of k items again and again → MIN-heap of node pointers.
 *  ✔ Which heap? smallest next → MIN-heap, comparator on node->val
 *  ⚠ priority_queue of pointers needs a CUSTOM comparator, otherwise
 *    it compares memory addresses!
 *
 *  Approaches  (N = total nodes, k = lists)
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME              SPACE
 *   ───────────────────────────────  ────────────────  ──────
 *   1. collect values, sort, rebuild O(N log N)        O(N)
 *   2. min-heap of k heads  (best)   O(N log k)        O(k)
 *   3. divide & conquer pair merge   O(N log k)        O(log k)
 *
 *  Picture of approach 2
 *  ────────────────────────────────────────────────────────────────────────────
 *     heap: [1(a), 1(b), 2(c)]
 *     pop 1(a) → attach → push 4(a)       dummy → 1
 *     pop 1(b) → attach → push 3(b)       dummy → 1 → 1
 *     pop 2(c) → attach → push 6(c)       dummy → 1 → 1 → 2
 *     ... until heap is empty
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Brute force ->  copy all values, sort, build a new list
│  ✔ Time O(N log N), Space O(N)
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

ListNode* mergeK(vector<ListNode*>& lists) {
    vector<int> vals;
    for (ListNode* h : lists)
        for (; h; h = h->next) vals.push_back(h->val);
    sort(vals.begin(), vals.end());
    return build(vals);
}

int main() {

    vector<ListNode*> lists = {build({1, 4, 5}), build({1, 3, 4}),
                               build({2, 6})};
    for (ListNode* p = mergeK(lists); p; p = p->next)
        cout << p->val << " ";              // 1 1 2 3 4 4 5 6
    cout << endl;

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Min-heap of k heads (BEST) ->  priority_queue<ListNode*, ..., Cmp>
│  ✔ Time O(N log k), Space O(k). Reuses the same nodes (no new).
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <queue>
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

struct Cmp {
    bool operator()(ListNode* a, ListNode* b) const {
        return a->val > b->val;             // smaller val on top
    }
};

ListNode* mergeK(vector<ListNode*>& lists) {
    priority_queue<ListNode*, vector<ListNode*>, Cmp> pq;
    for (ListNode* h : lists) if (h) pq.push(h);

    ListNode dummy(0), *tail = &dummy;
    while (!pq.empty()) {
        ListNode* node = pq.top();
        pq.pop();
        tail->next = node;
        tail = node;
        if (node->next) pq.push(node->next);
    }
    return dummy.next;
}

int main() {

    vector<ListNode*> lists = {build({1, 4, 5}), build({1, 3, 4}),
                               build({2, 6})};
    for (ListNode* p = mergeK(lists); p; p = p->next)
        cout << p->val << " ";              // 1 1 2 3 4 4 5 6
    cout << endl;

    vector<ListNode*> none = {nullptr, nullptr};
    cout << (mergeK(none) == nullptr) << endl;      // 1

    return 0;
}


/*
┌── Approach 3 ─────────────────────────────────────────────────────────────┐
│  Divide & conquer (no heap) ->  merge lists in pairs, like merge sort
│  ✔ Time O(N log k), Space O(log k) recursion. Same speed as heap.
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

ListNode* merge2(ListNode* a, ListNode* b) {
    ListNode dummy(0), *t = &dummy;
    while (a && b) {
        if (a->val <= b->val) { t->next = a; a = a->next; }
        else { t->next = b; b = b->next; }
        t = t->next;
    }
    t->next = a ? a : b;
    return dummy.next;
}

ListNode* mergeRange(vector<ListNode*>& L, int lo, int hi) {
    if (lo > hi) return nullptr;
    if (lo == hi) return L[lo];
    int mid = (lo + hi) / 2;
    return merge2(mergeRange(L, lo, mid), mergeRange(L, mid + 1, hi));
}

int main() {

    vector<ListNode*> lists = {build({1, 4, 5}), build({1, 3, 4}),
                               build({2, 6})};
    for (ListNode* p = mergeRange(lists, 0, 2); p; p = p->next)
        cout << p->val << " ";              // 1 1 2 3 4 4 5 6
    cout << endl;

    return 0;
}
