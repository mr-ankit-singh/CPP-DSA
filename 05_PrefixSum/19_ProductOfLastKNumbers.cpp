/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                    19.  PRODUCT OF THE LAST K NUMBERS                     ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : prefix PRODUCT, reset on zero  Source : LeetCode 1352
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ add(num) appends a number (0..100). getProduct(k) returns the
 *    product of the last k numbers. Both should be O(1).
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        add 3, 0, 2, 5, 4
 *        getProduct(2) → 20      (5 × 4)
 *        getProduct(3) → 40      (2 × 5 × 4)
 *        getProduct(4) → 0       (includes the 0)
 *        add 8
 *        getProduct(2) → 32      (4 × 8)
 *
 *  How to identify  (WHY PREFIX PRODUCT?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "range product of the last k", streaming
 *  ✔ Reason  : like prefix sums, but with × and ÷:
 *        product(last k) = P[n] / P[n - k]
 *  ✔ Problem: a 0 makes every later prefix 0 and division impossible.
 *    Fix: when 0 arrives, RESET the list to [1]. If k reaches past the
 *    reset (k >= list size), the window contains that 0 → answer 0.
 *
 *        stream     P list (starts [1])        note
 *        ──────     ───────────────────────    ─────────────
 *        add 3      [1, 3]
 *        add 0      [1]                        reset
 *        add 2      [1, 2]
 *        add 5      [1, 2, 10]
 *        add 4      [1, 2, 10, 40]
 *        get(2)     40 / P[4-1-2] = 40 / 2 = 20 ✔
 *        get(4)     4 >= size 4 → crosses the 0 → 0 ✔
 *
 *  Approaches  (k = query size)
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         add     getProduct
 *   ───────────────────────────────  ──────  ──────────
 *   1. store all, multiply last k    O(1)    O(k)
 *   2. prefix products + reset       O(1)    O(1)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Multiply the last k each time
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

class ProductOfNumbers {
    vector<int> a;
public:
    void add(int x) { a.push_back(x); }
    long long getProduct(int k) {
        long long p = 1;
        for (int i = a.size() - k; i < (int)a.size(); i++) p *= a[i];
        return p;
    }
};

int main() {

    ProductOfNumbers p;
    for (int x : {3, 0, 2, 5, 4}) p.add(x);
    cout << p.getProduct(2) << " " << p.getProduct(3) << " " << p.getProduct(4);
    p.add(8);
    cout << " " << p.getProduct(2) << endl;        // 20 40 0 32

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Prefix products with reset on 0 (BEST)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

class ProductOfNumbers {
    vector<long long> P{1};
public:
    void add(int x) {
        if (x == 0) P = {1};                // everything before is useless
        else P.push_back(P.back() * x);
    }
    long long getProduct(int k) {
        int n = P.size();
        if (k >= n) return 0;               // window includes a 0
        return P[n - 1] / P[n - 1 - k];
    }
};

int main() {

    ProductOfNumbers p;
    for (int x : {3, 0, 2, 5, 4}) p.add(x);
    cout << p.getProduct(2) << " " << p.getProduct(3) << " " << p.getProduct(4);
    p.add(8);
    cout << " " << p.getProduct(2) << endl;        // 20 40 0 32

    return 0;
}
