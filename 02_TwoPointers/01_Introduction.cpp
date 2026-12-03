/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                       TWO POINTERS  —  INTRODUCTION                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  What is it?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Use TWO indexes that move through the data in a smart way,
 *    instead of checking every pair with two nested loops
 *  ✔ Turns many O(n²) brute forces into O(n)
 *  ✔ Works because the data has some ORDER (sorted array, or a rule
 *    that tells us which pointer can safely move)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  KIND 1 — OPPOSITE ENDS                                              ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ l = 0, r = n-1. Look at a[l] and a[r]; decide which one to move.
 *    Stop when they meet.
 *
 *        pair with sum 10 in sorted [1, 3, 4, 6, 8, 11]
 *
 *        l   r    a[l] + a[r]    action
 *        ─   ─    ───────────    ───────────────────────────────
 *        0   5    1 + 11 = 12    too big   → r--  (need smaller)
 *        0   4    1 + 8  = 9     too small → l++  (need bigger)
 *        1   4    3 + 8  = 11    too big   → r--
 *        1   3    3 + 6  = 9     too small → l++
 *        2   3    4 + 6  = 10    FOUND ✔
 *
 *  ✔ WHY is it safe to throw away a[r] when the sum is too big?
 *    a[l] is the SMALLEST still possible partner for a[r]. If even
 *    a[l] + a[r] is too big, every other pair with a[r] is bigger →
 *    a[r] can never be in the answer. Same idea for a[l].
 *
 *        [ 1   3   4   6   8  11 ]
 *          l                  r     1 + 11 too big →  11 is useless
 *                                   (1 was its best chance)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  KIND 2 — SAME DIRECTION (read / write)                              ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ "fast" (read) scans every element; "slow" (write) marks where
 *    the next KEPT element goes. Used to filter an array IN PLACE.
 *
 *        remove zeros from [0, 1, 0, 3, 12] (keep order)
 *
 *        fast   a[fast]   keep?   write at slow   array after
 *        ────   ───────   ─────   ─────────────   ─────────────────
 *         0        0       no          -          [0, 1, 0, 3, 12]
 *         1        1       yes     a[0] = 1       [1, 1, 0, 3, 12]
 *         2        0       no          -
 *         3        3       yes     a[1] = 3       [1, 3, 0, 3, 12]
 *         4       12       yes     a[2] = 12      [1, 3, 12, 3, 12]
 *        then fill a[3..] with 0                  [1, 3, 12, 0, 0]
 *
 *  ✔ Slow / fast at DIFFERENT SPEEDS (Floyd): fast moves 2, slow 1.
 *    If there is a cycle they meet; else fast reaches the end.
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  KIND 3 — TWO ARRAYS                                                 ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ One pointer per array, move the one with the smaller value
 *    (this is the "merge" step of merge sort)
 *
 *        A: [1, 4, 7]   B: [2, 3, 9]    → merged [1, 2, 3, 4, 7, 9]
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   4)  WHEN TO USE / WHEN NOT                                              ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   USE TWO POINTERS WHEN                  DON'T, USE INSTEAD
 *   ─────────────────────────────────────  ───────────────────────────
 *   array is SORTED + pair / triplet       unsorted + need indexes
 *                                          → hash map (01_Array/07)
 *   compare from both ends (palindrome)    need ALL pairs listed
 *                                          → O(n²) anyway
 *   in-place filter / partition            subarray sum with negatives
 *                                          → prefix sum + hash map
 *   merge two sorted lists                 window with a condition
 *                                          → sliding window (a cousin)
 *   cycle in a linked list / sequence
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   5)  COMPLEXITY                                                          ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Each pointer moves at most n times → O(n) time, O(1) space
 *  ✔ If you sort first → O(n log n) total
 *  ✔ k-Sum: fix (k-2) elements with loops + two pointers → O(n^(k-1))
 */


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Opposite ends ->  pair with sum 10 in a sorted array
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {

    vector<int> a = {1, 3, 4, 6, 8, 11};
    int target = 10, l = 0, r = a.size() - 1;
    while (l < r) {
        int s = a[l] + a[r];
        if (s == target) { cout << a[l] << " + " << a[r] << endl; break; }
        if (s < target) l++;
        else r--;
    }
    // 4 + 6

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Opposite ends ->  reverse an array in place
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {

    vector<int> a = {1, 2, 3, 4, 5};
    int l = 0, r = a.size() - 1;
    while (l < r) swap(a[l++], a[r--]);
    for (int x : a) cout << x << " ";       // 5 4 3 2 1
    cout << endl;

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Same direction (read / write) ->  keep only even numbers in place
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {

    vector<int> a = {3, 8, 5, 2, 6, 7};
    int slow = 0;
    for (int fast = 0; fast < (int)a.size(); fast++)
        if (a[fast] % 2 == 0) a[slow++] = a[fast];
    a.resize(slow);
    for (int x : a) cout << x << " ";       // 8 2 6
    cout << endl;

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Two arrays ->  merge two sorted arrays
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {

    vector<int> A = {1, 4, 7}, B = {2, 3, 9}, C;
    int i = 0, j = 0;
    while (i < (int)A.size() && j < (int)B.size())
        C.push_back(A[i] <= B[j] ? A[i++] : B[j++]);
    while (i < (int)A.size()) C.push_back(A[i++]);
    while (j < (int)B.size()) C.push_back(B[j++]);
    for (int x : C) cout << x << " ";       // 1 2 3 4 7 9
    cout << endl;

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Brute force vs two pointers ->  count steps on n = 10000
│  ✔ Shows why two pointers matters
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {

    int n = 10000;
    vector<int> a(n);
    for (int i = 0; i < n; i++) a[i] = i;   // sorted 0..n-1
    int target = 2 * n - 3;                 // only (n-2) + (n-1)

    long long brute = 0;
    bool found = false;
    for (int i = 0; i < n && !found; i++)
        for (int j = i + 1; j < n && !found; j++) {
            brute++;
            if (a[i] + a[j] == target) found = true;
        }
    long long tp = 0;
    for (int l = 0, r = n - 1; l < r; ) {
        tp++;
        int s = a[l] + a[r];
        if (s == target) break;
        if (s < target) l++; else r--;
    }
    cout << "brute steps: " << brute << endl;   // brute steps: 49995000
    cout << "two ptr steps: " << tp << endl;    // two ptr steps: 9999

    return 0;
}
