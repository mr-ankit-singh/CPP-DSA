/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                           13.  ADD TWO NUMBERS                            ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Dummy + carry               Source : LeetCode 2, 445
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Two non-negative numbers are stored as lists of digits in REVERSE
 *    order (ones digit first). Return their sum as a list, same format.
 *  ✔ LC 445 follow-up: digits in NORMAL order (most significant first)
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        l1: 2 → 4 → 3        (342)
 *        l2: 5 → 6 → 4        (465)
 *        sum: 7 → 0 → 8       (807)
 *
 *  How to identify  (WHICH LINKED LIST TECHNIQUE?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "numbers stored as lists", "add"
 *  ✔ Reverse order is a GIFT: the ones digits come first, exactly how
 *    we add by hand (right to left). Walk both lists together, add
 *    digit + digit + carry, write (sum % 10), carry = sum / 10.
 *  ✔ DUMMY + tail builds the answer; keep going while either list or
 *    the carry is left.
 *  ⚠ Don't convert to int / long long: numbers can have 100 digits
 *
 *  Addition step by step
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *         carry:   0    0    1
 *            l1:   2    4    3
 *          + l2:   5    6    4
 *        ───────────────────────
 *          sum :   7   10    8
 *         digit:   7    0    8         carry out: 0, 1, 0
 *
 *        dummy → 7 → 0 → 8   ✔
 *
 *        99 + 1:   9 → 9  +  1   →   0 → 0 → 1   (final carry = new node)
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME            SPACE
 *   ───────────────────────────────  ──────────────  ──────────
 *   1. convert to numbers (overflow) O(n)            breaks ✘
 *   2. digit by digit + carry        O(max(n, m))    O(1) extra
 *   3. LC 445: reverse, add, reverse O(n + m)        O(1) extra
 *      (or two stacks)
 */


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Digit by digit (BEST) ->  dummy + tail, loop while l1 || l2 || carry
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

ListNode* addTwoNumbers(ListNode* a, ListNode* b) {
    ListNode dummy(0), *tail = &dummy;
    int carry = 0;
    while (a || b || carry) {
        int sum = carry;
        if (a) { sum += a->val; a = a->next; }
        if (b) { sum += b->val; b = b->next; }
        tail->next = new ListNode(sum % 10);
        tail = tail->next;
        carry = sum / 10;
    }
    return dummy.next;
}

int main() {

    for (ListNode* p = addTwoNumbers(build({2, 4, 3}), build({5, 6, 4})); p;
         p = p->next)
        cout << p->val << " ";
    cout << endl;                           // 7 0 8

    for (ListNode* p = addTwoNumbers(build({9, 9}), build({1})); p;
         p = p->next)
        cout << p->val << " ";
    cout << endl;                           // 0 0 1

    return 0;
}


/*
┌── Approach 3 ─────────────────────────────────────────────────────────────┐
│  LC 445 (normal order) ->  two stacks of digits, build from the front
│
│        7 → 2 → 4 → 3  (7243)  +  5 → 6 → 4  (564)  =  7 → 8 → 0 → 7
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

    ListNode *a = build({7, 2, 4, 3}), *b = build({5, 6, 4});
    stack<int> s1, s2;
    for (; a; a = a->next) s1.push(a->val);
    for (; b; b = b->next) s2.push(b->val);

    ListNode* head = nullptr;
    int carry = 0;
    while (!s1.empty() || !s2.empty() || carry) {
        int sum = carry;
        if (!s1.empty()) { sum += s1.top(); s1.pop(); }
        if (!s2.empty()) { sum += s2.top(); s2.pop(); }
        ListNode* node = new ListNode(sum % 10);
        node->next = head;                  // insert at the FRONT
        head = node;
        carry = sum / 10;
    }
    for (ListNode* p = head; p; p = p->next) cout << p->val << " ";
    cout << endl;                           // 7 8 0 7

    return 0;
}
