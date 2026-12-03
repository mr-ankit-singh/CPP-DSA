/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                 06.  REMOVE DUPLICATES FROM SORTED ARRAY                  ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Read / write pointers       Source : LeetCode 26, 80
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Sorted array. Remove duplicates IN PLACE so each value appears
 *    once. Return the new length k (first k elements = the answer).
 *  ✔ Follow-up (LC 80): each value may appear at most TWICE
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        [0, 0, 1, 1, 1, 2, 2, 3, 3, 4]  →  k = 5,  [0, 1, 2, 3, 4, ...]
 *
 *  How to identify  (WHY TWO POINTERS?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : SORTED + "in place" + "remove duplicates"
 *  ✔ Reason  : in a sorted array, duplicates are NEIGHBOURS. The write
 *    pointer k holds the end of the unique part; the read pointer
 *    copies a[i] only when it differs from the last written value.
 *
 *        i:      0  1  2  3  4  5  6  7  8  9
 *        a:      0  0  1  1  1  2  2  3  3  4
 *        write?  ✔  ✘  ✔  ✘  ✘  ✔  ✘  ✔  ✘  ✔
 *        result: [0, 1, 2, 3, 4]   k = 5
 *
 *  ✔ "At most twice": write a[i] if a[i] != a[k - 2]
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME      SPACE
 *   ───────────────────────────────  ────────  ──────
 *   1. set / copy unique values      O(n)      O(n)
 *   2. read / write pointers         O(n)      O(1)
 */


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Read / write (BEST) ->  write when a[i] != a[k-1]
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int removeDuplicates(vector<int>& a) {
    if (a.empty()) return 0;
    int k = 1;
    for (int i = 1; i < (int)a.size(); i++)
        if (a[i] != a[k - 1]) a[k++] = a[i];
    return k;
}

int main() {

    vector<int> a = {0, 0, 1, 1, 1, 2, 2, 3, 3, 4};
    int k = removeDuplicates(a);
    cout << "k = " << k << ": ";
    for (int i = 0; i < k; i++) cout << a[i] << " ";
    cout << endl;                           // k = 5: 0 1 2 3 4

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Follow-up: at most twice ->  write when a[i] != a[k-2]
│  ✔ Same idea works for "at most m times": compare with a[k-m]
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int removeDuplicatesTwice(vector<int>& a) {
    int k = 0;
    for (int x : a)
        if (k < 2 || x != a[k - 2]) a[k++] = x;
    return k;
}

int main() {

    vector<int> a = {1, 1, 1, 2, 2, 3};
    int k = removeDuplicatesTwice(a);
    cout << "k = " << k << ": ";
    for (int i = 0; i < k; i++) cout << a[i] << " ";
    cout << endl;                           // k = 5: 1 1 2 2 3

    return 0;
}
