/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                              ADVANCED HEAPS                               ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Why this file?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ priority_queue can NOT delete or change a random element
 *  ✔ Some problems need exactly that (Dijkstra, sliding window
 *    median, task updates). This file shows the tricks.
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  TOPICS IN THIS FILE                                                 ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   TOPIC                    PROBLEM IT SOLVES
 *   ───────────────────────  ─────────────────────────────────────────
 *   lazy deletion            remove ANY value from a priority_queue
 *   set as a heap            min + max + delete any, all O(log N)
 *   indexed heap             change priority of an item (decrease-key)
 *   Dijkstra "skip stale"    lazy decrease-key with priority_queue
 *   d-ary heap               shorter tree → faster push
 *   merge two heaps          join two priority queues
 *   other heaps (theory)     binomial, fibonacci, leftist, pairing
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  LAZY DELETION  —  idea                                              ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ We can't reach inside the pq. So we only NOTE the value to delete
 *    in a "to-delete" map. When that value comes to the TOP, we pop it
 *    then.
 *
 *        heap: 9 7 5 3        delete(7) → toDelete{7:1}
 *        top() → 9 (fine)     pop() → top is 7 → it's in toDelete → pop
 *                                     again → top is 5
 *
 *  ✔ Each element is pushed and popped once → still O(log N) average
 *  ⚠ size() of the pq is wrong now → keep your own counter
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  INDEXED HEAP  —  idea                                               ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Keep pos[id] = where item 'id' sits in the heap array.
 *  ✔ To change the key of id: change it, then heapifyUp or heapifyDown
 *    from pos[id]. Every swap also updates pos[].
 *
 *        heap : [ (2,B) (5,A) (9,C) ]       pos: A→1  B→0  C→2
 *        decreaseKey(C, 1) → C moves up to the root
 *        heap : [ (1,C) (5,A) (2,B) ]       pos: A→1  B→2  C→0
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   4)  d-ARY HEAP                                                          ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Each node has d children instead of 2
 *        parent(i) = (i - 1) / d
 *        child k of i = d * i + k     (k = 1 .. d)
 *  ✔ Height = log_d(N) → push is faster, pop checks d children
 *  ✔ Good when push / decrease-key happen much more than pop
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   5)  OTHER HEAPS  (only theory, rarely coded)                            ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   HEAP          INSERT    GET MIN   POP MIN    DECREASE   MERGE
 *   ────────────  ────────  ────────  ─────────  ─────────  ────────
 *   binary        log N     1         log N      log N      N
 *   binomial      1 (avg)   log N     log N      log N      log N
 *   fibonacci     1         1         log N avg  1 avg      1
 *   pairing       1         1         log N avg  ~log N     1
 *   leftist       log N     1         log N      log N      log N
 *
 *  ✔ For interviews and contests: binary heap (priority_queue) is
 *    enough 99% of the time.
 */


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Lazy deletion ->  delete any value from a priority_queue
│  ✔ toDelete[x]++ now, actually pop it when it reaches the top
│  ✔ Used in: sliding window median, stock price fluctuation
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <queue>
#include <unordered_map>
using namespace std;

class LazyMaxHeap {
    priority_queue<int> pq;
    unordered_map<int, int> toDelete;
    int count = 0;

    void clean() {                          // drop deleted tops
        while (!pq.empty() && toDelete[pq.top()] > 0) {
            toDelete[pq.top()]--;
            pq.pop();
        }
    }

public:
    void push(int x) { pq.push(x); count++; }
    void erase(int x) { toDelete[x]++; count--; }   // x must exist
    int top() { clean(); return pq.top(); }
    void pop() { clean(); pq.pop(); count--; }
    int size() const { return count; }
};

int main() {

    LazyMaxHeap h;
    for (int x : {9, 7, 5, 3}) h.push(x);

    h.erase(9);
    cout << h.top() << endl;                // 7
    h.erase(5);
    h.pop();                                // removes 7
    cout << h.top() << " " << h.size() << endl;   // 3 1

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  set / multiset as a heap ->  multiset<int> ms;
│  ✔ min = *begin(), max = *rbegin(), erase any value → all O(log N)
│  ✔ Use when you need min AND max, or delete any element
│  ⚠ Slower than priority_queue by a constant (tree nodes, pointers)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <set>
using namespace std;

int main() {

    multiset<int> ms = {40, 10, 30, 10, 50};

    cout << *ms.begin() << " " << *ms.rbegin() << endl;  // 10 50

    ms.erase(ms.find(10));                  // delete ONE copy of 10
    ms.erase(prev(ms.end()));               // delete the max
    ms.erase(ms.find(30));                  // delete any value

    for (int x : ms) cout << x << " ";      // 10 40
    cout << endl;

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Indexed min-heap ->  decreaseKey(id, newKey) in O(log N)
│  ✔ pos[id] tells where item id is in the heap array
│  ✔ Used in: Dijkstra / Prim (textbook version), task schedulers
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
using namespace std;

class IndexedMinHeap {
    vector<int> heap;                       // heap of ids
    vector<int> key;                        // key[id]
    vector<int> pos;                        // pos[id] (-1 = not in)

    bool less_(int i, int j) { return key[heap[i]] < key[heap[j]]; }

    void swapNodes(int i, int j) {
        swap(heap[i], heap[j]);
        pos[heap[i]] = i;
        pos[heap[j]] = j;
    }

    void up(int i) {
        while (i > 0 && less_(i, (i - 1) / 2)) {
            swapNodes(i, (i - 1) / 2);
            i = (i - 1) / 2;
        }
    }

    void down(int i) {
        int n = heap.size();
        while (true) {
            int s = i, l = 2 * i + 1, r = 2 * i + 2;
            if (l < n && less_(l, s)) s = l;
            if (r < n && less_(r, s)) s = r;
            if (s == i) break;
            swapNodes(i, s);
            i = s;
        }
    }

public:
    IndexedMinHeap(int maxId) : key(maxId), pos(maxId, -1) {}

    void push(int id, int k) {
        key[id] = k;
        heap.push_back(id);
        pos[id] = heap.size() - 1;
        up(pos[id]);
    }

    void changeKey(int id, int k) {
        int old = key[id];
        key[id] = k;
        if (k < old) up(pos[id]);
        else down(pos[id]);
    }

    int topId() const { return heap[0]; }
    int topKey() const { return key[heap[0]]; }

    void pop() {
        int id = heap[0];
        swapNodes(0, heap.size() - 1);
        heap.pop_back();
        pos[id] = -1;
        if (!heap.empty()) down(0);
    }

    bool empty() const { return heap.empty(); }
};

int main() {

    // ids 0=A, 1=B, 2=C
    string names = "ABC";
    IndexedMinHeap h(3);
    h.push(0, 5); h.push(1, 2); h.push(2, 9);
    cout << names[h.topId()] << endl;       // B

    h.changeKey(2, 1);                      // C becomes most urgent
    cout << names[h.topId()] << endl;       // C

    h.changeKey(2, 20);                     // C not urgent anymore
    while (!h.empty()) {
        cout << names[h.topId()] << h.topKey() << " ";   // B2 A5 C20
        h.pop();
    }
    cout << endl;

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Lazy decrease-key (Dijkstra trick) ->  push the new pair, skip stale
│  ✔ Instead of changing a key, push {newKey, id} again
│  ✔ When popped, if key != best[id], it is old → skip it
│  ✔ Simple and fast. This is how most people code Dijkstra.
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <queue>
#include <vector>
#include <functional>
using namespace std;

int main() {

    using P = pair<int, int>;               // {key, id}
    vector<int> best = {5, 2, 9};           // current key of each id
    priority_queue<P, vector<P>, greater<P>> pq;
    for (int id = 0; id < 3; id++) pq.push({best[id], id});

    best[2] = 1;                            // decrease key of id 2
    pq.push({1, 2});                        // old {9,2} stays inside

    while (!pq.empty()) {
        auto [k, id] = pq.top();
        pq.pop();
        if (k != best[id]) {
            cout << "(skip stale " << id << ") ";
            continue;
        }
        cout << id << ":" << k << " ";
    }
    cout << endl;                           // 2:1 1:2 0:5 (skip stale 2)

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  d-ary heap ->  each node has d children
│  ✔ parent = (i-1)/d,  children = d*i+1 .. d*i+d
│  ✔ d = 2 is the normal binary heap
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

class DaryMaxHeap {
    vector<int> h;
    int d;
public:
    DaryMaxHeap(int d) : d(d) {}

    void push(int x) {
        h.push_back(x);
        int i = h.size() - 1;
        while (i > 0 && h[i] > h[(i - 1) / d]) {
            swap(h[i], h[(i - 1) / d]);
            i = (i - 1) / d;
        }
    }

    void pop() {
        h[0] = h.back();
        h.pop_back();
        int i = 0, n = h.size();
        while (true) {
            int big = i;
            for (int k = 1; k <= d; k++) {
                int c = d * i + k;
                if (c < n && h[c] > h[big]) big = c;
            }
            if (big == i) break;
            swap(h[i], h[big]);
            i = big;
        }
    }

    int top() const { return h[0]; }
    bool empty() const { return h.empty(); }
};

int main() {

    DaryMaxHeap h(4);                       // 4-ary heap
    for (int x : {15, 3, 27, 8, 42, 19, 1}) h.push(x);

    while (!h.empty()) {
        cout << h.top() << " ";             // 42 27 19 15 8 3 1
        h.pop();
    }
    cout << endl;

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Merge two heaps ->  push the SMALLER one into the bigger one
│  ✔ Time O(M log(N+M)), M = size of smaller heap
│  ✔ Trick "small to large": always move the smaller heap
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <queue>
using namespace std;

void mergeInto(priority_queue<int>& a, priority_queue<int>& b) {
    if (a.size() < b.size()) a.swap(b);     // a is the bigger one
    while (!b.empty()) {
        a.push(b.top());
        b.pop();
    }
}

int main() {

    priority_queue<int> a, b;
    for (int x : {5, 1, 9}) a.push(x);
    for (int x : {7, 3}) b.push(x);

    mergeInto(a, b);
    cout << a.size() << " " << b.size() << endl;    // 5 0
    while (!a.empty()) {
        cout << a.top() << " ";             // 9 7 5 3 1
        a.pop();
    }
    cout << endl;

    return 0;
}
