/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                            24.  EDIT DISTANCE                             ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Two strings, 3 choices      Source : LeetCode 72
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Minimum number of operations to turn word1 into word2.
 *    Operations: INSERT a char, DELETE a char, REPLACE a char.
 *  ✔ Real-world: spell checkers, "did you mean ...?", DNA comparison
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        horse → ros   = 3
 *
 *        horse → rorse   (replace h → r)
 *        rorse → rose    (delete r)
 *        rose  → ros     (delete e)
 *
 *  How to identify  (WHY DP?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : two strings + "minimum operations to convert"
 *  ✔ Look at the LAST characters a[i-1], b[j-1]:
 *        SAME      → no cost: dp[i-1][j-1]
 *        DIFFERENT → 1 + best of the three operations:
 *            replace a[i-1] with b[j-1]  → dp[i-1][j-1]   ↖
 *            delete  a[i-1]              → dp[i-1][j]     ↑
 *            insert  b[j-1] after a      → dp[i][j-1]     ←
 *
 *  STATE + RECURRENCE
 *  ────────────────────────────────────────────────────────────────────────────
 *        dp[i][j] = min ops to turn a[0..i) into b[0..j)
 *
 *        a[i-1] == b[j-1]:  dp[i][j] = dp[i-1][j-1]
 *        otherwise:         dp[i][j] = 1 + min( dp[i-1][j-1],   replace
 *                                               dp[i-1][j],     delete
 *                                               dp[i][j-1] )    insert
 *        base  : dp[i][0] = i  (delete everything)
 *                dp[0][j] = j  (insert everything)
 *        answer: dp[n][m]
 *
 *  Table  (horse → ros)
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *                   ""   r    o    s
 *            ""  [  0    1    2    3 ]   ← insert r, o, s
 *            h   [  1    1    2    3 ]   h≠r: 1+min(0,1,1) = 1 (replace)
 *            o   [  2    2    1    2 ]   o=o: copy diagonal (1)
 *            r   [  3    2    2    2 ]
 *            s   [  4    3    3    2 ]   s=s: copy diagonal (2)
 *            e   [  5    4    4    3 ] ✔ e≠s: 1+min(3,2,4) = 3
 *            ▲
 *            delete h, o, r, s, e
 *
 *        each cell:      ↖ replace    ↑ delete
 *                        ← insert     (+1 unless letters match)
 *
 *  Approaches  (n, m = lengths)
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME        SPACE
 *   ───────────────────────────────  ──────────  ──────────
 *   1. recursion                     O(3^(n+m))  O(n + m)
 *   2. memoization                   O(n × m)    O(n × m)
 *   3. tabulation                    O(n × m)    O(n × m)
 *   4. two rows                      O(n × m)    O(m)
 */


/*
┌── Version 1 ──────────────────────────────────────────────────────────────┐
│  Recursion ->  same last char → skip both, else 1 + min of 3 ops
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

string a = "horse", b = "ros";

int f(int i, int j) {
    if (i == 0) return j;                   // insert the rest of b
    if (j == 0) return i;                   // delete the rest of a
    if (a[i - 1] == b[j - 1]) return f(i - 1, j - 1);
    return 1 + min({f(i - 1, j - 1),        // replace
                    f(i - 1, j),            // delete
                    f(i, j - 1)});          // insert
}

int main() {

    cout << f(a.size(), b.size()) << endl;  // 3

    return 0;
}


/*
┌── Version 2 ──────────────────────────────────────────────────────────────┐
│  Memoization ->  memo[i][j]
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;

string a = "intention", b = "execution";
vector<vector<int>> memo;

int f(int i, int j) {
    if (i == 0) return j;
    if (j == 0) return i;
    if (memo[i][j] != -1) return memo[i][j];
    if (a[i - 1] == b[j - 1]) return memo[i][j] = f(i - 1, j - 1);
    return memo[i][j] = 1 + min({f(i - 1, j - 1), f(i - 1, j), f(i, j - 1)});
}

int main() {

    memo.assign(a.size() + 1, vector<int>(b.size() + 1, -1));
    cout << f(a.size(), b.size()) << endl;  // 5

    return 0;
}


/*
┌── Version 3 ──────────────────────────────────────────────────────────────┐
│  Tabulation ->  print the whole table for horse → ros
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;

int main() {

    string a = "horse", b = "ros";
    int n = a.size(), m = b.size();
    vector<vector<int>> dp(n + 1, vector<int>(m + 1));
    for (int i = 0; i <= n; i++) dp[i][0] = i;
    for (int j = 0; j <= m; j++) dp[0][j] = j;
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= m; j++)
            dp[i][j] = (a[i - 1] == b[j - 1])
                ? dp[i - 1][j - 1]
                : 1 + min({dp[i - 1][j - 1], dp[i - 1][j], dp[i][j - 1]});
    for (auto& row : dp) {
        for (int x : row) cout << x << " ";
        cout << endl;
    }
    // 0 1 2 3
    // 1 1 2 3
    // 2 2 1 2
    // 3 2 2 2
    // 4 3 3 2
    // 5 4 4 3

    return 0;
}


/*
┌── Version 4 ──────────────────────────────────────────────────────────────┐
│  Two rows ->  prev = row i-1, cur = row i
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;

int minDistance(const string& a, const string& b) {
    int m = b.size();
    vector<int> prev(m + 1), cur(m + 1);
    for (int j = 0; j <= m; j++) prev[j] = j;
    for (int i = 1; i <= (int)a.size(); i++) {
        cur[0] = i;
        for (int j = 1; j <= m; j++)
            cur[j] = (a[i - 1] == b[j - 1])
                ? prev[j - 1]
                : 1 + min({prev[j - 1], prev[j], cur[j - 1]});
        swap(prev, cur);
    }
    return prev[m];
}

int main() {

    cout << minDistance("horse", "ros") << " "
         << minDistance("intention", "execution") << " "
         << minDistance("", "abc") << endl;  // 3 5 3

    return 0;
}
