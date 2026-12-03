/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║              HEAP WITH STL  —  HEAP ALGORITHMS (<algorithm>)              ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  What are heap algorithms?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Functions that turn a normal vector into a heap and keep it a
 *    heap. priority_queue is built on top of these.
 *  ✔ Header: #include <algorithm>
 *  ✔ Default = max-heap. Pass greater<T>() to EVERY call for min-heap.
 *
 *  Why use them instead of priority_queue?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ You can still SEE all elements (it is a normal vector)
 *  ✔ You can iterate, print, index, or sort the heap at the end
 *  ✔ You can make a heap of only PART of a vector
 *  ✘ More typing, easy to forget push_back / pop_back
 *
 *  Order of calls (important!)
 *  ────────────────────────────────────────────────────────────────────────────
 *        ADD    :  v.push_back(x);    then  push_heap(v.begin(), v.end());
 *        REMOVE :  pop_heap(v.begin(), v.end());    then  v.pop_back();
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  ALL FUNCTIONS                                                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   make_heap(b, e)       ─► turn the range into a heap         O(N)
 *   push_heap(b, e)       ─► last element moves up to its place O(log N)
 *   pop_heap(b, e)        ─► max goes to the END, rest = heap   O(log N)
 *   sort_heap(b, e)       ─► heap → sorted ascending            O(N log N)
 *   is_heap(b, e)         ─► is the range a heap? (bool)        O(N)
 *   is_heap_until(b, e)   ─► iterator to first wrong element    O(N)
 *
 *  ✔ All of them take an optional comparator as the last argument
 *  ✔ C++20: ranges versions → ranges::make_heap(v), etc.
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  MATCH WITH OUR CODE (file 02)                                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   FROM SCRATCH                     STL ALGORITHM
 *   ───────────────────────────────  ────────────────────────────────
 *   buildHeap(v)                     make_heap(b, e)
 *   push_back + heapifyUp            push_back + push_heap(b, e)
 *   swap(root,last) + heapifyDown    pop_heap(b, e) + pop_back()
 *   phase 2 of heap sort             sort_heap(b, e)
 *   isMaxHeap(v)                     is_heap(b, e)
 */


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  make_heap() ->  make_heap(first, last);
│                  make_heap(first, last, comp);
│  ✔ Rearranges the range into a max-heap. v[0] becomes the max.
│  ✔ Complexity: O(N)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
#include <functional>
using namespace std;

int main() {

    vector<int> v = {3, 1, 4, 1, 5, 9, 2, 6};
    make_heap(v.begin(), v.end());
    cout << "max = " << v[0] << endl;       // max = 9

    vector<int> w = {3, 1, 4, 1, 5, 9, 2, 6};
    make_heap(w.begin(), w.end(), greater<int>());
    cout << "min = " << w[0] << endl;       // min = 1

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  push_heap() ->  v.push_back(x);
│                  push_heap(first, last);
│  ✔ The LAST element is moved up to its correct place
│  ⚠ push_back FIRST, then push_heap
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {

    vector<int> v = {10, 20, 30};
    make_heap(v.begin(), v.end());          // 30 20 10

    v.push_back(50);
    push_heap(v.begin(), v.end());
    cout << v[0] << endl;                   // 50

    v.push_back(5);
    push_heap(v.begin(), v.end());
    cout << v[0] << " " << v.size() << endl;    // 50 5

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  pop_heap() ->  pop_heap(first, last);
│                 v.pop_back();
│  ✔ Moves the max to the END and fixes the rest as a heap
│  ⚠ It does NOT remove anything. pop_back() removes it.
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {

    vector<int> v = {4, 8, 1, 6};
    make_heap(v.begin(), v.end());

    pop_heap(v.begin(), v.end());           // max moved to the end
    cout << "removed " << v.back() << endl; // removed 8
    v.pop_back();
    cout << "new max " << v[0] << endl;     // new max 6

    // pop everything → comes out in descending order
    while (!v.empty()) {
        pop_heap(v.begin(), v.end());
        cout << v.back() << " ";            // 6 4 1
        v.pop_back();
    }
    cout << endl;

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  sort_heap() ->  sort_heap(first, last);
│  ✔ Turns a heap into a sorted (ascending) range
│  ⚠ The range MUST already be a heap (call make_heap first)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {

    vector<int> v = {7, 2, 9, 4, 1};
    make_heap(v.begin(), v.end());
    sort_heap(v.begin(), v.end());

    for (int x : v) cout << x << " ";       // 1 2 4 7 9
    cout << endl;

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  is_heap() / is_heap_until() ->  is_heap(first, last);
│                                  is_heap_until(first, last);
│  ✔ is_heap: true if the whole range is a heap
│  ✔ is_heap_until: iterator to the first element that breaks the rule
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
#include <functional>
using namespace std;

int main() {

    vector<int> a = {9, 6, 8, 2, 5};
    vector<int> b = {9, 6, 8, 2, 7, 10};

    cout << boolalpha;
    cout << is_heap(a.begin(), a.end()) << endl;    // true
    cout << is_heap(b.begin(), b.end()) << endl;    // false

    auto it = is_heap_until(b.begin(), b.end());
    cout << "breaks at index " << it - b.begin()    // breaks at index 4
         << " value " << *it << endl;               // value 7

    vector<int> c = {1, 3, 2, 5};
    cout << is_heap(c.begin(), c.end(), greater<int>()) << endl;  // true

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Heap of part of a vector ->  make_heap(v.begin(), v.begin() + k);
│  ✔ Only the first k elements form a heap, the rest are untouched
│  ✔ Real-world: keep the k smallest of a stream (like partial_sort)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {

    vector<int> v = {50, 20, 80, 10, 70, 30, 60};
    int k = 3;

    // max-heap of the first k → holds the k smallest seen so far
    make_heap(v.begin(), v.begin() + k);
    for (int i = k; i < (int)v.size(); i++) {
        if (v[i] < v[0]) {                  // smaller than heap max
            pop_heap(v.begin(), v.begin() + k);
            swap(v[k - 1], v[i]);
            push_heap(v.begin(), v.begin() + k);
        }
    }
    sort_heap(v.begin(), v.begin() + k);
    for (int i = 0; i < k; i++) cout << v[i] << " ";   // 10 20 30
    cout << endl;

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Min-heap of pairs with algorithms ->  pass greater<>() to every call
│  ✔ Forgetting the comparator in ONE call breaks the heap
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
#include <functional>
using namespace std;

int main() {

    using P = pair<int, char>;              // {time, job}
    vector<P> jobs = {{30, 'A'}, {10, 'B'}, {20, 'C'}};
    auto cmp = greater<P>();

    make_heap(jobs.begin(), jobs.end(), cmp);
    jobs.push_back({5, 'D'});
    push_heap(jobs.begin(), jobs.end(), cmp);

    while (!jobs.empty()) {
        pop_heap(jobs.begin(), jobs.end(), cmp);
        cout << jobs.back().second << " ";  // D B C A
        jobs.pop_back();
    }
    cout << endl;

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  C++20 ranges version ->  ranges::make_heap(v);  ranges::pop_heap(v);
│  ✔ Same functions, no need to write begin() / end()
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {

    vector<int> v = {5, 3, 8, 1};
    ranges::make_heap(v);
    cout << v.front() << endl;              // 8

    v.push_back(10);
    ranges::push_heap(v);
    ranges::pop_heap(v);
    cout << v.back() << endl;               // 10
    v.pop_back();

    ranges::sort_heap(v);
    for (int x : v) cout << x << " ";       // 1 3 5 8
    cout << endl;

    return 0;
}
