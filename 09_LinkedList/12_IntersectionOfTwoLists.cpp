/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                   12.  INTERSECTION OF TWO LINKED LISTS                   ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Switch heads (equal walks)  Source : LeetCode 160
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Two lists may JOIN at some node and share the rest (same nodes in
 *    memory, not just equal values). Return that first shared node, or
 *    null.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        A:   a1 → a2 ─┐
 *                      ▼
 *                      c1 → c2 → c3 → null      ◄ shared part
 *                      ▲
 *        B:   b1 → b2 → b3 ─┘
 *
 *        answer = c1
 *
 *  How to identify  (WHICH LINKED LIST TECHNIQUE?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "two lists", "intersect / meet / merge point"
 *  ✔ Problem : the lists have different lengths before the join, so
 *    walking both from their heads they arrive at c1 at different
 *    times.
 *  ✔ Trick   : pointer pA walks A then B; pB walks B then A. Both walk
 *        len(A) + len(B) nodes in total, so they reach c1 at the SAME
 *        step. (If no intersection, both reach null together.)
 *
 *        a = A's own part (2), b = B's own part (3), c = shared (3)
 *
 *        pA:  a1 a2 c1 c2 c3 | b1 b2 b3 [c1]    2 + 3 + 3 = 8 steps
 *        pB:  b1 b2 b3 c1 c2 c3 | a1 a2 [c1]    3 + 3 + 2 = 8 steps
 *                                          ▲ meet at c1 ✔
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME        SPACE
 *   ───────────────────────────────  ──────────  ──────
 *   1. hash set of A's nodes         O(n + m)    O(n)
 *   2. length difference, align      O(n + m)    O(1)
 *   3. switch heads  (best)          O(n + m)    O(1)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Hash set ->  store A's node addresses, first B node found = answer
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <unordered_set>
using namespace std;

struct ListNode {
    int val;
    ListNode* next;
    ListNode(int v) : val(v), next(nullptr) {}
};

int main() {

    ListNode* c = new ListNode(8);
    c->next = new ListNode(4);
    ListNode* A = new ListNode(4); A->next = new ListNode(1); A->next->next = c;
    ListNode* B = new ListNode(5); B->next = new ListNode(6);
    B->next->next = new ListNode(1); B->next->next->next = c;

    unordered_set<ListNode*> seen;
    for (ListNode* p = A; p; p = p->next) seen.insert(p);
    for (ListNode* p = B; p; p = p->next)
        if (seen.count(p)) { cout << p->val << endl; break; }   // 8

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Align by length ->  move the longer list ahead by the difference
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
using namespace std;

struct ListNode {
    int val;
    ListNode* next;
    ListNode(int v) : val(v), next(nullptr) {}
};

int len(ListNode* h) { int n = 0; for (; h; h = h->next) n++; return n; }

ListNode* intersect(ListNode* a, ListNode* b) {
    int la = len(a), lb = len(b);
    while (la > lb) { a = a->next; la--; }
    while (lb > la) { b = b->next; lb--; }
    while (a != b) { a = a->next; b = b->next; }
    return a;
}

int main() {

    ListNode* c = new ListNode(8);
    c->next = new ListNode(4);
    ListNode* A = new ListNode(4); A->next = new ListNode(1); A->next->next = c;
    ListNode* B = new ListNode(5); B->next = new ListNode(6);
    B->next->next = new ListNode(1); B->next->next->next = c;
    cout << intersect(A, B)->val << endl;   // 8

    return 0;
}


/*
┌── Approach 3 ─────────────────────────────────────────────────────────────┐
│  Switch heads (BEST) ->  pA = pA ? pA->next : headB (and vice versa)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
using namespace std;

struct ListNode {
    int val;
    ListNode* next;
    ListNode(int v) : val(v), next(nullptr) {}
};

ListNode* getIntersection(ListNode* headA, ListNode* headB) {
    ListNode *pA = headA, *pB = headB;
    while (pA != pB) {
        pA = pA ? pA->next : headB;
        pB = pB ? pB->next : headA;
    }
    return pA;                              // the meeting node or null
}

int main() {

    ListNode* c = new ListNode(8);
    c->next = new ListNode(4);
    ListNode* A = new ListNode(4); A->next = new ListNode(1); A->next->next = c;
    ListNode* B = new ListNode(5); B->next = new ListNode(6);
    B->next->next = new ListNode(1); B->next->next->next = c;
    cout << getIntersection(A, B)->val << endl;     // 8

    ListNode* X = new ListNode(1);
    ListNode* Y = new ListNode(2);
    cout << (getIntersection(X, Y) == nullptr) << endl;     // 1

    return 0;
}
