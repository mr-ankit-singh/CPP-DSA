/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                      17.  ROTATE ARRAY  (right by k)                      ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Reversal trick              Source : LeetCode 189
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Rotate the array to the RIGHT by k steps, in place
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        a = [1, 2, 3, 4, 5, 6, 7],  k = 3
 *
 *        [1  2  3  4 | 5  6  7]      last k elements move to the front
 *                      └──┬──┘
 *        [5  6  7 | 1  2  3  4]
 *
 *  How to identify  (WHICH ARRAY TECHNIQUE?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal    : "rotate", "shift by k", "in place / O(1) space"
 *  ✔ Technique : REVERSAL. Reversing a block puts it in the right spot
 *    but backwards; reversing each part again fixes the order.
 *  ✔ Always do k %= n first (k can be bigger than n)
 *
 *        step 1 reverse all    : [7 6 5 4 3 2 1]
 *        step 2 reverse 0..k-1 : [5 6 7 | 4 3 2 1]
 *        step 3 reverse k..n-1 : [5 6 7 | 1 2 3 4]   ✔
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME      SPACE
 *   ───────────────────────────────  ────────  ──────
 *   1. rotate by 1, k times          O(n × k)  O(1)
 *   2. extra array: b[(i+k)%n]=a[i]  O(n)      O(n)
 *   3. reversal  (best)              O(n)      O(1)
 *   4. STL std::rotate               O(n)      O(1)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Rotate by one, k times ->  move last to front each time
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {

    vector<int> a = {1, 2, 3, 4, 5, 6, 7};
    int n = a.size(), k = 3 % n;
    for (int t = 0; t < k; t++) {
        int last = a[n - 1];
        for (int i = n - 1; i > 0; i--) a[i] = a[i - 1];
        a[0] = last;
    }
    for (int x : a) cout << x << " ";       // 5 6 7 1 2 3 4
    cout << endl;

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Extra array ->  new position of index i is (i + k) % n
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {

    vector<int> a = {1, 2, 3, 4, 5, 6, 7};
    int n = a.size(), k = 3;
    vector<int> b(n);
    for (int i = 0; i < n; i++) b[(i + k) % n] = a[i];
    for (int x : b) cout << x << " ";       // 5 6 7 1 2 3 4
    cout << endl;

    return 0;
}


/*
┌── Approach 3 ─────────────────────────────────────────────────────────────┐
│  Reversal (BEST) ->  reverse all, reverse first k, reverse the rest
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

void rotateRight(vector<int>& a, int k) {
    int n = a.size();
    k %= n;
    reverse(a.begin(), a.end());
    reverse(a.begin(), a.begin() + k);
    reverse(a.begin() + k, a.end());
}

int main() {

    vector<int> a = {1, 2, 3, 4, 5, 6, 7};
    rotateRight(a, 3);
    for (int x : a) cout << x << " ";       // 5 6 7 1 2 3 4
    cout << endl;

    vector<int> b = {-1, -100, 3, 99};
    rotateRight(b, 10);                     // 10 % 4 = 2
    for (int x : b) cout << x << " ";       // 3 99 -1 -100
    cout << endl;

    return 0;
}


/*
┌── Approach 4 ─────────────────────────────────────────────────────────────┐
│  STL rotate ->  rotate(first, newFirst, last)  (left rotation)
│  ✔ Right by k  =  left by n - k
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {

    vector<int> a = {1, 2, 3, 4, 5, 6, 7};
    int k = 3;
    rotate(a.begin(), a.end() - k, a.end());
    for (int x : a) cout << x << " ";       // 5 6 7 1 2 3 4
    cout << endl;

    return 0;
}
