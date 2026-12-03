/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                       01.  SORTING  —  INTRODUCTION                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Words you must know
 *  ────────────────────────────────────────────────────────────────────────────
 *   TERM          MEANING                              EXAMPLE
 *   ────────────  ───────────────────────────────────  ─────────────────
 *   in place      O(1) (or O(log n)) extra memory      quick, heap
 *   stable        equal keys keep their input order    merge, insertion
 *   comparison    only compares a < b                  merge, quick, heap
 *   adaptive      faster on nearly sorted input        insertion
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  STABILITY  —  why it matters                                        ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        sort people by age, they were already sorted by name:
 *
 *        input (by name)   stable sort by age    unstable may give
 *        ───────────────   ──────────────────    ─────────────────
 *        Amit  25          Ravi  22              Ravi  22
 *        Neha  30          Amit  25              Sara  25  ← names
 *        Ravi  22          Sara  25              Amit  25    swapped
 *        Sara  25          Neha  30              Neha  30
 *
 *        stable keeps Amit before Sara (both 25) → "sort by age, then
 *        by name" with two passes works only with a STABLE sort
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  THE BIG TABLE                                                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   ALGORITHM     BEST        AVERAGE     WORST       SPACE     STABLE
 *   ────────────  ──────────  ──────────  ──────────  ────────  ──────
 *   bubble        O(n)        O(n²)       O(n²)       O(1)      yes
 *   selection     O(n²)       O(n²)       O(n²)       O(1)      no
 *   insertion     O(n)        O(n²)       O(n²)       O(1)      yes
 *   merge         O(n log n)  O(n log n)  O(n log n)  O(n)      yes
 *   quick         O(n log n)  O(n log n)  O(n²)       O(log n)  no
 *   heap          O(n log n)  O(n log n)  O(n log n)  O(1)      no
 *   counting      O(n + k)    O(n + k)    O(n + k)    O(k)      yes
 *   radix         O(d(n+b))   O(d(n+b))   O(d(n+b))   O(n + b)  yes
 *   std::sort     introsort: quick + heap + insertion → O(n log n)
 *                 worst, not stable (use std::stable_sort if needed)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  WHY COMPARISON SORTS NEED O(n log n)                                ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        n items can be arranged in n! orders. Each comparison has 2
 *        outcomes → a decision tree. To tell all n! orders apart the
 *        tree needs n! leaves → height >= log₂(n!) ≈ n log₂ n.
 *
 *                     a<b?
 *                   /      \
 *                b<c?      a<c?          3 items → 3! = 6 leaves
 *               /   \      /   \         → at least 3 comparisons
 *            abc   a<c?  bac   b<c?        in the worst case
 *                  /  \        /  \
 *                acb  cab    bca  cba
 *
 *        → to beat n log n you must NOT just compare: use the values
 *          themselves as indexes (counting / radix / bucket, file 05)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   4)  WHICH ONE TO USE?                                                   ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        default                        → std::sort
 *        need equal items in order      → std::stable_sort (merge)
 *        small n (< 20) / nearly sorted → insertion sort
 *        values in a small range        → counting sort
 *        linked list                    → merge sort
 *        kth element only               → nth_element / quickselect
 */


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Stable vs unstable ->  std::stable_sort keeps the name order
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

int main() {

    vector<pair<string, int>> v = {{"Amit", 25}, {"Neha", 30},
                                   {"Ravi", 22}, {"Sara", 25}};
    stable_sort(v.begin(), v.end(),
                [](auto& a, auto& b) { return a.second < b.second; });
    for (auto& [name, age] : v) cout << name << " " << age << ", ";
    cout << endl;   // Ravi 22, Amit 25, Sara 25, Neha 30,

    return 0;
}
