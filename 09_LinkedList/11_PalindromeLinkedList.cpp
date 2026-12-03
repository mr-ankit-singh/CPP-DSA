/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                        11.  PALINDROME LINKED LIST                        ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Middle + reverse 2nd half   Source : LeetCode 234
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Does the list read the same forwards and backwards? Try O(n) time
 *    and O(1) extra space.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        1 → 2 → 2 → 1        → true
 *        1 → 2 → 3            → false
 *
 *  How to identify  (WHICH LINKED LIST TECHNIQUE?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "palindrome" on a SINGLY list (can't walk backwards)
 *  ✔ Easy way: copy values to a vector, two pointers → O(n) space
 *  ✔ O(1) way: combine THREE tools
 *        1) slow / fast → find the middle
 *        2) reverse the SECOND half
 *        3) walk both halves together and compare
 *        (4) reverse it back to restore the list — good manners)
 *
 *  Pointer pictures  (1 → 2 → 3 → 2 → 1)
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *   step 1: find the end of the first half (slow)
 *
 *        [1] → [2] → [3] → [2] → [1] → null
 *                     ▲ slow (middle)
 *
 *   step 2: reverse everything after slow
 *
 *        first half : [1] → [2] → [3]
 *        second half: [1] → [2] → null        (was 2 → 1)
 *
 *   step 3: compare node by node
 *
 *        p1: 1   2   (3)
 *        p2: 1   2            all equal → true ✔
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME      SPACE
 *   ───────────────────────────────  ────────  ──────
 *   1. copy to vector + 2 pointers   O(n)      O(n)
 *   2. recursion (compare from end)  O(n)      O(n) stack
 *   3. middle + reverse  (best)      O(n)      O(1)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Vector copy ->  compare v[i] with v[n-1-i]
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

bool isPal(ListNode* head) {
    vector<int> v;
    for (; head; head = head->next) v.push_back(head->val);
    for (int l = 0, r = v.size() - 1; l < r; l++, r--)
        if (v[l] != v[r]) return false;
    return true;
}

int main() {

    cout << boolalpha << isPal(build({1, 2, 2, 1})) << " "
         << isPal(build({1, 2, 3})) << endl;    // true false

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Recursion ->  a "front" pointer moves forward while the recursion
│                unwinds from the back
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

ListNode* front;

bool check(ListNode* back) {
    if (!back) return true;
    if (!check(back->next)) return false;   // go to the end first
    if (back->val != front->val) return false;
    front = front->next;                    // front moves forward
    return true;
}

int main() {

    ListNode* h = build({1, 2, 3, 2, 1});
    front = h;
    cout << boolalpha << check(h) << endl;  // true

    return 0;
}


/*
┌── Approach 3 ─────────────────────────────────────────────────────────────┐
│  Middle + reverse (BEST) ->  O(1) space, restore the list after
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
        ListNode* n = cur->next;
        cur->next = prev;
        prev = cur;
        cur = n;
    }
    return prev;
}

bool isPalindrome(ListNode* head) {
    if (!head || !head->next) return true;
    ListNode *slow = head, *fast = head;
    while (fast->next && fast->next->next) {    // slow = end of half 1
        slow = slow->next;
        fast = fast->next->next;
    }
    ListNode* second = reverse(slow->next);
    bool ok = true;
    for (ListNode *p = head, *q = second; q; p = p->next, q = q->next)
        if (p->val != q->val) { ok = false; break; }
    slow->next = reverse(second);           // restore
    return ok;
}

int main() {

    cout << boolalpha;
    cout << isPalindrome(build({1, 2, 2, 1})) << endl;      // true
    cout << isPalindrome(build({1, 2, 3, 2, 1})) << endl;   // true
    cout << isPalindrome(build({1, 2, 3})) << endl;         // false

    return 0;
}
