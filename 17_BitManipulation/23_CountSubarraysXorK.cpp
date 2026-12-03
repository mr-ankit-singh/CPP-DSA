/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                    23.  ★ COUNT SUBARRAYS WITH XOR = K                    ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : prefix XOR + hash map  Source : InterviewBit / GFG
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Count the subarrays whose XOR of all elements equals k
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        a = [4, 2, 2, 6, 4],  k = 6     → 4
 *
 *        [4, 2]          4^2 = 6       ✔
 *        [4, 2, 2, 6, 4] 4^2^2^6^4 = 6 ✔
 *        [2, 2, 6]       2^2^6 = 6     ✔
 *        [6]             6             ✔
 *
 *  How to identify  (WHY PREFIX XOR?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "count subarrays with XOR / sum = k" → prefix + map
 *    (same as "subarray sum equals k", with ^ instead of + and -)
 *  ✔ Reason  : P = XOR of a[0..j]. A subarray a[i+1..j] has
 *        XOR = P_j ^ P_i    (the common prefix cancels)
 *    We want P_j ^ P_i = k  ⟺  P_i = P_j ^ k   (move to the other side)
 *    → for each j, count how many earlier prefixes equal P_j ^ k
 *
 *        ├────── P_i ──────┤├──── want k ────┤
 *        a0  a1  ...  ai    ai+1  ...  aj
 *        ├──────────────── P_j ──────────────┤
 *
 *  Trace  (map starts with {0: 1} = the empty prefix)
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        j  a[j]  P_j   need P_j ^ 6   found   count   map after
 *        ─  ────  ───   ────────────   ─────   ─────   ──────────────────
 *        0   4     4    4^6 = 2          0       0     {0:1, 4:1}
 *        1   2     6    6^6 = 0          1       1     {0:1, 4:1, 6:1}
 *        2   2     4    4^6 = 2          0       1     {0:1, 4:2, 6:1}
 *        3   6     2    2^6 = 4          2       3     ... 2:1
 *        4   4     6    6^6 = 0          1       4     ... 6:2
 *
 *        answer 4 ✔
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME      SPACE
 *   ───────────────────────────────  ────────  ──────
 *   1. every subarray, running XOR   O(n²)     O(1)
 *   2. prefix XOR + hash map         O(n)      O(n)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Brute force ->  fix start, extend end with a running XOR
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int countXorK(const vector<int>& a, int k) {
    int cnt = 0;
    for (int i = 0; i < (int)a.size(); i++) {
        int x = 0;
        for (int j = i; j < (int)a.size(); j++) {
            x ^= a[j];
            if (x == k) cnt++;
        }
    }
    return cnt;
}

int main() {

    cout << countXorK({4, 2, 2, 6, 4}, 6) << endl;      // 4
    cout << countXorK({5, 6, 7, 8, 9}, 5) << endl;      // 2

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Prefix XOR + hash map (BEST) ->  count earlier prefixes = P ^ k
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <unordered_map>
using namespace std;

long long countXorK(const vector<int>& a, int k) {
    unordered_map<int, int> seen;
    seen[0] = 1;                            // empty prefix
    int P = 0;
    long long cnt = 0;
    for (int x : a) {
        P ^= x;
        if (seen.count(P ^ k)) cnt += seen[P ^ k];
        seen[P]++;
    }
    return cnt;
}

int main() {

    cout << countXorK({4, 2, 2, 6, 4}, 6) << endl;      // 4
    cout << countXorK({5, 6, 7, 8, 9}, 5) << endl;      // 2
    cout << countXorK({0, 0, 0}, 0) << endl;            // 6

    return 0;
}
