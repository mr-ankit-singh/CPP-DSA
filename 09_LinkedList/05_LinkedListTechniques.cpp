/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                  LINKED LIST TECHNIQUES  —  THE 6 TOOLS                   ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  The toolbox (90% of questions use one or two of these)
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *   TOOL                 SOLVES                                FILES
 *   ───────────────────  ────────────────────────────────────  ──────────
 *   1. dummy node        head may change / build a new list    09,13,16,17
 *   2. reverse           reverse all / part / k-groups         07,20,22
 *   3. slow / fast       middle, cycle, palindrome             08,11,14
 *   4. gap of n          n-th from end, rotate                 10,15
 *   5. merge             two sorted lists, sort a list         09,18
 *   6. hash map          nodes seen / copy with random ptr     19,21
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  DUMMY NODE  —  never special-case the head again                    ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Put a fake node BEFORE the head. Now the real head also has a
 *    "previous node", so delete / insert at the front work like
 *    anywhere else. Answer = dummy.next
 *
 *        dummy → [1] → [2] → [3] → null
 *          ▲
 *          prev starts here
 *
 *        delete value 1 (the head!):  prev = dummy, prev->next = [2]
 *        dummy → [2] → [3] → null     → return dummy.next = [2] ✔
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  REVERSE  —  3 pointers: prev, cur, next                             ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        start:   prev = null   cur = 1
 *
 *        null    [1] → [2] → [3] → null
 *         ▲       ▲
 *        prev    cur
 *
 *        each step:  next = cur->next      (save the rest!)
 *                    cur->next = prev      (turn the arrow back)
 *                    prev = cur            (move prev)
 *                    cur = next            (move cur)
 *
 *        step 1:  null ← [1]    [2] → [3] → null
 *                        prev   cur
 *        step 2:  null ← [1] ← [2]    [3] → null
 *                               prev   cur
 *        step 3:  null ← [1] ← [2] ← [3]    null
 *                                     prev  cur  → stop, head = prev
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  SLOW / FAST  —  fast moves 2, slow moves 1                          ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        [1] → [2] → [3] → [4] → [5] → null
 *         s,f
 *               s     f
 *                     s           f
 *                     ▲ fast can't move 2 more → slow is the MIDDLE
 *
 *  ✔ Also: cycle detection (they meet), split a list in halves
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   4)  GAP OF n  —  move fast n steps first, then both together            ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        remove 2nd from end in [1] → [2] → [3] → [4] → [5]
 *
 *        fast moves 2:      s           f
 *                          [1] → [2] → [3] → [4] → [5] → null
 *        both move until fast is at the last node:
 *                                       s           f
 *                          [1] → [2] → [3] → [4] → [5]
 *        s->next (= 4) is the one to remove
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   5)  MERGE TWO SORTED LISTS  —  dummy + tail                             ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        A: 1 → 4 → 6       B: 2 → 3 → 7
 *        compare heads, attach the smaller to tail, move that list on
 *        result: dummy → 1 → 2 → 3 → 4 → 6 → 7
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   6)  HASH MAP OF NODES                                                   ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ unordered_map<Node*, ...> to remember nodes you've seen or the
 *    copy of each node (deep copy with random pointers, LRU cache)
 */


/*
┌── Tool 1 ─────────────────────────────────────────────────────────────────┐
│  Dummy node ->  remove all nodes with a value (head included)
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

void print(ListNode* h) {
    for (; h; h = h->next) cout << h->val << " ";
    cout << endl;
}

ListNode* removeAll(ListNode* head, int x) {
    ListNode dummy(0);
    dummy.next = head;
    ListNode* prev = &dummy;
    while (prev->next) {
        if (prev->next->val == x) {
            ListNode* del = prev->next;
            prev->next = del->next;
            delete del;
        } else prev = prev->next;
    }
    return dummy.next;
}

int main() {

    print(removeAll(build({6, 1, 6, 2, 6}), 6));    // 1 2
    print(removeAll(build({7, 7, 7}), 7));          // (empty line)

    return 0;
}


/*
┌── Tool 2 ─────────────────────────────────────────────────────────────────┐
│  Reverse ->  prev / cur / next, print the list after every step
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

void print(ListNode* h) {
    if (!h) cout << "null";
    for (; h; h = h->next) cout << h->val << " ";
}

int main() {

    ListNode *prev = nullptr, *cur = build({1, 2, 3});
    int step = 1;
    while (cur) {
        ListNode* nxt = cur->next;
        cur->next = prev;
        prev = cur;
        cur = nxt;
        cout << "step " << step++ << ": reversed part = ";
        print(prev);
        cout << " | rest = ";
        print(cur);
        cout << endl;
    }
    // step 1: reversed part = 1  | rest = 2 3
    // step 2: reversed part = 2 1  | rest = 3
    // step 3: reversed part = 3 2 1  | rest = null

    return 0;
}


/*
┌── Tool 3 ─────────────────────────────────────────────────────────────────┐
│  Slow / fast ->  middle of odd and even length lists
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

int middle(ListNode* h) {
    ListNode *slow = h, *fast = h;
    while (fast && fast->next) {
        slow = slow->next;
        fast = fast->next->next;
    }
    return slow->val;
}

int main() {

    cout << middle(build({1, 2, 3, 4, 5})) << endl;     // 3
    cout << middle(build({1, 2, 3, 4, 5, 6})) << endl;  // 4 (second middle)

    return 0;
}


/*
┌── Tool 4 ─────────────────────────────────────────────────────────────────┐
│  Gap of n ->  k-th node from the end in one pass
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

int kthFromEnd(ListNode* h, int k) {
    ListNode *fast = h, *slow = h;
    for (int i = 0; i < k; i++) fast = fast->next;      // gap of k
    while (fast) { slow = slow->next; fast = fast->next; }
    return slow->val;
}

int main() {

    ListNode* h = build({1, 2, 3, 4, 5});
    cout << kthFromEnd(h, 2) << " " << kthFromEnd(h, 5) << endl;   // 4 1

    return 0;
}


/*
┌── Tool 5 ─────────────────────────────────────────────────────────────────┐
│  Merge two sorted lists ->  dummy + tail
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

    ListNode *a = build({1, 4, 6}), *b = build({2, 3, 7});
    ListNode dummy(0), *tail = &dummy;
    while (a && b) {
        if (a->val <= b->val) { tail->next = a; a = a->next; }
        else { tail->next = b; b = b->next; }
        tail = tail->next;
    }
    tail->next = a ? a : b;
    for (ListNode* p = dummy.next; p; p = p->next) cout << p->val << " ";
    cout << endl;                           // 1 2 3 4 6 7

    return 0;
}


/*
┌── Tool 6 ─────────────────────────────────────────────────────────────────┐
│  Hash map of nodes ->  remove duplicates from an UNSORTED list
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <unordered_set>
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

    ListNode* head = build({3, 1, 3, 2, 1});
    unordered_set<int> seen = {head->val};
    for (ListNode* cur = head; cur->next; ) {
        if (seen.count(cur->next->val)) {
            ListNode* del = cur->next;
            cur->next = del->next;
            delete del;
        } else {
            seen.insert(cur->next->val);
            cur = cur->next;
        }
    }
    for (ListNode* p = head; p; p = p->next) cout << p->val << " ";
    cout << endl;                           // 3 1 2

    return 0;
}
