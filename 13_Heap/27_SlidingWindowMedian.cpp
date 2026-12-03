/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                        27.  SLIDING WINDOW MEDIAN                         ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Two heaps + lazy deletion   Source : LeetCode 480
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ For every window of size k (moving 1 step at a time), return the
 *    median of that window
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        Input  : nums = [1, 3, -1, -3, 5, 3, 6, 7],  k = 3
 *        Output : [1, -1, -1, 3, 5, 6]
 *
 *        window          sorted          median
 *        [1  3 -1]       -1  1  3         1
 *        [3 -1 -3]       -3 -1  3        -1
 *        [-1 -3  5]      -3 -1  5        -1
 *        [-3  5  3]      -3  3  5         3
 *        [5  3  6]        3  5  6         5
 *        [3  6  7]        3  6  7         6
 *
 *  How to identify  (WHY HEAP?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal : "median" + numbers keep coming (window moves)
 *  ✔ Reason : same as file 26 → two heaps (max-heap left half, min-heap
 *    right half). NEW problem: the number that LEAVES the window must
 *    be removed, but a heap can only remove its top.
 *  ✔ Fix 1 : lazy deletion → remember "delete x later", and really pop
 *    it only when it reaches a top (see 06_AdvancedHeaps.cpp)
 *  ✔ Fix 2 : use multiset as a "heap that can delete anything"
 *  ✔ Which heap? max-heap + min-heap (or two multisets)
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME              SPACE
 *   ───────────────────────────────  ────────────────  ──────
 *   1. sort every window             O(N k log k)      O(k)
 *   2. two multisets                 O(N log k)        O(k)
 *   3. two heaps + lazy deletion     O(N log N)        O(N)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Brute force ->  copy each window, sort, take the middle
│  ✔ Time O(N * k log k)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

vector<double> medians(const vector<int>& a, int k) {
    vector<double> res;
    for (int i = 0; i + k <= (int)a.size(); i++) {
        vector<int> w(a.begin() + i, a.begin() + i + k);
        sort(w.begin(), w.end());
        if (k % 2) res.push_back(w[k / 2]);
        else res.push_back(((double)w[k / 2 - 1] + w[k / 2]) / 2.0);
    }
    return res;
}

int main() {

    for (double m : medians({1, 3, -1, -3, 5, 3, 6, 7}, 3))
        cout << m << " ";                   // 1 -1 -1 3 5 6
    cout << endl;

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Two multisets ->  lo (small half), hi (big half), erase any value
│  ✔ multiset = sorted, so *lo.rbegin() is the max of lo (like a
│    max-heap top) and *hi.begin() is the min of hi (min-heap top)
│  ✔ Time O(N log k)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <set>
using namespace std;

vector<double> medians(const vector<int>& a, int k) {
    multiset<int> lo, hi;
    vector<double> res;

    auto balance = [&]() {
        while (lo.size() > hi.size() + 1) {         // lo too big
            hi.insert(*lo.rbegin());
            lo.erase(prev(lo.end()));
        }
        while (hi.size() > lo.size()) {             // hi too big
            lo.insert(*hi.begin());
            hi.erase(hi.begin());
        }
    };

    for (int i = 0; i < (int)a.size(); i++) {
        if (lo.empty() || a[i] <= *lo.rbegin()) lo.insert(a[i]);
        else hi.insert(a[i]);

        if (i >= k) {                               // remove a[i-k]
            int out = a[i - k];
            if (lo.count(out) && out <= *lo.rbegin())
                lo.erase(lo.find(out));
            else
                hi.erase(hi.find(out));
        }
        balance();

        if (i >= k - 1) {
            if (k % 2) res.push_back(*lo.rbegin());
            else res.push_back(((double)*lo.rbegin() + *hi.begin()) / 2);
        }
    }
    return res;
}

int main() {

    for (double m : medians({1, 3, -1, -3, 5, 3, 6, 7}, 3))
        cout << m << " ";                   // 1 -1 -1 3 5 6
    cout << endl;

    for (double m : medians({1, 2, 3, 4, 2, 3, 1, 4, 2}, 4))
        cout << m << " ";                   // 2.5 2.5 3 2.5 2.5 2.5
    cout << endl;

    return 0;
}


/*
┌── Approach 3 ─────────────────────────────────────────────────────────────┐
│  Two heaps + lazy deletion (pure heap answer) ->  delayed[x]++
│  ✔ smallSize / largeSize count only the VALID elements
│  ✔ prune() pops tops that were marked as deleted
│  ✔ Time O(N log N), Space O(N)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <queue>
#include <unordered_map>
#include <functional>
using namespace std;

class DualHeap {
    priority_queue<int> small;                              // max-heap
    priority_queue<int, vector<int>, greater<int>> large;   // min-heap
    unordered_map<int, int> delayed;
    int smallSize = 0, largeSize = 0;

    template <class H>
    void prune(H& h) {
        while (!h.empty() && delayed[h.top()] > 0) {
            delayed[h.top()]--;
            h.pop();
        }
    }

    void balance() {
        if (smallSize > largeSize + 1) {
            large.push(small.top()); small.pop();
            smallSize--; largeSize++;
            prune(small);
        } else if (smallSize < largeSize) {
            small.push(large.top()); large.pop();
            smallSize++; largeSize--;
            prune(large);
        }
    }

public:
    void insert(int x) {
        if (small.empty() || x <= small.top()) { small.push(x); smallSize++; }
        else { large.push(x); largeSize++; }
        balance();
    }

    void erase(int x) {
        delayed[x]++;
        if (x <= small.top()) {
            smallSize--;
            if (x == small.top()) prune(small);
        } else {
            largeSize--;
            if (!large.empty() && x == large.top()) prune(large);
        }
        balance();
    }

    double median(int k) {
        if (k % 2) return small.top();
        return ((double)small.top() + large.top()) / 2.0;
    }
};

vector<double> medians(const vector<int>& a, int k) {
    DualHeap dh;
    vector<double> res;
    for (int i = 0; i < k; i++) dh.insert(a[i]);
    res.push_back(dh.median(k));
    for (int i = k; i < (int)a.size(); i++) {
        dh.insert(a[i]);
        dh.erase(a[i - k]);
        res.push_back(dh.median(k));
    }
    return res;
}

int main() {

    for (double m : medians({1, 3, -1, -3, 5, 3, 6, 7}, 3))
        cout << m << " ";                   // 1 -1 -1 3 5 6
    cout << endl;

    for (double m : medians({1, 2, 3, 4, 2, 3, 1, 4, 2}, 4))
        cout << m << " ";                   // 2.5 2.5 3 2.5 2.5 2.5
    cout << endl;

    return 0;
}
