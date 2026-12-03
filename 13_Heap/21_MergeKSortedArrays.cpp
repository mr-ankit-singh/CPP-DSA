/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                        21.  MERGE K SORTED ARRAYS                         ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : K-way merge                 Source : GFG "Merge k sorted
 *                                                  arrays"
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Given k sorted arrays, merge them into ONE sorted array
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        Input  : [[1, 3, 5, 7], [2, 4, 6, 8], [0, 9, 10, 11]]
 *        Output : [0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11]
 *
 *  How to identify  (WHY HEAP?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal : "merge k sorted ..."
 *  ✔ Reason : the next smallest number overall is always one of the
 *    k CURRENT HEADS (first unused item of each array). So we need
 *    the min of k numbers again and again, and after taking one we
 *    add the next item of that same array. → MIN-heap of size k.
 *  ✔ Which heap? smallest next → MIN-heap of {value, array, index}
 *  ✔ Real-world: merge sorted log files from k servers
 *
 *  Approaches  (N = total elements, k = arrays)
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME              SPACE
 *   ───────────────────────────────  ────────────────  ──────
 *   1. put all in one, sort          O(N log N)        O(N)
 *   2. merge one by one              O(N * k)          O(N)
 *   3. min-heap of k heads  (best)   O(N log k)        O(k)
 *
 *  Dry run of approach 3
 *  ────────────────────────────────────────────────────────────────────────────
 *    A = [1, 3, 5]   B = [2, 4]   C = [0, 9]
 *
 *   heap {val, arr} (min first)   pop     push next of same arr
 *   ───────────────────────────   ─────   ─────────────────────
 *   [0C, 1A, 2B]                  0       9 (C)
 *   [1A, 2B, 9C]                  1       3 (A)
 *   [2B, 3A, 9C]                  2       4 (B)
 *   [3A, 4B, 9C]                  3       5 (A)
 *   [4B, 5A, 9C]                  4       - (B done)
 *   [5A, 9C]                      5       - (A done)
 *   [9C]                          9
 *   result: 0 1 2 3 4 5 9  ✔
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Brute force ->  copy everything into one vector, sort
│  ✔ Time O(N log N). Ignores that the arrays are already sorted.
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

vector<int> mergeK(const vector<vector<int>>& arr) {
    vector<int> res;
    for (auto& a : arr) res.insert(res.end(), a.begin(), a.end());
    sort(res.begin(), res.end());
    return res;
}

int main() {

    for (int x : mergeK({{1, 3, 5, 7}, {2, 4, 6, 8}, {0, 9, 10, 11}}))
        cout << x << " ";                   // 0 1 2 3 4 5 6 7 8 9 10 11
    cout << endl;

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Merge one by one ->  merge(res, next array) k times
│  ✔ Time O(N * k): the result gets copied again and again
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

vector<int> mergeK(const vector<vector<int>>& arr) {
    vector<int> res;
    for (auto& a : arr) {
        vector<int> tmp;
        merge(res.begin(), res.end(), a.begin(), a.end(),
              back_inserter(tmp));
        res = tmp;
    }
    return res;
}

int main() {

    for (int x : mergeK({{1, 3, 5, 7}, {2, 4, 6, 8}, {0, 9, 10, 11}}))
        cout << x << " ";                   // 0 1 2 3 4 5 6 7 8 9 10 11
    cout << endl;

    return 0;
}


/*
┌── Approach 3 ─────────────────────────────────────────────────────────────┐
│  Min-heap of k heads (BEST) ->  heap of {value, arrayId, index}
│  ✔ Time O(N log k), Space O(k) (plus the output)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <queue>
#include <tuple>
#include <functional>
using namespace std;

vector<int> mergeK(const vector<vector<int>>& arr) {
    using T = tuple<int, int, int>;         // {value, arrayId, index}
    priority_queue<T, vector<T>, greater<T>> pq;
    for (int i = 0; i < (int)arr.size(); i++)
        if (!arr[i].empty()) pq.push({arr[i][0], i, 0});

    vector<int> res;
    while (!pq.empty()) {
        auto [val, a, idx] = pq.top();
        pq.pop();
        res.push_back(val);
        if (idx + 1 < (int)arr[a].size())
            pq.push({arr[a][idx + 1], a, idx + 1});
    }
    return res;
}

int main() {

    for (int x : mergeK({{1, 3, 5, 7}, {2, 4, 6, 8}, {0, 9, 10, 11}}))
        cout << x << " ";                   // 0 1 2 3 4 5 6 7 8 9 10 11
    cout << endl;

    for (int x : mergeK({{1, 3, 5}, {2, 4}, {0, 9}, {}}))
        cout << x << " ";                   // 0 1 2 3 4 5 9
    cout << endl;

    return 0;
}
