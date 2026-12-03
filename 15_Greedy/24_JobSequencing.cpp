/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                   24.  ★ JOB SEQUENCING WITH DEADLINES                    ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : max profit first, latest free slot  Source : GFG classic
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Each job takes 1 unit of time, has a deadline and a profit. Only
 *    one job at a time. A job counts only if it finishes by its
 *    deadline. Return (number of jobs done, max total profit).
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        (id, deadline, profit):
 *        (1, 4, 20)  (2, 1, 10)  (3, 1, 40)  (4, 1, 30)   → 2 jobs, 60
 *
 *  How to identify  (WHY THIS GREEDY?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "deadline + profit, unit time"
 *  ✔ Reason  : take jobs in order of profit (most valuable first).
 *    Put each job in the LATEST free slot <= its deadline: that keeps
 *    earlier slots open for jobs with tighter deadlines.
 *
 *        sorted by profit: J3(d1,40)  J4(d1,30)  J1(d4,20)  J2(d1,10)
 *
 *        slots:   1     2     3     4
 *        J3 d=1: [J3]                        latest free <= 1 → slot 1
 *        J4 d=1: slot 1 taken, no free slot  → skip
 *        J1 d=4: [J3]  [ ]   [ ]   [J1]      latest free <= 4 → slot 4
 *        J2 d=1: slot 1 taken                → skip
 *
 *        jobs = 2, profit = 40 + 20 = 60 ✔
 *
 *  ✔ Faster "latest free slot": DSU where parent[t] points to the
 *    next free slot at or below t. Using slot t → union t with t-1.
 *
 *  Approaches  (D = max deadline)
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME                SPACE
 *   ───────────────────────────────  ──────────────────  ──────
 *   1. sort + scan slots downwards   O(n log n + n × D)  O(D)
 *   2. sort + DSU free slot          O(n log n)          O(D)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Sort by profit + scan for the latest free slot
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct Job { int id, deadline, profit; };

pair<int, int> jobScheduling(vector<Job> jobs) {
    sort(jobs.begin(), jobs.end(),
         [](auto& a, auto& b) { return a.profit > b.profit; });
    int D = 0;
    for (auto& j : jobs) D = max(D, j.deadline);
    vector<bool> used(D + 1, false);
    int cnt = 0, profit = 0;
    for (auto& j : jobs)
        for (int t = j.deadline; t >= 1; t--)
            if (!used[t]) { used[t] = true; cnt++; profit += j.profit; break; }
    return {cnt, profit};
}

int main() {

    auto [c, p] = jobScheduling({{1, 4, 20}, {2, 1, 10},
                                 {3, 1, 40}, {4, 1, 30}});
    cout << c << " " << p << endl;          // 2 60

    return 0;
}


/*
┌── Approach 2 ─────────────────────────────────────────────────────────────┐
│  DSU for the free slot ->  find(t) = latest free slot <= t
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>
using namespace std;

struct Job { int id, deadline, profit; };

vector<int> par;
int findSlot(int t) { return par[t] == t ? t : par[t] = findSlot(par[t]); }

pair<int, int> jobScheduling(vector<Job> jobs) {
    sort(jobs.begin(), jobs.end(),
         [](auto& a, auto& b) { return a.profit > b.profit; });
    int D = 0;
    for (auto& j : jobs) D = max(D, j.deadline);
    par.assign(D + 1, 0);
    iota(par.begin(), par.end(), 0);        // slot 0 = "no slot left"
    int cnt = 0, profit = 0;
    for (auto& j : jobs) {
        int t = findSlot(j.deadline);
        if (t > 0) {
            cnt++;
            profit += j.profit;
            par[t] = t - 1;                 // slot used → point below
        }
    }
    return {cnt, profit};
}

int main() {

    auto [c, p] = jobScheduling({{1, 4, 20}, {2, 1, 10},
                                 {3, 1, 40}, {4, 1, 30}});
    cout << c << " " << p << endl;          // 2 60
    auto [c2, p2] = jobScheduling({{1, 2, 100}, {2, 1, 19}, {3, 2, 27},
                                   {4, 1, 25}, {5, 1, 15}});
    cout << c2 << " " << p2 << endl;        // 2 127

    return 0;
}
