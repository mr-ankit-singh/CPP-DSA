/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                          BINARY SEARCH WITH STL                           ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Functions  (header <algorithm>, range MUST be sorted)
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *   binary_search(b, e, x)    ─► true / false: is x present?
 *   lower_bound(b, e, x)      ─► iterator to FIRST element >= x
 *   upper_bound(b, e, x)      ─► iterator to FIRST element >  x
 *   equal_range(b, e, x)      ─► {lower_bound, upper_bound}
 *   partition_point(b, e, p)  ─► first element where p(x) is false
 *                                (range must be "true... then false")
 *
 *  ✔ All are O(log n) on vectors / arrays
 *  ✔ Iterator - begin() = index
 *
 *  Picture
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        a = [1, 3, 3, 3, 7, 9]          x = 3
 *        idx: 0  1  2  3  4  5
 *
 *              lower_bound(3) ─► idx 1  (first >= 3)
 *              upper_bound(3) ─► idx 4  (first >  3)
 *              count of 3     = 4 - 1 = 3
 *
 *        x = 5 (not present):
 *              lower_bound(5) ─► idx 4  (where 5 would be inserted)
 *              upper_bound(5) ─► idx 4
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  COMMON RECIPES                                                      ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   NEED                                 CODE
 *   ───────────────────────────────────  ─────────────────────────────
 *   index of first x (or -1)             it = lower_bound; check *it==x
 *   count of x                           upper_bound - lower_bound
 *   largest element < x                  prev(lower_bound(x))
 *   largest element <= x (floor)         prev(upper_bound(x))
 *   smallest element >= x (ceil)         *lower_bound(x)
 *   insert position keeping order        lower_bound(x)
 *   descending array                     pass greater<int>()
 *
 *  ⚠ Check against end() / begin() before using the iterator
 *  ⚠ On std::set / map use the MEMBER: s.lower_bound(x)  (O(log n));
 *    std::lower_bound on a set is O(n)
 */


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  binary_search() ->  binary_search(b, e, x)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {

    vector<int> a = {1, 3, 3, 3, 7, 9};
    cout << boolalpha << binary_search(a.begin(), a.end(), 7) << " "
         << binary_search(a.begin(), a.end(), 4) << endl;   // true false

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  lower_bound() / upper_bound() ->  first >= x  /  first > x
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {

    vector<int> a = {1, 3, 3, 3, 7, 9};
    int lo = lower_bound(a.begin(), a.end(), 3) - a.begin();
    int hi = upper_bound(a.begin(), a.end(), 3) - a.begin();
    cout << lo << " " << hi << " count=" << hi - lo << endl;  // 1 4 count=3

    int ins = lower_bound(a.begin(), a.end(), 5) - a.begin();
    cout << "insert 5 at " << ins << endl;                    // insert 5 at 4

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  equal_range() ->  pair of {lower_bound, upper_bound}
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {

    vector<int> a = {1, 3, 3, 3, 7, 9};
    auto [b, e] = equal_range(a.begin(), a.end(), 3);
    cout << b - a.begin() << " " << e - a.begin() << endl;    // 1 4

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  floor / ceil ->  biggest <= x, smallest >= x
│  ✔ Real-world: nearest available slot time
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {

    vector<int> slots = {9, 11, 14, 16};    // hours
    int x = 12;

    auto c = lower_bound(slots.begin(), slots.end(), x);
    if (c != slots.end()) cout << "ceil = " << *c << endl;      // ceil = 14

    auto f = upper_bound(slots.begin(), slots.end(), x);
    if (f != slots.begin()) cout << "floor = " << *prev(f) << endl;
    // floor = 11

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  partition_point() ->  first element where the predicate turns false
│  ✔ STL version of "binary search on a yes/no line"
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {

    vector<int> a = {2, 4, 6, 8, 9, 11, 13};    // evens, then odds
    auto it = partition_point(a.begin(), a.end(),
                              [](int x) { return x % 2 == 0; });
    cout << "first odd at index " << it - a.begin() << endl;
    // first odd at index 4

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Descending array ->  pass greater<int>() to every call
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
#include <functional>
using namespace std;

int main() {

    vector<int> d = {9, 7, 5, 5, 3, 1};
    auto it = lower_bound(d.begin(), d.end(), 5, greater<int>());
    cout << it - d.begin() << endl;         // 2  (first <= 5)

    return 0;
}
