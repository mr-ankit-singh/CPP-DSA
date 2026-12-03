/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                 HOW TO IDENTIFY A SLIDING WINDOW QUESTION                 ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  The 3-question test
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Q1. Is it about a CONTIGUOUS subarray / substring?   (must be YES)
 *  ✔ Q2. Is it asking for longest / shortest / max / min / count of
 *        windows with some rule?                         (usually YES)
 *  ✔ Q3. When the window grows, does it only get "more invalid"
 *        (monotonic)?                                    (must be YES)
 *        → all three YES → SLIDING WINDOW
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  KEYWORD → WINDOW TYPE                                               ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   KEYWORD IN THE QUESTION            WINDOW               FILE
 *   ─────────────────────────────────  ───────────────────  ──────
 *   "of size k", "every k consecutive" FIXED                03-05
 *   "anagram / permutation of p in s"  FIXED (size |p|)     05, 09
 *   "longest ... without repeating"    VARIABLE, longest    06
 *   "smallest subarray with sum >= x"  VARIABLE, shortest   07
 *   "at most k replacements / flips"   VARIABLE, longest    08, 10
 *   "at most k distinct"               VARIABLE, longest    11, 12
 *   "minimum window containing all"    VARIABLE, shortest   13
 *   "exactly k distinct / sum = goal"  atMost(k) - atMost(k-1) 14, 16
 *   "take k from both ends"            FIXED window of n-k  15
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  DECISION FLOW                                                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *                 contiguous subarray / substring?
 *               ┌──── NO ────┴──── YES ────┐
 *               ▼                          ▼
 *        not a window          size given (k)?
 *        (DP / hashing)      ┌── YES ──┴── NO ──┐
 *                            ▼                  ▼
 *                      FIXED window       monotonic rule?
 *                                       ┌── YES ──┴── NO ──┐
 *                                       ▼                  ▼
 *                             longest → shrink while    prefix sum +
 *                                       INVALID         hash map
 *                             shortest → shrink while
 *                                        VALID
 *                             exactly k → atMost trick
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  WHAT TO KEEP INSIDE THE WINDOW                                      ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   RULE                               WINDOW STATE
 *   ─────────────────────────────────  ─────────────────────────────
 *   sum                                int sum
 *   distinct characters                unordered_map<char,int> / int[26]
 *                                      + count of distinct
 *   repeats                            last index of each char
 *   "matches all of t"                 need[] counts + "missing" count
 *   max / min of window                monotonic deque
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   4)  COMMON MISTAKES                                                     ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ⚠ Using a window when values can be negative (sum questions)
 *  ⚠ Using `if` instead of `while` when shrinking
 *  ⚠ Window length is r - l + 1, not r - l
 *  ⚠ Fixed window: start recording only when r >= k - 1
 *  ⚠ Forgetting to erase a key when its count drops to 0 (distinct
 *    count becomes wrong)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   5)  TEMPLATES  (below)                                                  ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 */


/*
┌── Template ───────────────────────────────────────────────────────────────┐
│  FIXED window ->  add a[r]; if (r >= k) remove a[r-k]; record
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {

    vector<int> a = {1, 3, 2, 6, -1, 4, 1, 8, 2};
    int k = 5;
    double sum = 0;
    for (int r = 0; r < (int)a.size(); r++) {
        sum += a[r];
        if (r >= k) sum -= a[r - k];
        if (r >= k - 1) cout << sum / k << " ";     // averages of size 5
    }
    cout << endl;                           // 2.2 2.8 2.4 3.6 2.8

    return 0;
}


/*
┌── Template ───────────────────────────────────────────────────────────────┐
│  LONGEST variable window ->  expand r, shrink WHILE invalid, record
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
#include <unordered_map>
#include <algorithm>
using namespace std;

int main() {

    string s = "eceba";
    int k = 2, l = 0, best = 0;             // at most 2 distinct
    unordered_map<char, int> cnt;
    for (int r = 0; r < (int)s.size(); r++) {
        cnt[s[r]]++;
        while ((int)cnt.size() > k) {
            if (--cnt[s[l]] == 0) cnt.erase(s[l]);
            l++;
        }
        best = max(best, r - l + 1);
    }
    cout << best << endl;                   // 3  ("ece")

    return 0;
}


/*
┌── Template ───────────────────────────────────────────────────────────────┐
│  SHORTEST variable window ->  expand r, WHILE valid: record + shrink
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <climits>
#include <algorithm>
using namespace std;

int main() {

    vector<int> a = {1, 4, 4};
    int target = 4, l = 0, sum = 0, best = INT_MAX;
    for (int r = 0; r < (int)a.size(); r++) {
        sum += a[r];
        while (sum >= target) {
            best = min(best, r - l + 1);
            sum -= a[l++];
        }
    }
    cout << (best == INT_MAX ? 0 : best) << endl;   // 1

    return 0;
}


/*
┌── Template ───────────────────────────────────────────────────────────────┐
│  EXACTLY k ->  atMost(k) - atMost(k - 1)
│  ✔ atMost adds (r - l + 1) windows that end at r
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <unordered_map>
using namespace std;

int atMost(const vector<int>& a, int k) {
    unordered_map<int, int> cnt;
    int l = 0, total = 0;
    for (int r = 0; r < (int)a.size(); r++) {
        if (cnt[a[r]]++ == 0) k--;
        while (k < 0) if (--cnt[a[l++]] == 0) k++;
        total += r - l + 1;
    }
    return total;
}

int main() {

    vector<int> a = {1, 2, 1, 2, 3};
    cout << atMost(a, 2) - atMost(a, 1) << endl;    // 7

    return 0;
}
