/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                     26.  FIND MEDIAN FROM DATA STREAM                     ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Two heaps                   Source : LeetCode 295
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Design a class: addNum(x) adds a number, findMedian() returns the
 *    median of ALL numbers added so far
 *  ✔ Median = middle value; for an even count, average of the 2 middle
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        addNum(1) addNum(2)  findMedian() → 1.5
 *        addNum(3)            findMedian() → 2
 *
 *  How to identify  (WHY HEAP?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal : "median" + "stream" (numbers keep coming)
 *  ✔ Reason : the median sits between the SMALLER half and the BIGGER
 *    half. We need:
 *        the BIGGEST of the small half   → MAX-heap  (left)
 *        the SMALLEST of the big half    → MIN-heap  (right)
 *    Both tops are always ready in O(1); insert is O(log N).
 *    Sorting again after every number would be O(N log N) each time.
 *  ✔ Which heap? TWO: max-heap (left half) + min-heap (right half)
 *
 *        left (max-heap)          right (min-heap)
 *        [ 1  2  3 ]   top=3  |  top=4   [ 4  5  6 ]
 *                         ▲ median is between these tops ▲
 *
 *  ✔ Rules we keep:
 *        1) every number in left <= every number in right
 *        2) left.size() == right.size()  OR  left has 1 more
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         addNum        findMedian   SPACE
 *   ───────────────────────────────  ────────────  ───────────  ─────
 *   1. keep sorted vector (insert)   O(N)          O(1)         O(N)
 *   2. two heaps  (best)             O(log N)      O(1)         O(N)
 *
 *  Dry run of approach 2   (stream 5, 15, 1, 3)
 *  ────────────────────────────────────────────────────────────────────────────
 *   add   left (max)     right (min)    median
 *   ───   ────────────   ────────────   ──────
 *    5    [5]            []             5
 *   15    [5]            [15]           (5+15)/2 = 10
 *    1    [5, 1]         [15]           5
 *    3    [3, 1]         [5, 15]        (3+5)/2 = 4
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Sorted vector ->  insert each number at its place (lower_bound)
│  ✔ addNum O(N) because of shifting, findMedian O(1)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

class MedianFinder {
    vector<int> v;
public:
    void addNum(int x) {
        v.insert(lower_bound(v.begin(), v.end(), x), x);
    }
    double findMedian() const {
        int n = v.size();
        if (n % 2) return v[n / 2];
        return (v[n / 2 - 1] + (double)v[n / 2]) / 2.0;
    }
};

int main() {

    MedianFinder mf;
    for (int x : {5, 15, 1, 3}) {
        mf.addNum(x);
        cout << mf.findMedian() << " ";     // 5 10 5 4
    }
    cout << endl;

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Two heaps (BEST) ->  left = max-heap, right = min-heap
│  ✔ Push to left, move left's top to right, fix sizes
│  ✔ addNum O(log N), findMedian O(1)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <queue>
#include <vector>
#include <functional>
using namespace std;

class MedianFinder {
    priority_queue<int> left;                               // max-heap
    priority_queue<int, vector<int>, greater<int>> right;   // min-heap
public:
    void addNum(int x) {
        left.push(x);
        right.push(left.top());             // biggest of left → right
        left.pop();
        if (right.size() > left.size()) {   // left keeps the extra one
            left.push(right.top());
            right.pop();
        }
    }
    double findMedian() const {
        if (left.size() > right.size()) return left.top();
        return (left.top() + (double)right.top()) / 2.0;
    }
};

int main() {

    MedianFinder mf;
    for (int x : {5, 15, 1, 3}) {
        mf.addNum(x);
        cout << mf.findMedian() << " ";     // 5 10 5 4
    }
    cout << endl;

    MedianFinder price;                     // live stock prices
    for (int p : {100, 102, 101, 99, 98}) price.addNum(p);
    cout << price.findMedian() << endl;     // 100

    return 0;
}
