/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                20.  SORT A K-SORTED (NEARLY SORTED) ARRAY                 ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Sliding heap of size k+1    Source : GFG "Nearly sorted"
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Every element is at most k positions away from its sorted place.
 *    Sort the array.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        Input  : arr = [6, 5, 3, 2, 8, 10, 9],  k = 3
 *        Output : [2, 3, 5, 6, 8, 9, 10]
 *        (2 is at index 3, its real place is 0 → 3 steps away, OK)
 *
 *  How to identify  (WHY HEAP?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal : "nearly sorted" / "at most k away"
 *  ✔ Reason : the smallest element of the whole array MUST be inside
 *    the first k+1 elements. So keep a MIN-heap of only k+1 items,
 *    pop the min into place, push the next element. Repeat.
 *    We never need to look at more than k+1 items at once.
 *  ✔ Which heap? we place the smallest next → MIN-heap of size k+1
 *  ✔ Real-world: log lines that arrive a little out of order
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME              SPACE
 *   ───────────────────────────────  ────────────────  ──────
 *   1. normal sort                   O(N log N)        O(1)
 *   2. insertion sort                O(N * k)          O(1)
 *   3. min-heap of size k+1  (best)  O(N log k)        O(k)
 *
 *  Dry run of approach 3  (k = 3)
 *  ────────────────────────────────────────────────────────────────────────────
 *   window = first 4: [6, 5, 3, 2]  → heap [2, 3, 5, 6]
 *
 *   push next   heap (min first)     pop → place
 *   ─────────   ──────────────────   ───────────
 *       8       [2, 3, 5, 6, 8]      2
 *      10       [3, 5, 6, 8, 10]     3
 *       9       [5, 6, 8, 9, 10]     5
 *    (end)      empty the heap       6 8 9 10
 *   result: 2 3 5 6 8 9 10  ✔
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Normal sort ->  sort(a.begin(), a.end());
│  ✔ Time O(N log N). Ignores the "k" hint.
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {

    vector<int> a = {6, 5, 3, 2, 8, 10, 9};
    sort(a.begin(), a.end());
    for (int x : a) cout << x << " ";       // 2 3 5 6 8 9 10
    cout << endl;

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Insertion sort ->  each element moves at most k steps left
│  ✔ Time O(N * k). Good for tiny k, bad when k is big.
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

void insertionSort(vector<int>& a) {
    for (int i = 1; i < (int)a.size(); i++) {
        int key = a[i], j = i - 1;
        while (j >= 0 && a[j] > key) {      // at most k shifts
            a[j + 1] = a[j];
            j--;
        }
        a[j + 1] = key;
    }
}

int main() {

    vector<int> a = {6, 5, 3, 2, 8, 10, 9};
    insertionSort(a);
    for (int x : a) cout << x << " ";       // 2 3 5 6 8 9 10
    cout << endl;

    return 0;
}


/*
┌── Approach 3 ─────────────────────────────────────────────────────────────┐
│  Min-heap of size k+1 (BEST) ->  push, and once size > k pop the min
│  ✔ Time O(N log k), Space O(k)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <queue>
#include <functional>
using namespace std;

void sortKSorted(vector<int>& a, int k) {
    priority_queue<int, vector<int>, greater<int>> pq;
    int idx = 0;
    for (int x : a) {
        pq.push(x);
        if ((int)pq.size() > k) {           // heap has k+1 items
            a[idx++] = pq.top();
            pq.pop();
        }
    }
    while (!pq.empty()) {
        a[idx++] = pq.top();
        pq.pop();
    }
}

int main() {

    vector<int> a = {6, 5, 3, 2, 8, 10, 9};
    sortKSorted(a, 3);
    for (int x : a) cout << x << " ";       // 2 3 5 6 8 9 10
    cout << endl;

    // timestamps arriving at most 2 places late
    vector<int> t = {102, 101, 100, 104, 103, 105};
    sortKSorted(t, 2);
    for (int x : t) cout << x << " ";       // 100 101 102 103 104 105
    cout << endl;

    return 0;
}
