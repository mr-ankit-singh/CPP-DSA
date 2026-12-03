/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                       11.  CONTINUOUS SUBARRAY SUM                        ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : remainder seen at least 2 positions back  Source : LC 523
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Is there a subarray of length >= 2 whose sum is a multiple of k?
 *    (0 counts as a multiple of k)
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        [23, 2, 4, 6, 7],  k = 6    → true    [2, 4] = 6
 *        [23, 2, 6, 4, 7],  k = 13   → false
 *        [5, 0, 0, 0],      k = 3    → true    [0, 0] = 0
 *
 *  How to identify  (WHY FIRST INDEX OF REMAINDER?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "multiple of k" + a minimum LENGTH
 *  ✔ Reason  : same remainder at prefix positions i and j+1 → sum of
 *    a[i..j] divisible by k (file 09). Length = (j + 1) - i >= 2.
 *    Store the FIRST position of each remainder (earliest gives the
 *    longest subarray, so it is the best chance to reach length 2).
 *
 *        a       :     23    2    4    6    7       k = 6
 *        P mod 6 :  0    5    1    5    5    0
 *        pos     :  0    1    2    3    4    5
 *
 *        remainder 5 first at pos 1, seen again at pos 3
 *        → subarray a[1..2] = [2, 4], length 2 ✔ → true
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME      SPACE
 *   ───────────────────────────────  ────────  ──────────
 *   1. every subarray of length 2+   O(n²)     O(1)
 *   2. first position of remainder   O(n)      O(min(n,k))
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Brute force
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

bool checkSubarraySum(const vector<int>& a, int k) {
    for (int i = 0; i < (int)a.size(); i++) {
        long long s = a[i];
        for (int j = i + 1; j < (int)a.size(); j++) {
            s += a[j];
            if (s % k == 0) return true;
        }
    }
    return false;
}

int main() {

    cout << checkSubarraySum({23, 2, 4, 6, 7}, 6)
         << checkSubarraySum({23, 2, 6, 4, 7}, 13)
         << checkSubarraySum({5, 0, 0, 0}, 3) << endl;     // 101

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  First position of each remainder (BEST)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <unordered_map>
using namespace std;

bool checkSubarraySum(const vector<int>& a, int k) {
    unordered_map<int, int> first;          // remainder → prefix position
    first[0] = 0;
    int P = 0;
    for (int j = 0; j < (int)a.size(); j++) {
        P = (P + a[j]) % k;
        auto it = first.find(P);
        if (it != first.end()) {
            if (j + 1 - it->second >= 2) return true;
        } else {
            first[P] = j + 1;
        }
    }
    return false;
}

int main() {

    cout << checkSubarraySum({23, 2, 4, 6, 7}, 6)
         << checkSubarraySum({23, 2, 6, 4, 7}, 13)
         << checkSubarraySum({5, 0, 0, 0}, 3)
         << checkSubarraySum({1, 0}, 2) << endl;   // 1010

    return 0;
}
