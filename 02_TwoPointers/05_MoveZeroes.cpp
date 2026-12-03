/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                             05.  MOVE ZEROES                              ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Read / write pointers       Source : LeetCode 283
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Move all 0s to the END, keep the order of the other numbers.
 *    In place.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        [0, 1, 0, 3, 12]   →   [1, 3, 12, 0, 0]
 *
 *  How to identify  (WHY TWO POINTERS?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "in place", "keep the relative order", "move / remove"
 *  ✔ Reason  : fast pointer READS every element; slow pointer is where
 *    the next non-zero must be WRITTEN. Swapping a[slow] and a[fast]
 *    pushes zeros back while keeping order.
 *
 *        fast  a[fast]  action                 array
 *        ────  ───────  ─────────────────────  ─────────────────
 *        0     0        skip                   [0, 1, 0, 3, 12]
 *        1     1        swap(0,1), slow=1      [1, 0, 0, 3, 12]
 *        2     0        skip
 *        3     3        swap(1,3), slow=2      [1, 3, 0, 0, 12]
 *        4     12       swap(2,4), slow=3      [1, 3, 12, 0, 0] ✔
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME      SPACE
 *   ───────────────────────────────  ────────  ──────
 *   1. copy non-zeros to new array   O(n)      O(n)
 *   2. write non-zeros, fill zeros   O(n)      O(1)
 *   3. swap version (one pass)       O(n)      O(1)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Extra array ->  copy non-zeros, then add zeros
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {

    vector<int> a = {0, 1, 0, 3, 12}, b;
    for (int x : a) if (x != 0) b.push_back(x);
    while (b.size() < a.size()) b.push_back(0);
    for (int x : b) cout << x << " ";       // 1 3 12 0 0
    cout << endl;

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Write then fill ->  a[slow++] = non-zero; then zeros from slow
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {

    vector<int> a = {0, 1, 0, 3, 12};
    int slow = 0;
    for (int x : a) if (x != 0) a[slow++] = x;
    while (slow < (int)a.size()) a[slow++] = 0;
    for (int x : a) cout << x << " ";       // 1 3 12 0 0
    cout << endl;

    return 0;
}


/*
┌── Approach 3 ─────────────────────────────────────────────────────────────┐
│  Swap (BEST) ->  one pass, fewer writes when there are few zeros
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

void moveZeroes(vector<int>& a) {
    int slow = 0;
    for (int fast = 0; fast < (int)a.size(); fast++)
        if (a[fast] != 0) swap(a[slow++], a[fast]);
}

int main() {

    vector<int> a = {0, 1, 0, 3, 12};
    moveZeroes(a);
    for (int x : a) cout << x << " ";       // 1 3 12 0 0
    cout << endl;

    return 0;
}
