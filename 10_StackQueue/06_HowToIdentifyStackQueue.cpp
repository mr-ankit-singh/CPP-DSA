/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║           HOW TO IDENTIFY A STACK / QUEUE / MONOTONIC QUESTION            ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Signals
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ STACK — "most recent unmatched thing":
 *        brackets, nested structures k[...], undo, backspace,
 *        evaluate expression, "collisions" with the previous item
 *  ✔ QUEUE — "arrival order / level by level":
 *        BFS, process in order, stream with a fixed window,
 *        "first non-repeating"
 *  ✔ ★ MONOTONIC STACK — the brute force has a nested loop that looks
 *    to the RIGHT (or LEFT) for the FIRST element that is bigger /
 *    smaller:
 *        "next greater / smaller", "how many days until warmer",
 *        "span", "nearest taller to the left"
 *        "largest rectangle", "area bounded by bars"
 *        "sum / count over all subarrays of min / max"
 *        "remove k digits to make it smallest", "smallest subsequence"
 *  ✔ ★ MONOTONIC DEQUE — "max / min of every window of size k", or a
 *    DP that needs the max of a sliding range
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  KEYWORD → TECHNIQUE TABLE                                           ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   KEYWORD IN THE QUESTION            TECHNIQUE                  FILE
 *   ─────────────────────────────────  ─────────────────────────  ──────
 *   valid brackets                     stack of opens             07
 *   get min in O(1)                    stack of (val, min)        08
 *   postfix / RPN                      stack of numbers           09
 *   queue from stacks                  in-stack + out-stack       10
 *   nested k[str]                      stack of (count, string)   11
 *   collisions                         stack, compare with top    12
 *   next greater                       decreasing stack           13,14
 *   wait days / distance               decreasing stack, indexes  15
 *   span / previous greater            decreasing stack           16
 *   largest rectangle                  increasing stack           17,18
 *   sum of subarray minimums           prev / next smaller        19
 *   smallest number after removing     increasing stack + greedy  20,22
 *   cars meeting / fleets              stack of arrival times     21
 *   i < j < k pattern                  stack from the right       23
 *   window max / min                   monotonic deque            24
 *   shortest subarray sum >= k (neg)   deque of prefix sums       25
 *   first unique in a stream           queue + counts             26
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  CHOOSING THE MONOTONIC DIRECTION  (the part people mix up)          ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   QUESTION ASKS FOR                  KEEP STACK      POP WHEN
 *   ─────────────────────────────────  ──────────────  ───────────────
 *   next / previous GREATER            DECREASING      top <  current
 *   next / previous SMALLER            INCREASING      top >  current
 *   rectangle (bars limited by the     INCREASING      top >  current
 *   SMALLER bar)                                       (pop = compute
 *                                                       area of top)
 *   smallest lexicographic result      INCREASING      top > current
 *   (remove digits / letters)                          and removal allowed
 *
 *  ✔ Memory trick: "the stack keeps what can still be an answer".
 *    For "next greater", small elements waiting on top get answered
 *    (popped) by a bigger one → what remains is decreasing.
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  COMMON MISTAKES                                                     ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ⚠ Calling top() / front() on an empty stack / queue
 *  ⚠ Storing values when you need DISTANCES → store indexes
 *  ⚠ < vs <= with duplicates (sum of subarray minimums: use < on one
 *    side and <= on the other to avoid double counting)
 *  ⚠ Forgetting the elements LEFT in the stack at the end (their answer
 *    is -1 / "goes to the end")
 *  ⚠ Circular array: loop 2n times with index i % n
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   4)  TEMPLATES  (below)                                                  ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 */


/*
┌── Template ───────────────────────────────────────────────────────────────┐
│  Matching stack ->  push opens, a close must match the top
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <stack>
#include <string>
using namespace std;

int main() {

    string s = "{[()]}";
    stack<char> st;
    bool ok = true;
    for (char c : s) {
        if (c == '(' || c == '[' || c == '{') st.push(c);
        else {
            char need = (c == ')') ? '(' : (c == ']') ? '[' : '{';
            if (st.empty() || st.top() != need) { ok = false; break; }
            st.pop();
        }
    }
    cout << boolalpha << (ok && st.empty()) << endl;    // true

    return 0;
}


/*
┌── Template ───────────────────────────────────────────────────────────────┐
│  Monotonic stack (next greater, distances) ->  indexes, answer on pop
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {

    vector<int> a = {3, 1, 4, 1, 5};
    int n = a.size();
    vector<int> dist(n, 0), st;
    for (int i = 0; i < n; i++) {
        while (!st.empty() && a[st.back()] < a[i]) {
            dist[st.back()] = i - st.back();
            st.pop_back();
        }
        st.push_back(i);
    }
    for (int d : dist) cout << d << " ";    // 2 1 2 1 0
    cout << endl;

    return 0;
}


/*
┌── Template ───────────────────────────────────────────────────────────────┐
│  Monotonic deque (window max) ->  pop old from front, smaller from back
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <deque>
using namespace std;

int main() {

    vector<int> a = {4, 2, 12, 3, 8, 1};
    int k = 2;
    deque<int> dq;
    for (int i = 0; i < (int)a.size(); i++) {
        if (!dq.empty() && dq.front() <= i - k) dq.pop_front();
        while (!dq.empty() && a[dq.back()] <= a[i]) dq.pop_back();
        dq.push_back(i);
        if (i >= k - 1) cout << a[dq.front()] << " ";
    }
    cout << endl;                           // 4 12 12 8 8

    return 0;
}
