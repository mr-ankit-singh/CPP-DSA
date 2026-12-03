/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                           19.  PANCAKE SORTING                            ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : bring the max to the top, flip it to the bottom  Source : LC 969
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ The only allowed move: flip(k) = reverse the first k elements.
 *    Sort the array (a permutation of 1..n) and return the list of k's
 *    used (at most 10 × n flips).
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        [3, 2, 4, 1]   → e.g. [3, 4, 2, 3, 2]   (any valid list)
 *
 *  How to identify  (WHY THIS GREEDY?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "sort using only operation X"
 *  ✔ Reason  : like selection sort, but a flip can only move things
 *    to the FRONT or from the front. For size = n down to 2:
 *        1. find the max of the first `size` items at index m
 *        2. flip(m + 1)  → the max comes to the FRONT
 *        3. flip(size)   → the max goes to position size - 1 (final)
 *    At most 2 flips per size → ≤ 2n flips.
 *
 *        [3 2 4 1]   size 4, max 4 at index 2
 *        flip(3) →   [4 2 3 1]    max to the front
 *        flip(4) →   [1 3 2 4]    max to the end ✔
 *        size 3, max 3 at index 1
 *        flip(2) →   [3 1 2 4]
 *        flip(3) →   [2 1 3 4]
 *        size 2, max 2 at index 0
 *        flip(1) →   (no change, skip it)
 *        flip(2) →   [1 2 3 4] ✔
 *
 *        stack of pancakes:   ▬▬▬       flip(k): a spatula goes under
 *                            ▬▬▬▬▬     the k-th pancake from the top
 *                           ▬▬▬▬▬▬▬    and turns that part over
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME      SPACE
 *   ───────────────────────────────  ────────  ──────
 *   1. max to front, then to place   O(n²)     O(n) output
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Greedy flips ->  for size n..2: flip max to front, flip to place
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

vector<int> pancakeSort(vector<int>& a) {
    vector<int> flips;
    for (int size = a.size(); size > 1; size--) {
        int m = max_element(a.begin(), a.begin() + size) - a.begin();
        if (m == size - 1) continue;        // already in place
        if (m > 0) {
            reverse(a.begin(), a.begin() + m + 1);
            flips.push_back(m + 1);
        }
        reverse(a.begin(), a.begin() + size);
        flips.push_back(size);
    }
    return flips;
}

int main() {

    vector<int> a = {3, 2, 4, 1};
    vector<int> f = pancakeSort(a);
    for (int k : f) cout << k << " ";
    cout << "| ";
    for (int x : a) cout << x << " ";
    cout << endl;                           // 3 4 2 3 2 | 1 2 3 4

    vector<int> b = {1, 2, 3};
    cout << pancakeSort(b).size() << endl;  // 0

    return 0;
}
