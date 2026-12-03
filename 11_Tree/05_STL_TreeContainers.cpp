/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║             TREES IN STL  —  set, map, multiset, ordered_set              ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Where is the tree in STL?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ std::set, std::map, std::multiset, std::multimap are all
 *    SELF-BALANCING BINARY SEARCH TREES (red-black trees) inside
 *  ✔ So you get a balanced BST for free:
 *        insert / erase / find      → O(log N) ALWAYS (never skewed)
 *        iterate begin → end        → SORTED order (= inorder)
 *        lower_bound / upper_bound  → floor / ceil style queries
 *
 *        set<int> s = {50, 30, 70, 20, 40, 60, 80};
 *
 *        inside (one possible shape):        what you see:
 *
 *                    50(B)                   20 30 40 50 60 70 80
 *                  /       \                 ▲                  ▲
 *              30(R)       70(R)           begin()          rbegin()
 *             /    \      /    \
 *          20(B)  40(B) 60(B)  80(B)        B = black, R = red
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  OUR BST (file 04)  vs  STL                                          ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   OWN BST CODE                     STL
 *   ───────────────────────────────  ────────────────────────────────
 *   insert(root, x)                  s.insert(x)
 *   search(root, x)                  s.count(x) / s.find(x)
 *   deleteNode(root, x)              s.erase(x)
 *   findMin / findMax                *s.begin() / *s.rbegin()
 *   ceil(x)  (smallest >= x)         *s.lower_bound(x)
 *   strictly bigger than x           *s.upper_bound(x)
 *   floor(x) (biggest <= x)          *prev(s.upper_bound(x))
 *   inorder print                    for (int x : s)
 *   successor / predecessor          next(it) / prev(it)
 *   kth smallest, rank               ordered_set (pbds) below
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  lower_bound / upper_bound  picture                                  ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        s = { 10, 20, 30, 40, 50 }
 *
 *        index     10    20    30    40    50
 *                  ───   ───   ───   ───   ───
 *        lower_bound(30) ────────▲              first  >= 30  → 30
 *        upper_bound(30) ──────────────▲        first  >  30  → 40
 *        lower_bound(35) ──────────────▲        first  >= 35  → 40
 *        floor(35) = prev(upper_bound(35)) = 30
 *
 *  ⚠ Use s.lower_bound(x), NOT std::lower_bound(s.begin(), s.end(), x)
 *    The std:: version is O(N) on a set (no random access)!
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  WHICH CONTAINER?                                                    ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   NEED                                       USE
 *   ─────────────────────────────────────────  ──────────────────────
 *   sorted unique values                       set
 *   sorted values with duplicates              multiset
 *   key → value, sorted by key                 map
 *   key → many values                          multimap
 *   kth smallest / "how many < x" in O(log N)  ordered_set (pbds)
 *   only lookup, order not needed              unordered_set / map
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   4)  POLICY BASED ordered_set  (GCC only)                                ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ A set that also knows the INDEX of each element
 *        find_by_order(k)   → iterator to the kth smallest (0-based)
 *        order_of_key(x)    → how many elements are < x
 *  ✔ Both O(log N). Very useful in contests.
 *  ⚠ Works only with GCC (g++). Not in MSVC.
 */


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  set as a BST ->  insert, find, erase, sorted iteration
│  ✔ Always balanced: inserting sorted data is still O(log N)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <set>
using namespace std;

int main() {

    set<int> s;
    for (int x : {50, 30, 70, 20, 40, 60, 80, 30}) s.insert(x);

    for (int x : s) cout << x << " ";       // 20 30 40 50 60 70 80
    cout << endl;
    cout << s.size() << endl;               // 7 (30 was a duplicate)

    cout << s.count(40) << " " << s.count(45) << endl;     // 1 0
    s.erase(50);
    cout << *s.begin() << " " << *s.rbegin() << endl;      // 20 80

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  floor / ceil with set ->  lower_bound, upper_bound, prev
│  ✔ Check for end() / begin() before using the iterator
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <set>
using namespace std;

int main() {

    set<int> s = {20, 30, 40, 50, 60, 70, 80};

    auto c = s.lower_bound(65);             // ceil: first >= 65
    cout << "ceil(65)  = " << *c << endl;   // ceil(65)  = 70

    auto f = s.upper_bound(65);             // first > 65
    if (f != s.begin())
        cout << "floor(65) = " << *prev(f) << endl;    // floor(65) = 60

    auto u = s.upper_bound(80);
    cout << (u == s.end() ? "no bigger value" : "has bigger") << endl;
    // no bigger value

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  successor / predecessor ->  next(it), prev(it)
│  ✔ Same as inorder successor in a BST, but in one line
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <set>
using namespace std;

int main() {

    set<int> s = {20, 30, 40, 50, 60, 70, 80};
    auto it = s.find(50);

    cout << "before 50: " << *prev(it) << endl;     // before 50: 40
    cout << "after  50: " << *next(it) << endl;     // after  50: 60

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  multiset ->  BST that keeps duplicates
│  ✔ erase(x) removes ALL copies, erase(find(x)) removes ONE copy
│  ✔ Real-world: exam marks, many students can have the same marks
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <set>
using namespace std;

int main() {

    multiset<int> marks = {78, 92, 78, 65, 92, 78};

    for (int m : marks) cout << m << " ";   // 65 78 78 78 92 92
    cout << endl;
    cout << marks.count(78) << endl;        // 3

    marks.erase(marks.find(78));            // one copy
    cout << marks.count(78) << endl;        // 2
    marks.erase(92);                        // all copies
    cout << marks.size() << endl;           // 3

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  map as a BST of keys ->  sorted key → value, range of keys
│  ✔ Real-world: price list sorted by product id
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <map>
#include <string>
using namespace std;

int main() {

    map<int, string> emp = {{105, "Riya"}, {101, "Aman"}, {110, "Zoya"},
                            {103, "Kabir"}};

    for (auto& [id, name] : emp) cout << id << ":" << name << " ";
    cout << endl;               // 101:Aman 103:Kabir 105:Riya 110:Zoya

    // all ids in range [102, 108]
    auto lo = emp.lower_bound(102), hi = emp.upper_bound(108);
    for (auto it = lo; it != hi; ++it) cout << it->second << " ";
    cout << endl;                           // Kabir Riya

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  ordered_set (pbds) ->  tree<int, null_type, less<int>,
│                              rb_tree_tag,
│                              tree_order_statistics_node_update>
│  ✔ find_by_order(k) → kth smallest (0-based)
│  ✔ order_of_key(x)  → count of elements < x
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <functional>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace std;
using namespace __gnu_pbds;

using ordered_set = tree<int, null_type, less<int>, rb_tree_tag,
                         tree_order_statistics_node_update>;

int main() {

    ordered_set s;
    for (int x : {50, 30, 70, 20, 40}) s.insert(x);
    // sorted: 20 30 40 50 70

    cout << *s.find_by_order(0) << endl;    // 20  (smallest)
    cout << *s.find_by_order(2) << endl;    // 40  (3rd smallest)
    cout << s.order_of_key(45) << endl;     // 3   (20, 30, 40 are < 45)
    cout << s.order_of_key(20) << endl;     // 0

    s.erase(30);
    cout << *s.find_by_order(1) << endl;    // 40

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  ordered_set real use ->  rank of each runner as they finish
│  ✔ "How many finished faster than me?" = order_of_key(myTime)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <functional>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace std;
using namespace __gnu_pbds;

using ordered_set = tree<int, null_type, less<int>, rb_tree_tag,
                         tree_order_statistics_node_update>;

int main() {

    ordered_set times;
    for (int t : {58, 61, 55, 63, 57}) {    // finishing times (sec)
        times.insert(t);
        cout << t << "s -> rank " << times.order_of_key(t) + 1 << endl;
    }
    // 58s -> rank 1
    // 61s -> rank 2
    // 55s -> rank 1
    // 63s -> rank 4
    // 57s -> rank 2

    return 0;
}
