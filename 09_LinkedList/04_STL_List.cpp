/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║           LINKED LISTS IN STL  —  std::list, std::forward_list            ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Which container is which?
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *   CONTAINER             TYPE             HEADER           ITERATOR
 *   ────────────────────  ───────────────  ───────────────  ─────────────
 *   std::list<T>          doubly linked    <list>           bidirectional
 *   std::forward_list<T>  singly linked    <forward_list>   forward only
 *
 *  ✔ Both: O(1) insert / erase ANYWHERE if you have an iterator
 *  ✔ No operator[] (no random access), no std::sort → use .sort()
 *  ✔ Iterators stay valid when OTHER elements are inserted / erased
 *  ✔ Full details: Standard Template Library/Containers/07_List,
 *    06_ForwardList
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  MOST USED FUNCTIONS  (std::list)                                    ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   ADD / REMOVE
 *   ────────
 *   push_front(x), push_back(x), pop_front(), pop_back()
 *   insert(it, x)        ─► insert BEFORE it, returns iterator to x
 *   erase(it)            ─► remove it, returns iterator to the next
 *   remove(x)            ─► remove ALL elements equal to x
 *   remove_if(pred)      ─► remove all matching a condition
 *
 *   LIST-ONLY POWER TOOLS  (no copying, just pointer moves)
 *   ────────
 *   splice(pos, other, it)  ─► MOVE a node from other list to pos, O(1)
 *   merge(other)            ─► merge two SORTED lists, O(n)
 *   sort()                  ─► merge sort, O(n log n), stable
 *   reverse()               ─► O(n)
 *   unique()                ─► remove ADJACENT duplicates
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  splice  —  move a node without copying                              ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        a: [1] ⇄ [2] ⇄ [3]            b: [10] ⇄ [20]
 *
 *        a.splice(a.begin(), b, b.begin())    → move [10] to a's front
 *
 *        a: [10] ⇄ [1] ⇄ [2] ⇄ [3]     b: [20]
 *
 *  ✔ This is how an LRU cache moves "recently used" to the front in
 *    O(1) (file 21)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  list vs vector  (honest advice)                                     ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ vector is faster for almost everything in practice (cache), even
 *    for inserts in the middle of SMALL arrays
 *  ✔ Use std::list when you need: stable iterators, splice, O(1) erase
 *    by iterator in big lists (LRU, schedulers)
 */


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  std::list basics ->  push, pop, iterate both ways
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <list>
using namespace std;

int main() {

    list<int> l = {2, 3};
    l.push_front(1);
    l.push_back(4);
    for (int x : l) cout << x << " ";               // 1 2 3 4
    cout << endl;
    for (auto it = l.rbegin(); it != l.rend(); ++it) cout << *it << " ";
    cout << endl;                                   // 4 3 2 1
    l.pop_front(); l.pop_back();
    cout << l.front() << " " << l.back() << endl;   // 2 3

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  insert / erase with iterators ->  O(1), other iterators stay valid
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <list>
#include <iterator>
using namespace std;

int main() {

    list<int> l = {1, 2, 4, 5};
    auto it = next(l.begin(), 2);           // points to 4
    auto keep = l.begin();                  // points to 1

    l.insert(it, 3);                        // before 4
    for (int x : l) cout << x << " ";       // 1 2 3 4 5
    cout << endl;

    it = l.erase(it);                       // erase 4, it → 5
    cout << *it << " " << *keep << endl;    // 5 1   (keep still valid)

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  remove / remove_if / unique / reverse / sort
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <list>
using namespace std;

void show(const list<int>& l) {
    for (int x : l) cout << x << " ";
    cout << endl;
}

int main() {

    list<int> l = {5, 3, 3, 8, 1, 3, 6};
    l.remove(3);                    show(l);        // 5 8 1 6
    l.remove_if([](int x) { return x % 2 == 0; });
    show(l);                                        // 5 1
    list<int> m = {4, 2, 2, 9, 2};
    m.sort();                       show(m);        // 2 2 2 4 9
    m.unique();                     show(m);        // 2 4 9
    m.reverse();                    show(m);        // 9 4 2

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  splice / merge ->  move nodes between lists without copying
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <list>
using namespace std;

void show(const list<int>& l) {
    for (int x : l) cout << x << " ";
    cout << "| ";
}

int main() {

    list<int> a = {1, 2, 3}, b = {10, 20};
    a.splice(a.begin(), b, b.begin());      // move 10 to a's front
    show(a); show(b); cout << endl;         // 10 1 2 3 | 20 |

    list<int> x = {1, 4, 7}, y = {2, 3, 9};
    x.merge(y);                             // both sorted
    show(x); show(y); cout << endl;         // 1 2 3 4 7 9 | |

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  std::forward_list ->  singly linked, insert_after / erase_after
│  ✔ No size(), no push_back, no tail — like a raw singly list
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <forward_list>
using namespace std;

int main() {

    forward_list<int> f = {1, 3, 4};
    f.push_front(0);
    f.insert_after(next(f.begin()), 2);     // after 1
    for (int x : f) cout << x << " ";       // 0 1 2 3 4
    cout << endl;

    f.erase_after(f.begin());               // remove the element after 0
    f.reverse();
    for (int x : f) cout << x << " ";       // 4 3 2 0
    cout << endl;

    return 0;
}
