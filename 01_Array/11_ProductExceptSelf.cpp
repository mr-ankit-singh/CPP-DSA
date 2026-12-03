/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                     11.  PRODUCT OF ARRAY EXCEPT SELF                     ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Prefix × suffix             Source : LeetCode 238
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ ans[i] = product of all elements EXCEPT a[i].
 *    No division allowed, O(n) time.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        a      = [1, 2, 3, 4]
 *        ans    = [24, 12, 8, 6]       (24 = 2·3·4, 12 = 1·3·4 ...)
 *
 *  How to identify  (WHICH ARRAY TECHNIQUE?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal    : "everything except i", "left of i and right of i"
 *  ✔ Technique : ans[i] = (product of everything LEFT of i)
 *                       × (product of everything RIGHT of i)
 *    → prefix products and suffix products
 *  ✔ Why not divide total by a[i]? Not allowed, and breaks with 0
 *
 *        index :    0    1    2    3
 *        a     :    1    2    3    4
 *        left  :    1    1    2    6      (product before i)
 *        right :   24   12    4    1      (product after i)
 *        ans   :   24   12    8    6      = left × right ✔
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME      SPACE
 *   ───────────────────────────────  ────────  ──────────────
 *   1. two loops                     O(n²)     O(1)
 *   2. left[] and right[] arrays     O(n)      O(n)
 *   3. left in ans, right on the fly O(n)      O(1) extra
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Brute force ->  multiply everything except i, for every i
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {

    vector<int> a = {1, 2, 3, 4};
    int n = a.size();
    for (int i = 0; i < n; i++) {
        long long p = 1;
        for (int j = 0; j < n; j++) if (j != i) p *= a[j];
        cout << p << " ";                   // 24 12 8 6
    }
    cout << endl;

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Left and right arrays ->  ans[i] = left[i] * right[i]
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {

    vector<int> a = {1, 2, 3, 4};
    int n = a.size();
    vector<int> left(n, 1), right(n, 1);
    for (int i = 1; i < n; i++) left[i] = left[i - 1] * a[i - 1];
    for (int i = n - 2; i >= 0; i--) right[i] = right[i + 1] * a[i + 1];
    for (int i = 0; i < n; i++) cout << left[i] * right[i] << " ";
    cout << endl;                           // 24 12 8 6

    return 0;
}


/*
┌── Approach 3 ─────────────────────────────────────────────────────────────┐
│  O(1) extra (BEST) ->  ans holds left products, then multiply by a
│                        running right product from the back
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

vector<int> productExceptSelf(const vector<int>& a) {
    int n = a.size();
    vector<int> ans(n, 1);
    for (int i = 1; i < n; i++) ans[i] = ans[i - 1] * a[i - 1];
    int right = 1;
    for (int i = n - 1; i >= 0; i--) {
        ans[i] *= right;
        right *= a[i];
    }
    return ans;
}

int main() {

    for (int x : productExceptSelf({1, 2, 3, 4})) cout << x << " ";
    cout << endl;                           // 24 12 8 6
    for (int x : productExceptSelf({-1, 1, 0, -3, 3})) cout << x << " ";
    cout << endl;                           // 0 0 9 0 0

    return 0;
}
