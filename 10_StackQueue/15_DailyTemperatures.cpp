/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                         15.  ★ DAILY TEMPERATURES                         ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Monotonic stack of indexes (distance)  Source : LeetCode 739
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ For each day, how many days until a WARMER temperature? 0 if
 *    never.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        temps  = [73, 74, 75, 71, 69, 72, 76, 73]
 *        answer = [ 1,  1,  4,  2,  1,  1,  0,  0]
 *
 *        day 2 (75) waits until day 6 (76) → 4 days
 *
 *        temp
 *         76 │                   ●
 *         75 │       ●
 *         74 │    ●
 *         73 │ ●                    ●
 *         72 │                ●
 *         71 │          ●
 *         69 │             ●
 *            └────────────────────────
 *              0  1  2  3  4  5  6  7
 *
 *  How to identify  (WHY MONOTONIC STACK?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "how many days / steps until a bigger value" = NEXT
 *    GREATER, but the answer is a DISTANCE → keep INDEXES in the stack
 *  ✔ Days still waiting for a warmer day sit in the stack with
 *    temperatures DECREASING. A warmer day pops (answers) all colder
 *    days on top: answer = today - thatDay.
 *
 *  Stack state step by step  (indexes, temps in brackets)
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        day temp  pop & answer                      stack
 *        ─── ────  ────────────────────────────────  ─────────────────
 *        0   73    -                                 0(73)
 *        1   74    pop 0 → ans[0] = 1-0 = 1          1(74)
 *        2   75    pop 1 → ans[1] = 1                2(75)
 *        3   71    -                                 2(75) 3(71)
 *        4   69    -                                 2 3 4(69)
 *        5   72    pop 4 → 1, pop 3 → 2              2(75) 5(72)
 *        6   76    pop 5 → 1, pop 2 → 4              6(76)
 *        7   73    -                                 6(76) 7(73)
 *        end 6 and 7 stay → 0
 *
 *        answer: [1, 1, 4, 2, 1, 1, 0, 0] ✔
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME      SPACE
 *   ───────────────────────────────  ────────  ──────
 *   1. for each day scan forward     O(n²)     O(1)
 *   2. monotonic stack  (best)       O(n)      O(n)
 *   3. scan from the right, jump     O(n)      O(1) extra
 *      using answers already found
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Brute force ->  first warmer day to the right
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {

    vector<int> t = {73, 74, 75, 71, 69, 72, 76, 73};
    int n = t.size();
    for (int i = 0; i < n; i++) {
        int ans = 0;
        for (int j = i + 1; j < n; j++)
            if (t[j] > t[i]) { ans = j - i; break; }
        cout << ans << " ";                 // 1 1 4 2 1 1 0 0
    }
    cout << endl;

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  Monotonic stack (BEST) ->  indexes, answer = i - popped index
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

vector<int> dailyTemperatures(const vector<int>& t) {
    int n = t.size();
    vector<int> ans(n, 0), st;
    for (int i = 0; i < n; i++) {
        while (!st.empty() && t[st.back()] < t[i]) {
            ans[st.back()] = i - st.back();
            st.pop_back();
        }
        st.push_back(i);
    }
    return ans;
}

int main() {

    for (int x : dailyTemperatures({73, 74, 75, 71, 69, 72, 76, 73}))
        cout << x << " ";
    cout << endl;                           // 1 1 4 2 1 1 0 0
    for (int x : dailyTemperatures({30, 60, 90})) cout << x << " ";
    cout << endl;                           // 1 1 0

    return 0;
}


/*
┌── Approach 3 ─────────────────────────────────────────────────────────────┐
│  From the right with jumps ->  to find a warmer day for i, hop along
│                                ans[] links instead of checking every day
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {

    vector<int> t = {73, 74, 75, 71, 69, 72, 76, 73};
    int n = t.size();
    vector<int> ans(n, 0);
    for (int i = n - 2; i >= 0; i--) {
        int j = i + 1;
        while (j < n && t[j] <= t[i]) {
            if (ans[j] == 0) { j = n; break; }      // no warmer after j
            j += ans[j];                            // jump to j's warmer
        }
        if (j < n) ans[i] = j - i;
    }
    for (int x : ans) cout << x << " ";     // 1 1 4 2 1 1 0 0
    cout << endl;

    return 0;
}
