/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                   08.  CHECK IF AN ARRAY IS A MAX-HEAP                    ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Heap basics                 Source : GFG "Does array
 *                                                  represent heap"
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Given an array, tell if it is a valid MAX-HEAP
 *    (every parent >= its children, using index formulas)
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        Input  : [90, 15, 10, 7, 12, 2]       Output : true
 *        Input  : [9, 15, 10, 7, 12, 11]       Output : false (9 < 15)
 *
 *                 90                       9   ◄── smaller than child
 *               /    \                   /   \
 *             15      10               15     10
 *            /  \    /                /  \   /
 *           7   12  2                7   12 11
 *
 *  How to identify  (WHY HEAP?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal : the question directly asks about the HEAP PROPERTY
 *  ✔ Reason : a heap is just an array + the rule parent >= child.
 *    So we only use the index formulas (left = 2i+1, right = 2i+2)
 *    to check that rule. No tree needs to be built.
 *  ✔ Key fact: only the parents (index 0 .. N/2-1) need checking,
 *    leaves have no children.
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME      SPACE
 *   ───────────────────────────────  ────────  ────────────────
 *   1. loop over all parents         O(N)      O(1)
 *   2. recursion from the root       O(N)      O(log N) stack
 *   3. STL is_heap()                 O(N)      O(1)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Loop over parents ->  check a[i] >= a[2i+1] and a[i] >= a[2i+2]
│  ✔ Time O(N), Space O(1)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

bool isMaxHeap(const vector<int>& a) {
    int n = a.size();
    for (int i = 0; i <= n / 2 - 1; i++) {
        int l = 2 * i + 1, r = 2 * i + 2;
        if (l < n && a[i] < a[l]) return false;
        if (r < n && a[i] < a[r]) return false;
    }
    return true;
}

int main() {

    cout << boolalpha;
    cout << isMaxHeap({90, 15, 10, 7, 12, 2}) << endl;   // true
    cout << isMaxHeap({9, 15, 10, 7, 12, 11}) << endl;   // false
    cout << isMaxHeap({}) << endl;                       // true
    cout << isMaxHeap({5, 5, 5}) << endl;                // true

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Recursion ->  node is OK if it is >= both children AND both
│                subtrees are OK
│  ✔ Time O(N), Space O(log N) for the recursion stack
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

bool check(const vector<int>& a, int i) {
    int n = a.size();
    int l = 2 * i + 1, r = 2 * i + 2;
    if (l >= n) return true;                // leaf
    if (a[i] < a[l]) return false;
    if (r < n && a[i] < a[r]) return false;
    return check(a, l) && (r >= n || check(a, r));
}

int main() {

    cout << boolalpha;
    cout << check({90, 15, 10, 7, 12, 2}, 0) << endl;    // true
    cout << check({9, 15, 10, 7, 12, 11}, 0) << endl;    // false

    return 0;
}


/*
┌── Approach 3 ─────────────────────────────────────────────────────────────┐
│  STL ->  is_heap(first, last);
│          is_heap(first, last, greater<int>());   // min-heap check
│  ✔ One line. Use it in real code.
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
#include <functional>
using namespace std;

int main() {

    vector<int> a = {90, 15, 10, 7, 12, 2};
    vector<int> b = {9, 15, 10, 7, 12, 11};
    vector<int> c = {1, 3, 2, 7, 4};

    cout << boolalpha;
    cout << is_heap(a.begin(), a.end()) << endl;                   // true
    cout << is_heap(b.begin(), b.end()) << endl;                   // false
    cout << is_heap(c.begin(), c.end(), greater<int>()) << endl;   // true

    return 0;
}
