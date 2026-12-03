/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                                 HEAP SORT                                 ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  What is Heap Sort?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ A sorting method that uses a MAX-HEAP built inside the same array
 *  ✔ Idea: the biggest element is always at index 0. Swap it to the
 *    END, shrink the heap by 1, fix the root. Repeat.
 *  ✔ Time  : O(N log N) in ALL cases (best, average, worst)
 *  ✔ Space : O(1) extra  → sorts in place
 *  ⚠ NOT stable (equal elements may change their order)
 *
 *  Two phases
 *  ────────────────────────────────────────────────────────────────────────────
 *        PHASE 1 : build a max-heap from the array        O(N)
 *        PHASE 2 : N-1 times:                              O(N log N)
 *                    swap(arr[0], arr[end])   → max goes to the end
 *                    heapifyDown(0) on arr[0 .. end-1]
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  DRY RUN on [4, 10, 3, 5, 1]                                         ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  PHASE 1 — build max-heap  →  [10, 5, 3, 4, 1]
 *
 *             10
 *           /    \
 *          5      3
 *         / \
 *        4   1
 *
 *  PHASE 2 — the "|" separates heap part | sorted part
 *
 *   step  swap root with end    after heapifyDown        array
 *   ────  ────────────────────  ───────────────────────  ──────────────────
 *    1    10 <-> 1              1 sinks: 5, 4 go up       5 4 3 1 | 10
 *    2     5 <-> 1              1 sinks: 4 goes up        4 1 3 | 5 10
 *    3     4 <-> 3              3 stays                   3 1 | 4 5 10
 *    4     3 <-> 1              only 1 left               1 | 3 4 5 10
 *
 *   result: [1, 3, 4, 5, 10]
 *
 *  ✔ Picture: the heap part shrinks from the left, the sorted part
 *    grows from the right.
 *
 *        [ heap heap heap heap | sorted sorted ]
 *          ▲ max here            ▲ biggest ones end up here
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  HEAP SORT vs OTHER SORTS                                            ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   SORT           BEST        AVERAGE     WORST       SPACE     STABLE
 *   ─────────────  ──────────  ──────────  ──────────  ────────  ──────
 *   Heap sort      N log N     N log N     N log N     O(1)      no
 *   Merge sort     N log N     N log N     N log N     O(N)      yes
 *   Quick sort     N log N     N log N     N^2         O(log N)  no
 *   std::sort      N log N     N log N     N log N     O(log N)  no
 *
 *  ✔ Use heap sort when: memory is very tight AND you need a
 *    guaranteed O(N log N) (no N^2 worst case)
 *  ✔ std::sort (introsort) actually switches to HEAP SORT when quick
 *    sort goes too deep → that is how it avoids N^2
 *  ✘ Don't use when you need a stable sort → use stable_sort
 *  ✘ In practice it is slower than quick sort (jumps around memory)
 *
 *  ✔ Ascending  → use a MAX-heap (max goes to the end)
 *  ✔ Descending → use a MIN-heap (min goes to the end)
 */


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Heap sort (ascending) ->  void heapSort(vector<int>& a);
│  ✔ Build max-heap, then move the max to the end again and again
│  ✔ Time O(N log N), extra space O(1)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

void heapifyDown(vector<int>& a, int i, int n) {
    while (true) {
        int big = i, l = 2 * i + 1, r = 2 * i + 2;
        if (l < n && a[l] > a[big]) big = l;
        if (r < n && a[r] > a[big]) big = r;
        if (big == i) break;
        swap(a[i], a[big]);
        i = big;
    }
}

void heapSort(vector<int>& a) {
    int n = a.size();
    for (int i = n / 2 - 1; i >= 0; i--)    // phase 1: build heap
        heapifyDown(a, i, n);
    for (int end = n - 1; end > 0; end--) {  // phase 2
        swap(a[0], a[end]);                  // max to the end
        heapifyDown(a, 0, end);              // heap size = end
    }
}

int main() {

    vector<int> a = {4, 10, 3, 5, 1};
    heapSort(a);
    for (int x : a) cout << x << " ";       // 1 3 4 5 10
    cout << endl;

    vector<int> prices = {499, 99, 1299, 299, 99, 799};
    heapSort(prices);
    for (int x : prices) cout << x << " ";  // 99 99 299 499 799 1299
    cout << endl;

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Heap sort with steps printed ->  see the heap shrink
│  ✔ Prints the array after every swap + heapifyDown
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

void heapifyDown(vector<int>& a, int i, int n) {
    while (true) {
        int big = i, l = 2 * i + 1, r = 2 * i + 2;
        if (l < n && a[l] > a[big]) big = l;
        if (r < n && a[r] > a[big]) big = r;
        if (big == i) break;
        swap(a[i], a[big]);
        i = big;
    }
}

void show(const vector<int>& a, int heapSize) {
    for (int i = 0; i < (int)a.size(); i++) {
        if (i == heapSize) cout << "| ";
        cout << a[i] << " ";
    }
    cout << endl;
}

int main() {

    vector<int> a = {4, 10, 3, 5, 1};
    int n = a.size();

    for (int i = n / 2 - 1; i >= 0; i--) heapifyDown(a, i, n);
    cout << "heap : "; show(a, n);          // heap : 10 5 3 4 1

    for (int end = n - 1; end > 0; end--) {
        swap(a[0], a[end]);
        heapifyDown(a, 0, end);
        cout << "step : "; show(a, end);
    }
    // step : 5 4 3 1 | 10
    // step : 4 1 3 | 5 10
    // step : 3 1 | 4 5 10
    // step : 1 | 3 4 5 10

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Heap sort (descending) ->  use a MIN-heap
│  ✔ The smallest goes to the end each time → big ones stay in front
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

void heapifyDownMin(vector<int>& a, int i, int n) {
    while (true) {
        int sm = i, l = 2 * i + 1, r = 2 * i + 2;
        if (l < n && a[l] < a[sm]) sm = l;
        if (r < n && a[r] < a[sm]) sm = r;
        if (sm == i) break;
        swap(a[i], a[sm]);
        i = sm;
    }
}

int main() {

    vector<int> score = {72, 95, 40, 88, 61};
    int n = score.size();

    for (int i = n / 2 - 1; i >= 0; i--) heapifyDownMin(score, i, n);
    for (int end = n - 1; end > 0; end--) {
        swap(score[0], score[end]);
        heapifyDownMin(score, 0, end);
    }

    for (int x : score) cout << x << " ";   // 95 88 72 61 40
    cout << endl;

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Heap sort with STL ->  make_heap() + sort_heap()
│  ✔ Same algorithm, ready-made in <algorithm>
│  ✔ greater<int>() in BOTH calls → descending
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
#include <functional>
using namespace std;

int main() {

    vector<int> a = {4, 10, 3, 5, 1};
    make_heap(a.begin(), a.end());          // phase 1
    sort_heap(a.begin(), a.end());          // phase 2
    for (int x : a) cout << x << " ";       // 1 3 4 5 10
    cout << endl;

    vector<int> b = {4, 10, 3, 5, 1};
    make_heap(b.begin(), b.end(), greater<int>());
    sort_heap(b.begin(), b.end(), greater<int>());
    for (int x : b) cout << x << " ";       // 10 5 4 3 1
    cout << endl;

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Heap sort with priority_queue ->  easy but uses O(N) extra space
│  ✔ Push everything, then pop one by one
│  ⚠ Not in place: the queue keeps its own copy of the data
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <queue>
#include <functional>
using namespace std;

int main() {

    vector<int> a = {4, 10, 3, 5, 1};
    priority_queue<int, vector<int>, greater<int>> pq(a.begin(), a.end());

    vector<int> sorted;
    while (!pq.empty()) {
        sorted.push_back(pq.top());
        pq.pop();
    }
    for (int x : sorted) cout << x << " ";  // 1 3 4 5 10
    cout << endl;

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Heap sort is NOT stable ->  equal keys may swap order
│  ✔ Sort students by marks. B and C both have 70.
│  ✔ stable_sort keeps the input order (B before C), heap sort does not
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

struct Student { string name; int marks; };

int main() {

    vector<Student> v = {{"A", 80}, {"B", 70}, {"C", 70}};
    auto byMarks = [](const Student& x, const Student& y) {
        return x.marks < y.marks;
    };

    vector<Student> h = v;
    make_heap(h.begin(), h.end(), byMarks);
    sort_heap(h.begin(), h.end(), byMarks);
    for (auto& s : h) cout << s.name << s.marks << " ";
    cout << endl;                           // C70 B70 A80  <- order changed

    vector<Student> st = v;
    stable_sort(st.begin(), st.end(), byMarks);
    for (auto& s : st) cout << s.name << s.marks << " ";
    cout << endl;                           // B70 C70 A80

    return 0;
}
