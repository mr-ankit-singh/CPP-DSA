/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                 ARRAYS WITH STL  —  vector + <algorithm>                  ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Why this file?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ In interviews you write C++ with vector and STL algorithms. This
 *    file is a quick toolbox of the ones used again and again.
 *  ✔ Full details are in "Standard Template Library/" folder; here we
 *    keep only what array questions need.
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  vector — MOST USED FUNCTIONS                                        ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   CREATE
 *   ────────
 *   vector<int> v(n, 0)     ─► n zeros
 *   vector<int> v = {..}    ─► from a list
 *   vector<vector<int>> g(R, vector<int>(C, 0))  ─► 2D grid
 *
 *   ACCESS / SIZE
 *   ────────
 *   v[i], v.front(), v.back(), v.size(), v.empty()
 *
 *   MODIFY
 *   ────────
 *   push_back(x), pop_back(), insert(it, x), erase(it), clear(),
 *   resize(n), assign(n, x)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  <algorithm> + <numeric>  TOOLBOX                                    ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   FUNCTION                         DOES                         TIME
 *   ───────────────────────────────  ───────────────────────────  ─────────
 *   sort(b, e)                       ascending                    O(n log n)
 *   sort(b, e, greater<>())          descending                   O(n log n)
 *   reverse(b, e)                    reverse in place             O(n)
 *   find(b, e, x)                    first x (or e)               O(n)
 *   count(b, e, x)                   how many x                   O(n)
 *   accumulate(b, e, 0LL)            sum (use 0LL for big sums)   O(n)
 *   *max_element / *min_element      biggest / smallest           O(n)
 *   binary_search(b, e, x)           in sorted range?             O(log n)
 *   lower_bound / upper_bound        first >= x / first > x       O(log n)
 *   unique(b, e) + erase             remove ADJACENT duplicates   O(n)
 *   nth_element(b, b+k, e)           kth smallest in place        O(n) avg
 *   next_permutation(b, e)           next arrangement             O(n)
 *   iota(b, e, start)                fill start, start+1, ...     O(n)
 *   partial_sum(b, e, out)           prefix sums                  O(n)
 *   rotate(b, mid, e)                left rotate                  O(n)
 *   fill(b, e, x)                    set all to x                 O(n)
 *
 *  ⚠ accumulate(v.begin(), v.end(), 0) uses INT → overflow on big
 *    sums. Write 0LL.
 *  ⚠ unique() does not shrink the vector. Use
 *        v.erase(unique(v.begin(), v.end()), v.end());
 *    and SORT first if duplicates are not next to each other.
 */


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  sort / reverse / custom comparator ->  most common calls
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
#include <functional>
using namespace std;

int main() {

    vector<int> v = {5, 2, 9, 1, 7};

    sort(v.begin(), v.end());
    for (int x : v) cout << x << " ";       // 1 2 5 7 9
    cout << endl;

    sort(v.begin(), v.end(), greater<int>());
    for (int x : v) cout << x << " ";       // 9 7 5 2 1
    cout << endl;

    reverse(v.begin(), v.end());
    for (int x : v) cout << x << " ";       // 1 2 5 7 9
    cout << endl;

    // sort by last digit, then by value
    vector<int> w = {23, 11, 42, 31, 12};
    sort(w.begin(), w.end(), [](int a, int b) {
        if (a % 10 != b % 10) return a % 10 < b % 10;
        return a < b;
    });
    for (int x : w) cout << x << " ";       // 11 31 12 42 23
    cout << endl;

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  sum / min / max / count / find ->  one-liners for scanning
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>
using namespace std;

int main() {

    vector<int> v = {4, 8, 1, 8, 3};

    cout << accumulate(v.begin(), v.end(), 0LL) << endl;    // 24
    cout << *max_element(v.begin(), v.end()) << endl;       // 8
    cout << *min_element(v.begin(), v.end()) << endl;       // 1
    cout << count(v.begin(), v.end(), 8) << endl;           // 2

    auto it = find(v.begin(), v.end(), 3);
    cout << "3 at index " << it - v.begin() << endl;        // 3 at index 4

    int idx = max_element(v.begin(), v.end()) - v.begin();
    cout << "max at index " << idx << endl;                 // max at index 1

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  remove duplicates ->  sort + unique + erase
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {

    vector<int> v = {3, 1, 3, 2, 1, 3};
    sort(v.begin(), v.end());                       // 1 1 2 3 3 3
    v.erase(unique(v.begin(), v.end()), v.end());   // 1 2 3
    for (int x : v) cout << x << " ";               // 1 2 3
    cout << endl;

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  binary search tools ->  binary_search, lower_bound, upper_bound
│  ✔ The vector MUST be sorted (more in DSA/BinarySearch)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {

    vector<int> v = {1, 3, 3, 3, 7, 9};

    cout << boolalpha << binary_search(v.begin(), v.end(), 7) << endl;  // true
    int lo = lower_bound(v.begin(), v.end(), 3) - v.begin();
    int hi = upper_bound(v.begin(), v.end(), 3) - v.begin();
    cout << lo << " " << hi << " count=" << hi - lo << endl;    // 1 4 count=3

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  iota / partial_sum / rotate / fill / nth_element
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>
using namespace std;

void show(const vector<int>& v) {
    for (int x : v) cout << x << " ";
    cout << endl;
}

int main() {

    vector<int> v(5);
    iota(v.begin(), v.end(), 1);            show(v);    // 1 2 3 4 5

    vector<int> pre(5);
    partial_sum(v.begin(), v.end(), pre.begin());
    show(pre);                                          // 1 3 6 10 15

    rotate(v.begin(), v.begin() + 2, v.end());
    show(v);                                            // 3 4 5 1 2

    vector<int> w = {9, 4, 7, 1, 8};
    nth_element(w.begin(), w.begin() + 2, w.end());
    cout << "3rd smallest = " << w[2] << endl;          // 3rd smallest = 7

    fill(w.begin(), w.end(), 0);            show(w);    // 0 0 0 0 0

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  2D vector ->  create, fill, read row by row, column sums
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {

    int R = 2, C = 3;
    vector<vector<int>> g(R, vector<int>(C, 0));
    int k = 1;
    for (auto& row : g) for (int& x : row) x = k++;

    for (int c = 0; c < C; c++) {
        int s = 0;
        for (int r = 0; r < R; r++) s += g[r][c];
        cout << s << " ";                   // 5 7 9
    }
    cout << endl;

    return 0;
}
