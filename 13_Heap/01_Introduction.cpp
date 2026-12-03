/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                           HEAP  —  INTRODUCTION                           ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  What is a Heap?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ A heap is a special TREE that keeps the biggest (or smallest)
 *    element always at the TOP (root)
 *  ✔ It follows 2 rules:
 *        Rule 1 (SHAPE)  → it is a COMPLETE BINARY TREE
 *        Rule 2 (ORDER)  → every parent is >= its children (max-heap)
 *                          or every parent is <= its children (min-heap)
 *  ✔ It is NOT fully sorted. Only the TOP is guaranteed.
 *  ✔ It is stored in a simple ARRAY / vector (no pointers needed)
 *
 *  Real-life picture:
 *        Think of a company. The CEO is on top. Every boss is "bigger"
 *        than the people under them. But two people on the same level
 *        are in no special order.
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  RULE 1 — COMPLETE BINARY TREE                                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Binary tree  → each node has at most 2 children
 *  ✔ Complete     → every level is FULL, except maybe the last one,
 *                   and the last level is filled LEFT to RIGHT
 *
 *        ✔ COMPLETE                 ✘ NOT COMPLETE        ✘ NOT COMPLETE
 *
 *            1                          1                     1
 *          /   \                      /   \                 /   \
 *         2     3                    2     3               2     3
 *        / \   /                    / \     \                   / \
 *       4   5 6                    4   5     7                 6   7
 *                                  (gap at 6)              (left side empty)
 *
 *  ✔ Why do we need this shape?
 *        Because a complete tree has NO gaps, so it fits PERFECTLY
 *        into an array. And its height is always log2(N) → fast.
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  RULE 2 — HEAP ORDER (MAX-HEAP and MIN-HEAP)                         ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        MAX-HEAP  (parent >= child)       MIN-HEAP  (parent <= child)
 *
 *                 50  ◄── biggest                   10  ◄── smallest
 *               /    \                            /    \
 *             30      40                        20      15
 *            /  \    /                         /  \    /
 *          10   20  35                       30   25  40
 *
 *  ✔ Max-heap  → root = MAXIMUM of all elements
 *  ✔ Min-heap  → root = MINIMUM of all elements
 *  ⚠ Siblings have NO order. In the max-heap above, 30 < 40 on the
 *    right side, and that is totally fine.
 *  ⚠ A heap is NOT a Binary Search Tree (BST). In a BST, left < root <
 *    right. In a heap, only parent vs child matters.
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  ARRAY FORM OF A HEAP  (the most important idea)                     ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ We number the nodes level by level, left to right, starting at 0
 *    and put them in an array in that order.
 *
 *                   [0]50
 *                 /       \
 *            [1]30         [2]40
 *            /    \        /
 *        [3]10  [4]20  [5]35
 *
 *        index :   0    1    2    3    4    5
 *                ┌────┬────┬────┬────┬────┬────┐
 *        array : │ 50 │ 30 │ 40 │ 10 │ 20 │ 35 │
 *                └────┴────┴────┴────┴────┴────┘
 *
 *  ✔ Index formulas (0-based)  — remember these!
 *
 *        parent(i)      = (i - 1) / 2
 *        left child(i)  = 2 * i + 1
 *        right child(i) = 2 * i + 2
 *
 *        example: i = 1 (value 30)
 *              parent = (1-1)/2 = 0  → 50
 *              left   = 2*1+1   = 3  → 10
 *              right  = 2*1+2   = 4  → 20
 *
 *  ✔ Index formulas (1-based, some books use this)
 *        parent(i) = i / 2,   left(i) = 2*i,   right(i) = 2*i + 1
 *
 *  ✔ Other useful facts (N = number of elements)
 *        leaf nodes      → index N/2  to  N-1
 *        last non-leaf   → index N/2 - 1
 *        height of heap  → floor(log2(N))
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   4)  ALL OPERATIONS + TIME COMPLEXITY                                    ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   OPERATION                 HOW                           TIME
 *   ────────────────────────  ────────────────────────────  ──────────
 *   peek / top                return arr[0]                 O(1)
 *   insert (push)             add at end, heapify UP        O(log N)
 *   delete top (pop)          last → root, heapify DOWN     O(log N)
 *   build heap from array     heapify DOWN from N/2-1 to 0  O(N)
 *   heap sort                 build + N times delete top    O(N log N)
 *   search any value          check every element           O(N)
 *   delete any value          find O(N) + fix O(log N)      O(N)
 *
 *  ✔ Space: O(N) for the array. Heap sort itself is O(1) extra.
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   5)  WHY USE A HEAP?                                                     ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ When you need the MAX or MIN again and again, while elements
 *    keep getting ADDED and REMOVED.
 *
 *   DATA STRUCTURE        GET MAX    INSERT     REMOVE MAX
 *   ────────────────────  ─────────  ─────────  ──────────────
 *   unsorted array        O(N)       O(1)       O(N)
 *   sorted array          O(1)       O(N)       O(1)
 *   balanced BST / set    O(log N)   O(log N)   O(log N)
 *   HEAP                  O(1)       O(log N)   O(log N)
 *
 *  ✔ Heap = best balance of all three
 *  ✔ Faster than set in practice (array → cache friendly, no pointers)
 *  ✔ Build from N elements in O(N) (sorting would take O(N log N))
 *  ✔ Easy in C++: std::priority_queue is a ready-made heap
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   6)  WHERE TO USE A HEAP  (use cases)                                    ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Priority scheduling   → OS picks the highest-priority process,
 *                            hospital ER treats the most serious first
 *  ✔ Top-K problems        → top 10 products, k largest scores,
 *                            k closest restaurants
 *  ✔ Merge K sorted lists  → merging sorted log files from k servers
 *  ✔ Running median        → median of a live stream of prices
 *  ✔ Graph algorithms      → Dijkstra (Google Maps), Prim (cheapest
 *                            cable network), A* (game path finding)
 *  ✔ Event simulation      → always process the EARLIEST event next
 *  ✔ Heap sort             → O(N log N) sort with O(1) extra memory
 *  ✔ Data compression      → Huffman coding (zip files)
 *  ✔ Timers / job queues   → run the job whose time comes first
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   7)  WHERE NOT TO USE A HEAP                                             ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✘ You need to SEARCH for any value       → use set / unordered_set
 *  ✘ You need ALL elements in sorted order
 *    at every moment (print sorted anytime) → use set / sorted vector
 *  ✘ You need BOTH min and max together     → use multiset (or 2 heaps)
 *  ✘ You need the kth element many times
 *    with random k                          → use sorted array / tree
 *  ✘ You need to delete / update ANY
 *    element quickly                        → use set (or indexed heap)
 *  ✘ Data does not change, only one query   → just sort once, or use
 *                                             nth_element() O(N)
 *  ✘ You need FIFO order (first come first
 *    served)                                → use queue
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   8)  HEAP vs BST vs SORTED ARRAY — quick choice                          ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   NEED                                       CHOOSE
 *   ─────────────────────────────────────────  ─────────────────────
 *   only max (or only min), many add/remove    heap / priority_queue
 *   max AND min, search, delete any            set / multiset
 *   static data, many queries                  sorted vector
 *   kth largest once                           nth_element / heap
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   9)  TYPES OF HEAPS  (just names for now)                                ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Binary heap      → what we learn here (2 children per node)
 *  ✔ d-ary heap       → d children per node (shorter tree)
 *  ✔ Binomial heap    → fast merge of two heaps
 *  ✔ Fibonacci heap   → very fast decrease-key (theory, Dijkstra)
 *  ✔ Min-max heap     → min and max both in O(1)
 *  ⚠ "Heap memory" (new / delete) has NOTHING to do with this heap.
 *    Same name, different thing.
 */


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Array form ->  index formulas on a real heap
│  ✔ parent = (i-1)/2,  left = 2i+1,  right = 2i+2
│  ✔ We print every node with its parent and children
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {

    vector<int> heap = {50, 30, 40, 10, 20, 35};    // a max-heap
    int n = heap.size();

    for (int i = 0; i < n; i++) {
        cout << "i=" << i << " val=" << heap[i];
        if (i > 0) cout << " parent=" << heap[(i - 1) / 2];
        int l = 2 * i + 1, r = 2 * i + 2;
        if (l < n) cout << " left=" << heap[l];
        if (r < n) cout << " right=" << heap[r];
        cout << endl;
    }
    // i=0 val=50 left=30 right=40
    // i=1 val=30 parent=50 left=10 right=20
    // i=2 val=40 parent=50 left=35
    // i=3 val=10 parent=30
    // i=4 val=20 parent=30
    // i=5 val=35 parent=40

    cout << "last non-leaf index = " << n / 2 - 1 << endl;  // 2
    cout << "first leaf index    = " << n / 2 << endl;      // 3

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Max-heap or min-heap? ->  check the heap rule for every parent
│  ✔ Only parents (index 0 .. N/2-1) need to be checked
│  ✔ Time: O(N)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

bool isMaxHeap(const vector<int>& a) {
    int n = a.size();
    for (int i = 0; i <= n / 2 - 1; i++) {
        int l = 2 * i + 1, r = 2 * i + 2;
        if (l < n && a[i] < a[l]) return false;    // child bigger
        if (r < n && a[i] < a[r]) return false;
    }
    return true;
}

bool isMinHeap(const vector<int>& a) {
    int n = a.size();
    for (int i = 0; i <= n / 2 - 1; i++) {
        int l = 2 * i + 1, r = 2 * i + 2;
        if (l < n && a[i] > a[l]) return false;    // child smaller
        if (r < n && a[i] > a[r]) return false;
    }
    return true;
}

int main() {

    vector<int> a = {50, 30, 40, 10, 20, 35};
    vector<int> b = {10, 20, 15, 30, 25, 40};
    vector<int> c = {10, 50, 20, 5};

    cout << boolalpha;
    cout << isMaxHeap(a) << " " << isMinHeap(a) << endl;   // true false
    cout << isMaxHeap(b) << " " << isMinHeap(b) << endl;   // false true
    cout << isMaxHeap(c) << " " << isMinHeap(c) << endl;   // false false

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Height of a heap ->  floor(log2(N))
│  ✔ This is why insert / delete are O(log N): they walk one path
│    from root to leaf, and that path has only log2(N) steps
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <cmath>
using namespace std;

int main() {

    int sizes[] = {1, 7, 15, 1000, 1000000};

    for (int n : sizes) {
        int h = (int)floor(log2(n));
        cout << "N = " << n << "  height = " << h << endl;
    }
    // N = 1  height = 0
    // N = 7  height = 2
    // N = 15  height = 3
    // N = 1000  height = 9
    // N = 1000000  height = 19   <- 10 lakh items, only ~20 steps!

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Why use a heap? ->  hospital emergency room
│  ✔ Patients arrive in any order, the most serious one goes first
│  ✔ std::priority_queue is a ready-made max-heap (more in file 04)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <queue>
#include <string>
using namespace std;

int main() {

    // pair = {severity, name}  → biggest severity on top
    priority_queue<pair<int, string>> er;

    er.push({3, "Aman"});       // small injury
    er.push({9, "Riya"});       // heart attack
    er.push({5, "Karan"});      // broken arm
    er.push({7, "Neha"});       // high fever

    while (!er.empty()) {
        cout << er.top().second << " (" << er.top().first << ")" << endl;
        er.pop();
    }
    // Riya (9)
    // Neha (7)
    // Karan (5)
    // Aman (3)

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Where NOT to use a heap ->  searching a value
│  ✔ A heap is not sorted, so to find a value you must check all
│    elements  → O(N).  A set finds it in O(log N).
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <set>
#include <algorithm>
using namespace std;

int main() {

    vector<int> heap = {50, 30, 40, 10, 20, 35};    // max-heap
    set<int> st(heap.begin(), heap.end());

    // heap: linear search, O(N)
    bool inHeap = find(heap.begin(), heap.end(), 20) != heap.end();

    // set: binary search tree, O(log N)
    bool inSet = st.count(20);

    cout << boolalpha << inHeap << " " << inSet << endl;    // true true

    // set can also give min AND max, a heap gives only one of them
    cout << *st.begin() << " " << *st.rbegin() << endl;     // 10 50

    return 0;
}
