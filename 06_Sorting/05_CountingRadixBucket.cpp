/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║         05.  COUNTING, RADIX AND BUCKET SORT  —  BEATING n log n          ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  The idea
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Do NOT compare. Use the VALUE itself as an array index.
 *  ✔ Works when values are integers in a known, small range (or can be
 *    split into small digits).
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  COUNTING SORT  —  values 0..k                                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        a = [4, 2, 2, 8, 3, 3, 1]        k = 8
 *
 *        step 1: count each value
 *        value : 0 1 2 3 4 5 6 7 8
 *        count : 0 1 2 2 1 0 0 0 1
 *
 *        step 2: write each value count times
 *        → 1 2 2 3 3 4 8
 *
 *        stable version (for records): prefix sums of count give each
 *        value's LAST position; place items walking the input from
 *        the RIGHT
 *
 *  ✔ O(n + k) time, O(k) memory. Bad if k is huge (values up to 10⁹).
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  RADIX SORT  (LSD)  —  digit by digit, stable each time              ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        a = [170, 45, 75, 90, 802, 24, 2, 66]
 *
 *        by ones   : 170  90 802   2  24  45  75  66
 *        by tens   : 802   2  24  45  66 170  75  90
 *        by hundreds:  2  24  45  66  75  90 170 802   ✔
 *
 *  ✔ Each pass = a STABLE counting sort on one digit (10 buckets)
 *  ✔ Stability is what keeps the order of the earlier digits
 *  ✔ O(d × (n + b)): d digits, base b
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  BUCKET SORT  —  spread values into ranges                           ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        values in [0, 1): 0.78 0.17 0.39 0.26 0.72 0.94 0.21 0.12
 *        10 buckets by the first decimal:
 *
 *        b1: 0.17 0.12   b2: 0.26 0.21   b3: 0.39   b7: 0.78 0.72
 *        b9: 0.94
 *        sort each small bucket, then concatenate
 *        → 0.12 0.17 0.21 0.26 0.39 0.72 0.78 0.94
 *
 *  ✔ O(n) on average when values are spread evenly
 *  ✔ Bucket IDEA (not full sort) solves Maximum Gap (file 10) and
 *    Top K Frequent (bucket by frequency)
 */


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Counting sort ->  simple and stable versions
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {

    vector<int> a = {4, 2, 2, 8, 3, 3, 1};
    int k = *max_element(a.begin(), a.end());
    vector<int> cnt(k + 1, 0);
    for (int x : a) cnt[x]++;
    for (int v = 0; v <= k; v++)
        for (int c = 0; c < cnt[v]; c++) cout << v << " ";
    cout << endl;                           // 1 2 2 3 3 4 8

    // stable: sort (key, name) pairs by key
    vector<pair<int, char>> r = {{2, 'a'}, {1, 'b'}, {2, 'c'}, {0, 'd'}};
    vector<int> pos(3, 0);
    for (auto& p : r) pos[p.first]++;
    for (int v = 1; v < 3; v++) pos[v] += pos[v - 1];   // end positions
    vector<pair<int, char>> out(r.size());
    for (int i = r.size() - 1; i >= 0; i--) out[--pos[r[i].first]] = r[i];
    for (auto& p : out) cout << p.first << p.second << " ";
    cout << endl;                           // 0d 1b 2a 2c

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Radix sort (LSD, base 10) ->  stable counting sort per digit
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

void radixSort(vector<int>& a) {
    int mx = *max_element(a.begin(), a.end());
    vector<int> out(a.size());
    for (long long exp = 1; mx / exp > 0; exp *= 10) {
        int cnt[10] = {0};
        for (int x : a) cnt[(x / exp) % 10]++;
        for (int d = 1; d < 10; d++) cnt[d] += cnt[d - 1];
        for (int i = a.size() - 1; i >= 0; i--)
            out[--cnt[(a[i] / exp) % 10]] = a[i];
        a = out;
    }
}

int main() {

    vector<int> a = {170, 45, 75, 90, 802, 24, 2, 66};
    radixSort(a);
    for (int x : a) cout << x << " ";
    cout << endl;                           // 2 24 45 66 75 90 170 802

    return 0;
}
