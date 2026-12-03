/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                  06.  STL SORTING  +  CUSTOM COMPARATORS                  ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   FUNCTION                          WHAT                       TIME
 *   ────────────────────────────────  ─────────────────────────  ──────────
 *   sort(b, e)                        ascending, not stable      O(n log n)
 *   sort(b, e, greater<int>())        descending                 O(n log n)
 *   sort(b, e, cmp)                   custom order               O(n log n)
 *   stable_sort(b, e, cmp)            keeps equal items' order   O(n log n)
 *   partial_sort(b, m, e)             only the first m sorted    O(n log m)
 *   nth_element(b, nth, e)            nth in place, smaller left O(n) avg
 *   is_sorted(b, e)                   check                      O(n)
 *   sort(v.rbegin(), v.rend())        descending (reverse view)  O(n log n)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  THE COMPARATOR RULE  —  "should a come BEFORE b?"                   ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        cmp(a, b) returns true  ⟺  a must be placed before b
 *
 *        ascending   : return a < b;
 *        descending  : return a > b;
 *        by 2nd, then 1st:
 *            if (a.second != b.second) return a.second < b.second;
 *            return a.first < b.first;
 *
 *  ⚠ STRICT WEAK ORDERING: cmp(a, a) must be FALSE.
 *        return a <= b;   ✘  → undefined behaviour / crash in sort
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  TRICKS                                                              ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        sort by many keys        compare tuples:
 *                                 return tie(a.x, a.y) < tie(b.x, b.y);
 *        desc on one key          use -key, or swap the sides
 *        sort indexes, not data   sort(idx, [&](int i,int j){
 *                                     return v[i] < v[j]; })
 *        sort strings by length   [](auto& a, auto& b){
 *                                     return a.size() < b.size(); }
 */


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  sort variants ->  asc, desc, partial_sort, nth_element
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

void show(const vector<int>& v) {
    for (int x : v) cout << x << " ";
    cout << endl;
}

int main() {

    vector<int> v = {5, 1, 4, 2, 3};
    sort(v.begin(), v.end());                       show(v);  // 1 2 3 4 5
    sort(v.begin(), v.end(), greater<int>());       show(v);  // 5 4 3 2 1

    vector<int> w = {9, 4, 7, 1, 8, 2};
    partial_sort(w.begin(), w.begin() + 3, w.end());
    cout << w[0] << w[1] << w[2] << endl;           // 124
    vector<int> z = {9, 4, 7, 1, 8, 2};
    nth_element(z.begin(), z.begin() + 3, z.end());
    cout << z[3] << endl;                           // 7  (4th smallest)

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Custom comparators ->  multi-key, tie(), index sort
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
#include <tuple>
#include <algorithm>
using namespace std;

struct Student { string name; int marks, age; };

int main() {

    vector<Student> s = {{"Ravi", 90, 20}, {"Amit", 85, 21},
                         {"Neha", 90, 19}, {"Sara", 85, 20}};
    sort(s.begin(), s.end(), [](const Student& a, const Student& b) {
        if (a.marks != b.marks) return a.marks > b.marks;   // marks desc
        return a.age < b.age;                               // then age asc
    });
    for (auto& x : s) cout << x.name << " ";
    cout << endl;                           // Neha Ravi Sara Amit

    vector<pair<int, int>> p = {{2, 5}, {1, 9}, {2, 1}};
    sort(p.begin(), p.end(), [](auto& a, auto& b) {
        return tie(a.first, a.second) < tie(b.first, b.second);
    });
    for (auto& [a, b] : p) cout << a << "," << b << " ";
    cout << endl;                           // 1,9 2,1 2,5

    vector<int> val = {30, 10, 20}, idx = {0, 1, 2};
    sort(idx.begin(), idx.end(), [&](int i, int j) { return val[i] < val[j]; });
    for (int i : idx) cout << i << " ";
    cout << endl;                           // 1 2 0

    return 0;
}
