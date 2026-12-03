/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                   HEAP WITH STL  —  std::priority_queue                   ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  What is priority_queue?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ A ready-made BINARY HEAP from the STL (header <queue>)
 *  ✔ Inside: a vector + push_heap / pop_heap (exactly file 02)
 *  ✔ Default = MAX-heap (biggest on top)
 *  ✔ You can only see the TOP. No iterators, no search, no index.
 *
 *  Header & Syntax
 *  ────────────────────────────────────────────────────────────────────────────
 *        #include <queue>
 *        priority_queue<int> pq;                               // max
 *        priority_queue<int, vector<int>, greater<int>> pq;    // min
 *        priority_queue<T, vector<T>, Compare> pq;             // custom
 *        priority_queue<int> pq(v.begin(), v.end());           // O(N)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  ALL FUNCTIONS                                                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   ACCESS
 *   ────────
 *   top()             ─► the highest-priority element        O(1)
 *
 *   CAPACITY
 *   ────────
 *   empty()           ─► true if no elements                 O(1)
 *   size()            ─► number of elements                  O(1)
 *
 *   MODIFIERS
 *   ────────
 *   push(x)           ─► add an element                      O(log N)
 *   emplace(args)     ─► build the element in place          O(log N)
 *   pop()             ─► remove the top (returns nothing)    O(log N)
 *   swap(other)       ─► swap contents with another pq       O(1)
 *
 *  ⚠ pop() does NOT return the value → read top() first
 *  ⚠ top() / pop() on an empty pq = undefined behaviour (crash)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  OUR CODE (file 02)  vs  STL                                         ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   FROM SCRATCH                     STL priority_queue
 *   ───────────────────────────────  ────────────────────────────────
 *   push + heapifyUp                 pq.push(x)
 *   arr[0]                           pq.top()
 *   last → root + heapifyDown        pq.pop()
 *   buildHeap(v)                     priority_queue<int> pq(b, e)
 *   flip > to <                      greater<int>
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  COMPARATOR RULE  (the confusing part)                               ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ comp(a, b) returns true  →  a has LOWER priority  →  a goes DOWN
 *
 *   COMPARATOR          comp(a,b)      TOP OF HEAP
 *   ──────────────────  ─────────────  ─────────────────
 *   less<T> (default)   a < b          the BIGGEST
 *   greater<T>          a > b          the SMALLEST
 *
 *  ⚠ Opposite feel from sort():
 *        sort(v, greater)        → descending (big first)
 *        pq with greater         → SMALLEST on top
 *  ✔ Easy trick: in the comparator, write the condition under which
 *    'a' should come out LATER.
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   4)  FOUR WAYS TO WRITE A CUSTOM ORDER                                   ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   WAY                    WHEN TO USE
 *   ─────────────────────  ───────────────────────────────────────
 *   greater<T> / less<T>   plain numbers / strings / pairs
 *   negate values (-x)     quick min-heap trick for numbers
 *   functor struct         reusable, cleanest for structs
 *   lambda + decltype      short one-off comparator
 *   operator< in struct    the struct has ONE natural order
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   5)  PAIRS IN A HEAP  (used in 80% of heap questions)                    ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ pair compares by .first, then by .second
 *  ✔ priority_queue<pair<int,int>>  → biggest .first on top
 *  ✔ Put the thing you sort by in .first:  {distance, node},
 *    {frequency, value}, {priority, taskId}
 */


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  Max-heap (default) ->  priority_queue<int> pq;
│  ✔ The biggest element is always on top
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <queue>
using namespace std;

int main() {

    priority_queue<int> pq;
    pq.push(30); pq.push(10); pq.push(50); pq.push(20);

    cout << pq.top() << endl;               // 50
    cout << pq.size() << endl;              // 4

    while (!pq.empty()) {
        cout << pq.top() << " ";            // 50 30 20 10
        pq.pop();
    }
    cout << endl;

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  Min-heap ->  priority_queue<int, vector<int>, greater<int>> pq;
│  ✔ The smallest element is always on top
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <queue>
#include <vector>
#include <functional>
using namespace std;

int main() {

    priority_queue<int, vector<int>, greater<int>> pq;
    pq.push(30); pq.push(10); pq.push(50); pq.push(20);

    while (!pq.empty()) {
        cout << pq.top() << " ";            // 10 20 30 50
        pq.pop();
    }
    cout << endl;

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  Min-heap trick ->  push(-x), and read -top()
│  ✔ Negate numbers to turn a max-heap into a min-heap
│  ⚠ Careful with INT_MIN (its negative overflows)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <queue>
using namespace std;

int main() {

    priority_queue<int> pq;
    for (int x : {30, 10, 50, 20}) pq.push(-x);

    while (!pq.empty()) {
        cout << -pq.top() << " ";           // 10 20 30 50
        pq.pop();
    }
    cout << endl;

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  Build from a vector ->  priority_queue<int> pq(v.begin(), v.end());
│  ✔ Builds the heap in O(N) (faster than N pushes = O(N log N))
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <queue>
#include <vector>
#include <functional>
using namespace std;

int main() {

    vector<int> v = {5, 1, 8, 3, 9, 2};

    priority_queue<int> maxPq(v.begin(), v.end());
    priority_queue<int, vector<int>, greater<int>> minPq(v.begin(), v.end());

    cout << maxPq.top() << " " << minPq.top() << endl;   // 9 1

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  push() / emplace() / pop() / top() ->  pq.push(x);  pq.emplace(args);
│                                         pq.pop();    pq.top();
│  ✔ emplace builds the element in place (no extra copy)
│  ✔ pop() removes only; read top() before it
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <queue>
#include <string>
using namespace std;

int main() {

    priority_queue<pair<int, string>> pq;
    pq.push({2, "low"});
    pq.emplace(9, "urgent");                // no braces needed
    pq.emplace(5, "normal");

    auto [pri, name] = pq.top();            // read first
    pq.pop();                               // then remove
    cout << pri << " " << name << endl;     // 9 urgent
    cout << pq.top().second << endl;        // normal

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  swap() / clear trick ->  pq1.swap(pq2);   pq = {};
│  ✔ There is no clear(). Assign an empty queue instead.
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <queue>
using namespace std;

int main() {

    priority_queue<int> a, b;
    a.push(1); a.push(2);
    b.push(100);

    a.swap(b);
    cout << a.top() << " " << b.top() << endl;    // 100 2

    b = {};                                 // clear
    cout << b.size() << endl;               // 0

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Pair in a heap ->  priority_queue<pair<int,int>>
│  ✔ Sorted by .first, ties broken by .second
│  ✔ Min-heap of pairs: greater<pair<int,int>>
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <queue>
#include <vector>
#include <functional>
using namespace std;

int main() {

    // {frequency, number}
    priority_queue<pair<int, int>> maxPq;
    maxPq.push({3, 7}); maxPq.push({5, 1}); maxPq.push({3, 9});

    while (!maxPq.empty()) {
        cout << maxPq.top().first << ":" << maxPq.top().second << " ";
        maxPq.pop();
    }
    cout << endl;                           // 5:1 3:9 3:7

    // {distance, city}  → nearest first
    using P = pair<int, int>;
    priority_queue<P, vector<P>, greater<P>> minPq;
    minPq.push({12, 4}); minPq.push({3, 2}); minPq.push({7, 1});
    cout << minPq.top().first << " km, city " << minPq.top().second;
    cout << endl;                           // 3 km, city 2

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Functor comparator ->  struct Cmp { bool operator()(a, b) const; };
│  ✔ Return true when a should come out LATER than b
│  ✔ Real-world: delivery orders, earliest deadline first
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <queue>
#include <vector>
#include <string>
using namespace std;

struct Order {
    string item;
    int deadline;                           // minutes from now
};

struct EarliestFirst {
    bool operator()(const Order& a, const Order& b) const {
        return a.deadline > b.deadline;     // bigger deadline → later
    }
};

int main() {

    priority_queue<Order, vector<Order>, EarliestFirst> pq;
    pq.push({"pizza", 30});
    pq.push({"medicine", 10});
    pq.push({"groceries", 60});

    while (!pq.empty()) {
        cout << pq.top().item << " ";       // medicine pizza groceries
        pq.pop();
    }
    cout << endl;

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Lambda comparator ->  auto cmp = [](a, b) { ... };
│                        priority_queue<T, vector<T>, decltype(cmp)> pq(cmp);
│  ✔ Pass cmp to the constructor (C++20 allows skipping it)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <queue>
#include <vector>
#include <string>
using namespace std;

int main() {

    // shortest word first, ties → alphabetical
    auto cmp = [](const string& a, const string& b) {
        if (a.size() != b.size()) return a.size() > b.size();
        return a > b;
    };
    priority_queue<string, vector<string>, decltype(cmp)> pq(cmp);

    for (string w : {"banana", "fig", "apple", "kiwi", "date"}) pq.push(w);

    while (!pq.empty()) {
        cout << pq.top() << " ";            // fig date kiwi apple banana
        pq.pop();
    }
    cout << endl;

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  operator< inside struct ->  bool operator<(const T& o) const;
│  ✔ priority_queue<T> uses less<T>, which calls operator<
│  ✔ Good when the struct has ONE natural order
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <queue>
#include <string>
using namespace std;

struct Player {
    string name;
    int score;
    bool operator<(const Player& o) const {
        return score < o.score;             // high score on top
    }
};

int main() {

    priority_queue<Player> board;
    board.push({"Asha", 820});
    board.push({"Vikram", 950});
    board.push({"Zoya", 700});

    cout << "Leader: " << board.top().name << endl;    // Leader: Vikram

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Top-K with priority_queue ->  min-heap of size K
│  ✔ Keep only K items. If size > K, pop the smallest.
│  ✔ Time O(N log K), space O(K). Pattern used in many questions.
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <queue>
#include <vector>
#include <functional>
using namespace std;

int main() {

    vector<int> sales = {120, 450, 80, 900, 300, 610, 50};
    int k = 3;

    priority_queue<int, vector<int>, greater<int>> pq;
    for (int s : sales) {
        pq.push(s);
        if ((int)pq.size() > k) pq.pop();   // remove the smallest
    }

    cout << "3rd best = " << pq.top() << endl;   // 3rd best = 450
    while (!pq.empty()) {
        cout << pq.top() << " ";                 // 450 610 900
        pq.pop();
    }
    cout << endl;

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Print a heap without losing it ->  pass a COPY
│  ✔ There are no iterators, so popping is the only way to see all
│  ✔ Pass by value → the original stays safe
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <queue>
using namespace std;

void show(priority_queue<int> pq) {         // copy
    while (!pq.empty()) {
        cout << pq.top() << " ";
        pq.pop();
    }
    cout << endl;
}

int main() {

    priority_queue<int> pq;
    for (int x : {4, 8, 1, 6}) pq.push(x);

    show(pq);                               // 8 6 4 1
    cout << pq.size() << endl;              // 4 (still full)

    return 0;
}
