/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                   HEAP  —  IMPLEMENTATION FROM SCRATCH                    ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  What will we build?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ A heap stored in a vector<int>
 *  ✔ 2 helper moves do ALL the work:
 *        heapifyUp(i)    → move a node UP   until the rule is OK
 *        heapifyDown(i)  → move a node DOWN until the rule is OK
 *  ✔ With these two we get: push, pop, top, build heap
 *  ✔ Then a full MaxHeap class, MinHeap class and a generic heap
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  ALL FUNCTIONS                                                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   HELPERS
 *   ────────
 *   parent(i)        ─► (i - 1) / 2
 *   left(i)          ─► 2 * i + 1
 *   right(i)         ─► 2 * i + 2
 *   heapifyUp(i)     ─► swap node with parent while it is bigger
 *   heapifyDown(i)   ─► swap node with bigger child while child bigger
 *
 *   OPERATIONS
 *   ────────
 *   push(x)          ─► add x at end, then heapifyUp      O(log N)
 *   pop()            ─► move last to root, heapifyDown    O(log N)
 *   top()            ─► return arr[0]                     O(1)
 *   size() / empty() ─► number of elements / is it empty  O(1)
 *   buildHeap(v)     ─► heapifyDown from N/2-1 down to 0  O(N)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  INSERT  =  push at end  +  heapify UP                               ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Step 1: put the new value at the END (keeps the tree complete)
 *  ✔ Step 2: compare with parent. If bigger → swap. Repeat.
 *  ✔ Stop when parent is bigger, or we reach the root.
 *
 *     push(45) into [50, 30, 40, 10, 20, 35]
 *
 *     step 1: add at end          step 2: 45 > 40 → swap
 *
 *            50                          50
 *          /    \                      /    \
 *        30      40                  30      45  ◄──
 *       /  \    /  \                /  \    /  \
 *     10   20  35  45 ◄── new     10   20  35  40
 *
 *     step 3: 45 < 50 → STOP
 *
 *     array : [50, 30, 40, 10, 20, 35, 45]
 *          →  [50, 30, 45, 10, 20, 35, 40]      (1 swap only)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  DELETE TOP  =  last to root  +  heapify DOWN                        ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Step 1: save root (the answer), copy LAST element to root,
 *            remove the last slot (tree stays complete)
 *  ✔ Step 2: compare with BOTH children. Swap with the BIGGER child
 *            if it is bigger than the node. Repeat.
 *  ✔ Stop when both children are smaller, or the node is a leaf.
 *
 *     pop() from [50, 30, 45, 10, 20, 35, 40]
 *
 *     step 1: 40 goes to root       step 2: children 30, 45
 *                                           45 is bigger → swap
 *            40  ◄──                         45
 *          /    \                          /    \
 *        30      45                      30      40  ◄──
 *       /  \    /                       /  \    /
 *     10   20  35                     10   20  35
 *
 *     step 3: child 35 < 40 → STOP
 *
 *     array : [45, 30, 40, 10, 20, 35]      removed value = 50
 *
 *  ⚠ Why the BIGGER child? If we swap with the smaller one, the
 *    bigger child would end up below a smaller parent → rule broken.
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   4)  BUILD HEAP IN O(N)                                                  ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Way 1 (slow): push each element one by one → O(N log N)
 *  ✔ Way 2 (fast): put all elements in the array as they are, then
 *    call heapifyDown on every NON-LEAF node from LAST to FIRST
 *    (index N/2-1 down to 0). Leaves are already tiny heaps.
 *
 *     build from [10, 20, 15, 30, 40]        last non-leaf = 5/2-1 = 1
 *
 *          10                 10                  40
 *        /    \             /    \              /    \
 *      20      15   ──►   40      15    ──►   30      15
 *     /  \               /  \                /  \
 *   30    40           30    20            10    20
 *
 *   heapifyDown(1)       heapifyDown(0)
 *   20 < 40 → swap       10 < 40 → swap, then 10 < 30 → swap
 *
 *   result: [40, 30, 15, 10, 20]
 *
 *  ✔ Why O(N) and not O(N log N)?
 *        Half the nodes are leaves      → 0 work
 *        A quarter are 1 level up       → at most 1 swap
 *        An eighth are 2 levels up      → at most 2 swaps ...
 *        Total = N/4*1 + N/8*2 + N/16*3 + ...  ≈  N    → O(N)
 *    Most nodes are near the bottom, and they move only a little.
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   5)  COMMON MISTAKES                                                     ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ⚠ Forgetting the "child exists" check (l < n) → out of range
 *  ⚠ Swapping with the smaller child in a max-heap
 *  ⚠ pop() on an empty heap → always check empty() first
 *  ⚠ Building heap from index 0 UP to N/2-1 (wrong order). Go from
 *    N/2-1 DOWN to 0, so children are already heaps.
 *  ⚠ Using 1-based formulas with a 0-based array
 */


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  heapifyUp() ->  void heapifyUp(vector<int>& h, int i);
│  ✔ Used after push: the new element climbs up to its place
│  ✔ Time: O(log N)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

void heapifyUp(vector<int>& h, int i) {
    while (i > 0) {
        int p = (i - 1) / 2;
        if (h[i] > h[p]) {          // child bigger than parent
            swap(h[i], h[p]);
            i = p;                  // continue from parent
        } else {
            break;                  // rule is OK, stop
        }
    }
}

void print(const vector<int>& h) {
    for (int x : h) cout << x << " ";
    cout << endl;
}

int main() {

    vector<int> h = {50, 30, 40, 10, 20, 35};

    h.push_back(45);                // step 1: add at end
    heapifyUp(h, h.size() - 1);     // step 2: fix upward
    print(h);                       // 50 30 45 10 20 35 40

    h.push_back(60);                // new biggest → goes to root
    heapifyUp(h, h.size() - 1);
    print(h);                       // 60 50 45 30 20 35 40 10

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  heapifyDown() ->  void heapifyDown(vector<int>& h, int i, int n);
│  ✔ Used after pop and in build heap: the node sinks to its place
│  ✔ n = how many elements are part of the heap
│  ✔ Time: O(log N)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

void heapifyDown(vector<int>& h, int i, int n) {
    while (true) {
        int largest = i;
        int l = 2 * i + 1, r = 2 * i + 2;
        if (l < n && h[l] > h[largest]) largest = l;
        if (r < n && h[r] > h[largest]) largest = r;
        if (largest == i) break;        // both children smaller
        swap(h[i], h[largest]);
        i = largest;                    // continue from that child
    }
}

void print(const vector<int>& h) {
    for (int x : h) cout << x << " ";
    cout << endl;
}

int main() {

    vector<int> h = {50, 30, 45, 10, 20, 35, 40};

    int removed = h[0];             // save the answer
    h[0] = h.back();                // last element to root
    h.pop_back();
    heapifyDown(h, 0, h.size());    // fix downward

    cout << removed << endl;        // 50
    print(h);                       // 45 30 40 10 20 35

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  heapifyDown (recursive) ->  void heapify(vector<int>& h, int i, int n);
│  ✔ Same work as the loop version, written with recursion
│  ✔ Most books and interviews show this version
│  ⚠ Uses O(log N) stack space. The loop version uses O(1).
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

void heapify(vector<int>& h, int i, int n) {
    int largest = i;
    int l = 2 * i + 1, r = 2 * i + 2;
    if (l < n && h[l] > h[largest]) largest = l;
    if (r < n && h[r] > h[largest]) largest = r;
    if (largest != i) {
        swap(h[i], h[largest]);
        heapify(h, largest, n);         // fix the subtree below
    }
}

int main() {

    vector<int> h = {5, 40, 30, 10, 20};    // only root is wrong
    heapify(h, 0, h.size());

    for (int x : h) cout << x << " ";       // 40 20 30 10 5
    cout << endl;

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  buildHeap() ->  void buildHeap(vector<int>& h);
│  ✔ Turns ANY array into a max-heap in O(N)
│  ✔ heapifyDown from the last non-leaf (N/2-1) down to the root (0)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

void heapifyDown(vector<int>& h, int i, int n) {
    while (true) {
        int largest = i;
        int l = 2 * i + 1, r = 2 * i + 2;
        if (l < n && h[l] > h[largest]) largest = l;
        if (r < n && h[r] > h[largest]) largest = r;
        if (largest == i) break;
        swap(h[i], h[largest]);
        i = largest;
    }
}

void buildHeap(vector<int>& h) {
    int n = h.size();
    for (int i = n / 2 - 1; i >= 0; i--) {
        heapifyDown(h, i, n);
    }
}

int main() {

    vector<int> a = {10, 20, 15, 30, 40};
    buildHeap(a);
    for (int x : a) cout << x << " ";       // 40 30 15 10 20
    cout << endl;

    vector<int> marks = {45, 78, 12, 90, 66, 33, 81};
    buildHeap(marks);
    cout << "topper: " << marks[0] << endl;  // topper: 90

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  MaxHeap class ->  full heap with push, pop, top, size, empty
│  ✔ Everything from above, packed in one class
│  ✔ Constructor from a vector uses buildHeap → O(N)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <stdexcept>
using namespace std;

class MaxHeap {
    vector<int> h;

    void heapifyUp(int i) {
        while (i > 0 && h[i] > h[(i - 1) / 2]) {
            swap(h[i], h[(i - 1) / 2]);
            i = (i - 1) / 2;
        }
    }

    void heapifyDown(int i) {
        int n = h.size();
        while (true) {
            int big = i, l = 2 * i + 1, r = 2 * i + 2;
            if (l < n && h[l] > h[big]) big = l;
            if (r < n && h[r] > h[big]) big = r;
            if (big == i) break;
            swap(h[i], h[big]);
            i = big;
        }
    }

public:
    MaxHeap() {}

    MaxHeap(const vector<int>& v) : h(v) {          // build in O(N)
        for (int i = (int)h.size() / 2 - 1; i >= 0; i--) heapifyDown(i);
    }

    void push(int x) {
        h.push_back(x);
        heapifyUp(h.size() - 1);
    }

    void pop() {
        if (h.empty()) throw runtime_error("pop on empty heap");
        h[0] = h.back();
        h.pop_back();
        if (!h.empty()) heapifyDown(0);
    }

    int top() const {
        if (h.empty()) throw runtime_error("top on empty heap");
        return h[0];
    }

    int size() const { return h.size(); }
    bool empty() const { return h.empty(); }

    void print() const {
        for (int x : h) cout << x << " ";
        cout << endl;
    }
};

int main() {

    MaxHeap pq;
    pq.push(30); pq.push(10); pq.push(50); pq.push(20); pq.push(40);
    pq.print();                             // 50 40 30 10 20
    cout << pq.top() << endl;               // 50
    cout << pq.size() << endl;              // 5

    pq.pop();
    cout << pq.top() << endl;               // 40

    MaxHeap fromVec({3, 9, 2, 7, 5});       // O(N) build
    while (!fromVec.empty()) {
        cout << fromVec.top() << " ";       // 9 7 5 3 2
        fromVec.pop();
    }
    cout << endl;

    try {
        fromVec.pop();                      // heap is empty now
    } catch (const exception& e) {
        cout << e.what() << endl;           // pop on empty heap
    }

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  MinHeap class ->  same as MaxHeap, only the comparisons flip
│  ✔ heapifyUp   : swap while child  <  parent
│  ✔ heapifyDown : pick the SMALLER child
│  ✔ Real-world: always serve the order with the earliest time
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

class MinHeap {
    vector<int> h;

    void heapifyUp(int i) {
        while (i > 0 && h[i] < h[(i - 1) / 2]) {        // < instead of >
            swap(h[i], h[(i - 1) / 2]);
            i = (i - 1) / 2;
        }
    }

    void heapifyDown(int i) {
        int n = h.size();
        while (true) {
            int small = i, l = 2 * i + 1, r = 2 * i + 2;
            if (l < n && h[l] < h[small]) small = l;    // smaller child
            if (r < n && h[r] < h[small]) small = r;
            if (small == i) break;
            swap(h[i], h[small]);
            i = small;
        }
    }

public:
    void push(int x) { h.push_back(x); heapifyUp(h.size() - 1); }

    void pop() {
        h[0] = h.back();
        h.pop_back();
        if (!h.empty()) heapifyDown(0);
    }

    int top() const { return h[0]; }
    bool empty() const { return h.empty(); }
};

int main() {

    // delivery times (in minutes from now)
    MinHeap orders;
    orders.push(25); orders.push(5); orders.push(40); orders.push(15);

    while (!orders.empty()) {
        cout << orders.top() << " ";        // 5 15 25 40
        orders.pop();
    }
    cout << endl;

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  Generic heap ->  template <class T, class Compare = less<T>>
│                   class Heap;
│  ✔ One class for max-heap, min-heap and custom types
│  ✔ Same rule as std::priority_queue: comp(a, b) == true means
│    "a has LOWER priority" → a goes below b
│  ✔ less<T> → max-heap,   greater<T> → min-heap
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
#include <functional>
using namespace std;

template <class T, class Compare = less<T>>
class Heap {
    vector<T> h;
    Compare comp;

    void up(int i) {
        while (i > 0 && comp(h[(i - 1) / 2], h[i])) {  // parent lower?
            swap(h[i], h[(i - 1) / 2]);
            i = (i - 1) / 2;
        }
    }

    void down(int i) {
        int n = h.size();
        while (true) {
            int best = i, l = 2 * i + 1, r = 2 * i + 2;
            if (l < n && comp(h[best], h[l])) best = l;
            if (r < n && comp(h[best], h[r])) best = r;
            if (best == i) break;
            swap(h[i], h[best]);
            i = best;
        }
    }

public:
    void push(const T& x) { h.push_back(x); up(h.size() - 1); }
    void pop() {
        h[0] = h.back();
        h.pop_back();
        if (!h.empty()) down(0);
    }
    const T& top() const { return h[0]; }
    bool empty() const { return h.empty(); }
};

struct Task {
    string name;
    int priority;
};

struct ByPriority {                     // higher priority on top
    bool operator()(const Task& a, const Task& b) const {
        return a.priority < b.priority;
    }
};

int main() {

    Heap<int> maxH;                     // max-heap (default less)
    Heap<int, greater<int>> minH;       // min-heap
    for (int x : {4, 1, 7, 3}) { maxH.push(x); minH.push(x); }

    cout << maxH.top() << " " << minH.top() << endl;   // 7 1

    Heap<Task, ByPriority> todo;
    todo.push({"reply email", 2});
    todo.push({"fix server", 9});
    todo.push({"lunch", 5});

    while (!todo.empty()) {
        cout << todo.top().name << " ";  // fix server lunch reply email
        todo.pop();
    }
    cout << endl;

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Our heap vs STL ->  same answers as std::priority_queue
│  ✔ Proof that our code works: push the same data in both
│  ✔ In real code / contests, just use priority_queue (file 04)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <queue>
using namespace std;

class MaxHeap {
    vector<int> h;
public:
    void push(int x) {
        h.push_back(x);
        int i = h.size() - 1;
        while (i > 0 && h[i] > h[(i - 1) / 2]) {
            swap(h[i], h[(i - 1) / 2]);
            i = (i - 1) / 2;
        }
    }
    void pop() {
        h[0] = h.back();
        h.pop_back();
        int i = 0, n = h.size();
        while (true) {
            int big = i, l = 2 * i + 1, r = 2 * i + 2;
            if (l < n && h[l] > h[big]) big = l;
            if (r < n && h[r] > h[big]) big = r;
            if (big == i) break;
            swap(h[i], h[big]);
            i = big;
        }
    }
    int top() const { return h[0]; }
    bool empty() const { return h.empty(); }
};

int main() {

    vector<int> data = {12, 7, 25, 3, 18, 25, 1, 9};
    MaxHeap mine;
    priority_queue<int> stl;
    for (int x : data) { mine.push(x); stl.push(x); }

    while (!mine.empty()) {
        cout << mine.top() << "/" << stl.top() << " ";
        mine.pop(); stl.pop();
    }
    cout << endl;   // 25/25 25/25 18/18 12/12 9/9 7/7 3/3 1/1

    return 0;
}
