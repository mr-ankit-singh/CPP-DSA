/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                       14.  SORT ARRAY BY PARITY II                        ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : two pointers on even / odd indexes  Source : LC 922
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Half the numbers are even, half odd. Rearrange so that every
 *    EVEN index holds an even number and every ODD index an odd one.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        [4, 2, 5, 7]   → [4, 5, 2, 7]   (any valid answer is fine)
 *
 *  How to identify  (WHY TWO POINTERS?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "partition / place by a property", in place
 *  ✔ Reason  : i walks EVEN indexes, j walks ODD indexes. If a[i] is
 *    odd, it is misplaced; then there MUST be a misplaced even number
 *    at some odd index (counts are equal) → find it with j and swap.
 *
 *        index :  0  1  2  3
 *        a     :  4  2  5  7
 *
 *        i (even idx)   a[i]   ok?   j (odd idx) finds even   swap
 *        ────────────   ────   ───   ──────────────────────   ─────────
 *        0              4      ✔     -
 *        2              5      ✘     j=1: a[1]=2 even ✔       a2 ↔ a1
 *                                                       → 4 5 2 7 ✔
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME      SPACE
 *   ───────────────────────────────  ────────  ──────
 *   1. new array, fill even / odd    O(n)      O(n)
 *   2. two pointers in place         O(n)      O(1)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Extra array ->  evens go to 0, 2, 4 ..., odds to 1, 3, 5 ...
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

vector<int> sortArrayByParityII(const vector<int>& a) {
    vector<int> res(a.size());
    int e = 0, o = 1;
    for (int x : a) {
        if (x % 2 == 0) { res[e] = x; e += 2; }
        else { res[o] = x; o += 2; }
    }
    return res;
}

int main() {

    for (int x : sortArrayByParityII({4, 2, 5, 7})) cout << x << " ";
    cout << endl;                           // 4 5 2 7

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Two pointers in place (BEST)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

void sortArrayByParityII(vector<int>& a) {
    int j = 1;
    for (int i = 0; i < (int)a.size(); i += 2) {
        if (a[i] % 2 == 0) continue;        // already fine
        while (a[j] % 2 == 1) j += 2;       // find an even at an odd index
        swap(a[i], a[j]);
    }
}

int main() {

    vector<int> a = {4, 2, 5, 7};
    sortArrayByParityII(a);
    for (int x : a) cout << x << " ";
    cout << endl;                           // 4 5 2 7
    vector<int> b = {3, 1, 4, 2};
    sortArrayByParityII(b);
    for (int x : b) cout << x << " ";
    cout << endl;                           // 2 1 4 3

    return 0;
}
