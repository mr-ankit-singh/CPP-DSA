/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                          ARRAY  —  INTRODUCTION                           ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  What is an Array?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ A collection of elements of the SAME type stored in ONE
 *    continuous block of memory
 *  ✔ Each element has an INDEX (0, 1, 2, ...). Any element can be
 *    reached in O(1) using its index.
 *  ✔ In C++: raw array int a[5], std::array<int,5>, std::vector<int>
 *    (vector = array that can grow; use it 95% of the time)
 *
 *  Memory picture
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        int a[5] = {10, 20, 30, 40, 50};
 *
 *        index :    0      1      2      3      4
 *                ┌──────┬──────┬──────┬──────┬──────┐
 *        value : │  10  │  20  │  30  │  40  │  50  │
 *                └──────┴──────┴──────┴──────┴──────┘
 *        address: 1000   1004   1008   1012   1016     (int = 4 bytes)
 *
 *        address of a[i] = base + i × sizeof(int)
 *        a[3] → 1000 + 3 × 4 = 1012   → ONE calculation → O(1)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  TERMS                                                               ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   TERM          MEANING                                 EXAMPLE
 *   ────────────  ──────────────────────────────────────  ──────────────
 *   index         position, starts at 0                   a[0] = 10
 *   size / n      number of elements                      5
 *   subarray      CONTINUOUS part                         [20,30,40]
 *   subsequence   any elements, order kept, gaps OK       [10,30,50]
 *   subset        any elements, order not important       {50,10}
 *   prefix        starts at index 0                       [10,20]
 *   suffix        ends at the last index                  [40,50]
 *   in-place      change the array itself, O(1) extra     reverse(a)
 *
 *  ✔ Number of subarrays of size n = n(n+1)/2   → O(n²)
 *  ✔ Number of subsequences       = 2^n         → O(2^n)
 *
 *        subarray vs subsequence of [1, 2, 3]:
 *
 *        subarrays    : [1] [2] [3] [1,2] [2,3] [1,2,3]          (6)
 *        subsequences : [] [1] [2] [3] [1,2] [1,3] [2,3] [1,2,3] (8)
 *                                          ▲ [1,3] is NOT a subarray
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  OPERATIONS + TIME                                                   ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   OPERATION                    UNSORTED     SORTED       NOTE
 *   ───────────────────────────  ───────────  ───────────  ─────────────
 *   access a[i]                  O(1)         O(1)         the big power
 *   search a value               O(n)         O(log n)     binary search
 *   insert at end (vector)       O(1) avg     O(n)         push_back
 *   insert / delete in middle    O(n)         O(n)         shift elements
 *   find min / max               O(n)         O(1)         a[0], a[n-1]
 *
 *        insert 25 at index 2  → everything after moves right:
 *
 *        [10, 20, 30, 40, 50]
 *                 ↓   ↘   ↘   ↘
 *        [10, 20, 25, 30, 40, 50]          → O(n)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  WHY USE AN ARRAY?                                                   ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ O(1) random access by index
 *  ✔ Very CACHE FRIENDLY (elements are next to each other) → fastest
 *    structure in real life for scanning
 *  ✔ Least memory overhead (no pointers)
 *  ✔ Base of many other structures: heap, hash table, stack, queue,
 *    matrix, string
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   4)  WHERE TO USE  /  WHERE NOT                                          ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   USE AN ARRAY WHEN                     DON'T, USE INSTEAD
 *   ────────────────────────────────────  ──────────────────────────────
 *   size known / mostly appending         many inserts in the middle
 *                                         → list / deque
 *   need index access                     need lookup by key → hash map
 *   scanning data, sorting, DP tables     need sorted + fast insert
 *                                         → set (balanced BST)
 *   images, matrices, grids, buffers      need min/max repeatedly → heap
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   5)  RAW ARRAY vs std::array vs std::vector                              ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   FEATURE            int a[5]        array<int,5>     vector<int>
 *   ─────────────────  ──────────────  ───────────────  ───────────────
 *   size               fixed           fixed            grows
 *   knows its size     no              .size()          .size()
 *   bounds check       no              .at()            .at()
 *   pass to function   decays to ptr   by value / ref   by value / ref
 *   use it for         old C code      fixed small      DEFAULT choice
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   6)  COMMON INTERVIEW CONSTRAINTS → WHAT THEY MEAN                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   n UP TO      ALLOWED TIME         TYPICAL TECHNIQUE
 *   ───────────  ───────────────────  ──────────────────────────────────
 *   10           O(n!) / O(2^n)       brute force, backtracking
 *   1000         O(n²)                double loop, simple DP
 *   10^5         O(n log n)           sort, binary search, heap
 *   10^6 - 10^7  O(n)                 hashing, two pointers, prefix sum,
 *                                     sliding window, Kadane
 */


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Array basics ->  index access, size, address of elements
│  ✔ Elements are 4 bytes apart for int
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
using namespace std;

int main() {

    int a[5] = {10, 20, 30, 40, 50};
    int n = sizeof(a) / sizeof(a[0]);

    cout << "size = " << n << endl;                 // size = 5
    cout << "a[3] = " << a[3] << endl;              // a[3] = 40
    cout << "gap between a[1] and a[0] = "
         << (char*)&a[1] - (char*)&a[0] << " bytes" << endl;
    // gap between a[1] and a[0] = 4 bytes

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Subarrays vs subsequences ->  print all of them for [1, 2, 3]
│  ✔ subarrays: two loops (start, end)
│  ✔ subsequences: bitmask (each element in or out)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {

    vector<int> a = {1, 2, 3};
    int n = a.size();

    cout << "subarrays: ";
    for (int i = 0; i < n; i++)
        for (int j = i; j < n; j++) {
            cout << "[";
            for (int k = i; k <= j; k++) cout << a[k];
            cout << "] ";
        }
    cout << endl;           // subarrays: [1] [12] [123] [2] [23] [3]

    cout << "subsequences: ";
    for (int mask = 0; mask < (1 << n); mask++) {
        cout << "[";
        for (int k = 0; k < n; k++)
            if (mask & (1 << k)) cout << a[k];
        cout << "] ";
    }
    cout << endl;   // subsequences: [] [1] [2] [12] [3] [13] [23] [123]

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Insert / delete in the middle ->  shifting costs O(n)
│  ✔ vector::insert / erase do the shifting for you
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {

    vector<int> v = {10, 20, 30, 40, 50};

    v.insert(v.begin() + 2, 25);            // shift right
    for (int x : v) cout << x << " ";       // 10 20 25 30 40 50
    cout << endl;

    v.erase(v.begin() + 1);                 // shift left
    for (int x : v) cout << x << " ";       // 10 25 30 40 50
    cout << endl;

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  2D array (matrix) ->  rows × cols, stored row by row in memory
│  ✔ vector<vector<int>> is the easy C++ way
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {

    //  memory (row-major):  [1 2 3][4 5 6]
    vector<vector<int>> m = {{1, 2, 3}, {4, 5, 6}};
    int R = m.size(), C = m[0].size();

    for (int r = 0; r < R; r++) {
        for (int c = 0; c < C; c++) cout << m[r][c] << " ";
        cout << endl;
    }
    // 1 2 3
    // 4 5 6
    cout << "m[1][2] = " << m[1][2] << endl;    // m[1][2] = 6

    return 0;
}
