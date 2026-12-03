/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                         11.  TRAPPING RAIN WATER                          ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Opposite ends + max so far  Source : LeetCode 42
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ height[i] = bar height (width 1). How much rain water is trapped
 *    between the bars?
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        height = [0, 1, 0, 2, 1, 0, 1, 3, 2, 1, 2, 1]
 *
 *         3 │                      █
 *         2 │          █  ~  ~  ~  █  █  ~  █
 *         1 │    █  ~  █  █  ~  █  █  █  █  █  █
 *           └────────────────────────────────────
 *             0  1  2  3  4  5  6  7  8  9 10 11
 *
 *        ~ = water        total = 6
 *
 *  How to identify  (WHY TWO POINTERS?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "trapped water", bars / elevation
 *  ✔ Key formula: water above bar i =
 *        min(highest bar on its LEFT, highest bar on its RIGHT) - h[i]
 *  ✔ Two pointers: keep leftMax and rightMax. If leftMax < rightMax,
 *    the LEFT side is the limit for position l (the right side surely
 *    has something at least as tall) → water at l = leftMax - h[l],
 *    move l. Otherwise do the same on the right.
 *
 *        i        :  0  1  2  3  4  5  6  7  8  9 10 11
 *        h        :  0  1  0  2  1  0  1  3  2  1  2  1
 *        leftMax  :  0  1  1  2  2  2  2  3  3  3  3  3
 *        rightMax :  3  3  3  3  3  3  3  3  2  2  2  1
 *        water    :  0  0  1  0  1  2  1  0  0  1  0  0   = 6 ✔
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME      SPACE
 *   ───────────────────────────────  ────────  ──────
 *   1. for each i, scan left/right   O(n²)     O(1)
 *   2. prefix max + suffix max       O(n)      O(n)
 *   3. two pointers  (best)          O(n)      O(1)
 *   4. monotonic stack               O(n)      O(n)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Brute force ->  for each bar find tallest left and right
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {

    vector<int> h = {0, 1, 0, 2, 1, 0, 1, 3, 2, 1, 2, 1};
    int n = h.size(), water = 0;
    for (int i = 0; i < n; i++) {
        int lm = 0, rm = 0;
        for (int j = 0; j <= i; j++) lm = max(lm, h[j]);
        for (int j = i; j < n; j++) rm = max(rm, h[j]);
        water += min(lm, rm) - h[i];
    }
    cout << water << endl;                  // 6

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Prefix / suffix max arrays ->  precompute leftMax[] and rightMax[]
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {

    vector<int> h = {0, 1, 0, 2, 1, 0, 1, 3, 2, 1, 2, 1};
    int n = h.size(), water = 0;
    vector<int> L(n), R(n);
    L[0] = h[0];
    for (int i = 1; i < n; i++) L[i] = max(L[i - 1], h[i]);
    R[n - 1] = h[n - 1];
    for (int i = n - 2; i >= 0; i--) R[i] = max(R[i + 1], h[i]);
    for (int i = 0; i < n; i++) water += min(L[i], R[i]) - h[i];
    cout << water << endl;                  // 6

    return 0;
}


/*
┌── Approach 3 ─────────────────────────────────────────────────────────────┐
│  Two pointers (BEST) ->  the smaller max decides which side moves
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int trap(const vector<int>& h) {
    int l = 0, r = h.size() - 1, lm = 0, rm = 0, water = 0;
    while (l < r) {
        lm = max(lm, h[l]);
        rm = max(rm, h[r]);
        if (lm < rm) water += lm - h[l++];
        else water += rm - h[r--];
    }
    return water;
}

int main() {

    cout << trap({0, 1, 0, 2, 1, 0, 1, 3, 2, 1, 2, 1}) << endl;    // 6
    cout << trap({4, 2, 0, 3, 2, 5}) << endl;                      // 9

    return 0;
}


/*
┌── Approach 4 ─────────────────────────────────────────────────────────────┐
│  Monotonic stack ->  water is added when a taller bar closes a "bowl"
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <stack>
#include <algorithm>
using namespace std;

int main() {

    vector<int> h = {4, 2, 0, 3, 2, 5};
    stack<int> st;                          // indexes, heights decreasing
    int water = 0;
    for (int i = 0; i < (int)h.size(); i++) {
        while (!st.empty() && h[i] > h[st.top()]) {
            int bottom = st.top(); st.pop();
            if (st.empty()) break;
            int left = st.top();
            int width = i - left - 1;
            int height = min(h[left], h[i]) - h[bottom];
            water += width * height;
        }
        st.push(i);
    }
    cout << water << endl;                  // 9

    return 0;
}
