/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                 SUBSETS  •  PERMUTATIONS  •  COMBINATIONS                 ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  The 3 classic "generate all" families
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *   FAMILY         ORDER MATTERS?   HOW MANY (n items)   TREE STYLE
 *   ─────────────  ───────────────  ───────────────────  ───────────────
 *   subsets        no               2^n                  pick / not-pick
 *   combinations   no (pick k)      C(n, k)              start index
 *   permutations   YES              n!                   used[] or swap
 *
 *        items {1, 2, 3}
 *        subsets      : {} {1} {2} {3} {1,2} {1,3} {2,3} {1,2,3}   (8)
 *        combos k=2   : {1,2} {1,3} {2,3}                           (3)
 *        permutations : 123 132 213 231 312 321                     (6)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  SUBSETS  —  PICK / NOT-PICK tree                                    ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ For each element: two branches — TAKE it or SKIP it
 *
 *                                 i=0  []
 *                      take 1 /              \ skip 1
 *                    i=1 [1]                   i=1 []
 *                take 2 /    \ skip       take 2 /    \ skip
 *            i=2 [1,2]   i=2 [1]          i=2 [2]    i=2 []
 *            /     \      /    \          /    \      /   \
 *      [1,2,3] [1,2] [1,3] [1]       [2,3]  [2]    [3]   []
 *
 *        depth = n, every leaf is one subset → 2^n leaves
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  SUBSETS  —  "FOR LOOP" style  (start index)                         ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Every node is an answer. From a node, try adding each element
 *    AFTER the last one used (start index → no repeats, no reorders)
 *
 *                       []
 *              /        |        \
 *            [1]       [2]       [3]
 *           /   \       |
 *       [1,2]  [1,3]  [2,3]
 *         |
 *      [1,2,3]
 *
 *        same 8 subsets, and this style handles DUPLICATES easily
 *        (skip a[i] == a[i-1] at the same level, after sorting)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  PERMUTATIONS  —  used[] tree                                        ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ At each level pick ANY element not used yet
 *
 *                            []
 *               /            |            \
 *             [1]           [2]           [3]
 *            /   \         /   \         /   \
 *        [1,2] [1,3]   [2,1] [2,3]   [3,1] [3,2]
 *          |     |       |     |       |     |
 *       [1,2,3][1,3,2][2,1,3][2,3,1][3,1,2][3,2,1]
 *
 *        level 1: 3 choices, level 2: 2, level 3: 1 → 3! = 6
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   4)  PERMUTATIONS  —  SWAP tree (no extra array)                         ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Fix position i by swapping each later element into it
 *
 *        i=0:  swap(0,0) [1 2 3]   swap(0,1) [2 1 3]   swap(0,2) [3 2 1]
 *        i=1:  then fix position 1 the same way, and so on
 *        always SWAP BACK after the call (that is the "undo")
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   5)  DUPLICATES  —  sort + skip at the same level                        ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        [1, 2, 2] subsets, for-loop style:
 *
 *                     []
 *              /       |       \
 *            [1]      [2]     [2] ✘ skip: same value at same level
 *           /   \      |
 *       [1,2] [1,2]✘  [2,2]
 *         |
 *      [1,2,2]
 *
 *        rule: if (i > start && a[i] == a[i-1]) continue;
 */


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Subsets (pick / not-pick) ->  2 calls per element
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

vector<int> a = {1, 2, 3}, cur;

void subsets(int i) {
    if (i == (int)a.size()) {
        cout << "[";
        for (int x : cur) cout << x;
        cout << "] ";
        return;
    }
    cur.push_back(a[i]);                    // take
    subsets(i + 1);
    cur.pop_back();                         // undo
    subsets(i + 1);                         // skip
}

int main() {

    subsets(0);
    cout << endl;       // [123] [12] [13] [1] [23] [2] [3] []

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Subsets (for-loop style) ->  every node is an answer
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

vector<int> a = {1, 2, 3}, cur;

void subsets(int start) {
    cout << "[";
    for (int x : cur) cout << x;
    cout << "] ";                           // every node = a subset
    for (int i = start; i < (int)a.size(); i++) {
        cur.push_back(a[i]);
        subsets(i + 1);
        cur.pop_back();
    }
}

int main() {

    subsets(0);
    cout << endl;       // [] [1] [12] [123] [13] [2] [23] [3]

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Subsets with bitmask (no recursion) ->  bit i = take element i
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {

    vector<int> a = {1, 2, 3};
    int n = a.size();
    for (int mask = 0; mask < (1 << n); mask++) {
        cout << "[";
        for (int i = 0; i < n; i++) if (mask >> i & 1) cout << a[i];
        cout << "] ";
    }
    cout << endl;       // [] [1] [2] [12] [3] [13] [23] [123]

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Combinations C(n, k) ->  start index, stop when size == k
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

vector<int> cur;

void combine(int start, int n, int k) {
    if ((int)cur.size() == k) {
        for (int x : cur) cout << x;
        cout << " ";
        return;
    }
    for (int i = start; i <= n; i++) {
        cur.push_back(i);
        combine(i + 1, n, k);
        cur.pop_back();
    }
}

int main() {

    combine(1, 4, 2);
    cout << endl;                           // 12 13 14 23 24 34

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Permutations (used[]) ->  pick any unused element at each level
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

vector<int> a = {1, 2, 3}, cur;
vector<bool> used(3, false);

void permute() {
    if (cur.size() == a.size()) {
        for (int x : cur) cout << x;
        cout << " ";
        return;
    }
    for (int i = 0; i < (int)a.size(); i++) {
        if (used[i]) continue;
        used[i] = true;  cur.push_back(a[i]);       // choose
        permute();                                  // explore
        used[i] = false; cur.pop_back();            // un-choose
    }
}

int main() {

    permute();
    cout << endl;                           // 123 132 213 231 312 321

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Permutations (swap) ->  fix position i, swap back after the call
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

void permute(vector<int>& a, int i) {
    if (i == (int)a.size()) {
        for (int x : a) cout << x;
        cout << " ";
        return;
    }
    for (int j = i; j < (int)a.size(); j++) {
        swap(a[i], a[j]);                   // put a[j] at position i
        permute(a, i + 1);
        swap(a[i], a[j]);                   // undo
    }
}

int main() {

    vector<int> a = {1, 2, 3};
    permute(a, 0);
    cout << endl;                           // 123 132 213 231 321 312

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Duplicates ->  sort + skip equal values at the same level
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

vector<int> a = {2, 1, 2}, cur;

void subsetsDup(int start) {
    cout << "[";
    for (int x : cur) cout << x;
    cout << "] ";
    for (int i = start; i < (int)a.size(); i++) {
        if (i > start && a[i] == a[i - 1]) continue;    // skip dup
        cur.push_back(a[i]);
        subsetsDup(i + 1);
        cur.pop_back();
    }
}

int main() {

    sort(a.begin(), a.end());               // 1 2 2
    subsetsDup(0);
    cout << endl;                           // [] [1] [12] [122] [2] [22]

    return 0;
}
