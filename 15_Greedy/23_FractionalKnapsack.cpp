/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                        23.  ★ FRACTIONAL KNAPSACK                         ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : best value per kg first  Source : GFG classic
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Items with value v[i] and weight w[i]. Bag capacity W. You may
 *    take a FRACTION of an item. Maximise the total value.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        v = [60, 100, 120],  w = [10, 20, 30],  W = 50    → 240
 *
 *  How to identify  (WHY RATIO? and why NOT for 0/1?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "fraction / part of an item allowed"
 *  ✔ Reason  : every kg of bag space should hold the most valuable
 *    "stuff". Value per kg = v / w. Fill with the best ratio first;
 *    when an item doesn't fit, take the fraction that fills the bag.
 *
 *        item   value  weight  value/kg
 *        ────   ─────  ──────  ────────
 *         0       60     10      6.0     ← best
 *         1      100     20      5.0
 *         2      120     30      4.0
 *
 *        bag (50 kg):
 *        ┌──────────┬────────────────────┬────────────────────┐
 *        │ item 0   │ item 1             │ 2/3 of item 2      │
 *        │ 10 kg 60 │ 20 kg 100          │ 20 kg 80           │
 *        └──────────┴────────────────────┴────────────────────┘
 *        total = 60 + 100 + 80 = 240 ✔
 *
 *  ⚠ 0/1 knapsack (no fractions): ratio-greedy takes 0 and 1
 *    (value 160, 30 kg) and then item 2 doesn't fit → 160.
 *    Best is items 1 + 2 = 220 → needs DP (16_DP/18).
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME         SPACE
 *   ───────────────────────────────  ───────────  ──────
 *   1. sort by ratio + fill          O(n log n)   O(n)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Sort by value/weight, fill the bag, last item partly
│  ✔ compare a.v * b.w > b.v * a.w → no floating point in sorting
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

double fractionalKnapsack(vector<int> v, vector<int> w, int W) {
    int n = v.size();
    vector<int> idx(n);
    for (int i = 0; i < n; i++) idx[i] = i;
    sort(idx.begin(), idx.end(), [&](int a, int b) {
        return (long long)v[a] * w[b] > (long long)v[b] * w[a];
    });
    double total = 0;
    for (int i : idx) {
        if (W == 0) break;
        int take = min(W, w[i]);
        total += (double)v[i] * take / w[i];
        W -= take;
    }
    return total;
}

int main() {

    cout << fractionalKnapsack({60, 100, 120}, {10, 20, 30}, 50)
         << endl;                           // 240
    cout << fractionalKnapsack({500}, {30}, 10) << endl;    // 166.667

    return 0;
}
