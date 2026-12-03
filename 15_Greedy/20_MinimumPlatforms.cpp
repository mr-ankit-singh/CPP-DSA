/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                         20.  ★ MINIMUM PLATFORMS                          ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : sort arrivals and departures, sweep  Source : GFG classic
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Train i arrives at arr[i] and leaves at dep[i] (same day). Minimum
 *    platforms so no train waits? A train arriving at the same minute
 *    another departs needs its own platform (inclusive times).
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        arr = [900, 940, 950, 1100, 1500, 1800]
 *        dep = [910, 1200, 1120, 1130, 1900, 2000]     → 3
 *
 *  How to identify  (WHY SWEEP?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "how many at the same time" = max overlap (rooms,
 *    platforms, cars, CPUs)
 *  ✔ Reason  : we don't need WHICH train uses which platform — only how
 *    many are present at each moment. Sort arrivals and departures
 *    SEPARATELY and merge them like two sorted lists:
 *        next event an arrival (arr[i] <= dep[j]) → +1 platform
 *        else a departure                         → -1 platform
 *
 *        arr sorted: 900 940 950 1100 1500 1800
 *        dep sorted: 910 1120 1130 1200 1900 2000
 *
 *        event        time   platforms   max
 *        ──────────   ────   ─────────   ───
 *        arrive        900       1        1
 *        depart        910       0        1
 *        arrive        940       1        1
 *        arrive        950       2        2
 *        arrive       1100       3        3  ← peak
 *        depart       1120       2        3
 *        depart       1130       1        3
 *        depart       1200       0        3
 *        arrive       1500       1        3   ... → answer 3 ✔
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME         SPACE
 *   ───────────────────────────────  ───────────  ──────
 *   1. for each train count trains   O(n²)        O(1)
 *      present at its arrival
 *   2. sort both + two pointers      O(n log n)   O(1)
 *   3. min-heap of departures        O(n log n)   O(n)
 *      (13_Heap/31 Meeting Rooms II)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Brute force ->  at each arrival, count trains still there
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int findPlatform(const vector<int>& arr, const vector<int>& dep) {
    int n = arr.size(), best = 0;
    for (int i = 0; i < n; i++) {
        int cnt = 0;
        for (int j = 0; j < n; j++)
            if (arr[j] <= arr[i] && arr[i] <= dep[j]) cnt++;
        best = max(best, cnt);
    }
    return best;
}

int main() {

    cout << findPlatform({900, 940, 950, 1100, 1500, 1800},
                         {910, 1200, 1120, 1130, 1900, 2000}) << endl;  // 3

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Sort both + two pointers (BEST)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int findPlatform(vector<int> arr, vector<int> dep) {
    sort(arr.begin(), arr.end());
    sort(dep.begin(), dep.end());
    int n = arr.size(), i = 0, j = 0, cur = 0, best = 0;
    while (i < n) {
        if (arr[i] <= dep[j]) { cur++; i++; }   // arrival first (<= : same
        else { cur--; j++; }                    // minute needs 2 platforms)
        best = max(best, cur);
    }
    return best;
}

int main() {

    cout << findPlatform({900, 940, 950, 1100, 1500, 1800},
                         {910, 1200, 1120, 1130, 1900, 2000}) << endl;  // 3
    cout << findPlatform({900, 1100, 1235}, {1000, 1200, 1240}) << endl; // 1

    return 0;
}
