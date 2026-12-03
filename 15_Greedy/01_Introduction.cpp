/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                       01.  GREEDY  —  INTRODUCTION                        ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Real-life picture: paying 289 rupees with the fewest notes
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        notes: 200, 100, 50, 20, 10, 5, 2, 1
 *
 *        remaining   take the BIGGEST note that fits
 *        ─────────   ───────────────────────────────
 *        289         200 → 89
 *         89          50 → 39
 *         39          20 → 19
 *         19          10 → 9
 *          9           5 → 4
 *          4           2 → 2
 *          2           2 → 0          7 notes ✔ (optimal for these notes)
 *
 *  ✔ Each step: pick the locally best option, never look back
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  GREEDY vs DP vs BRUTE FORCE                                         ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   METHOD        WHAT IT TRIES                  TIME        CORRECT?
 *   ────────────  ─────────────────────────────  ──────────  ──────────
 *   brute force   every possibility              exponential always
 *   DP            every possibility, but shares  polynomial  always
 *                 repeated subproblems
 *   greedy        ONE path: the best-looking     usually     only if
 *                 choice at each step            O(n log n)  proven
 *
 *        decision tree:
 *
 *                     start
 *                   /   |   \
 *                  a    b    c        brute / DP: explore all branches
 *                 /|\  /|\  /|\
 *                          ▲
 *        greedy: picks ONE branch at every level → a single path
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  THE GREEDY RECIPE                                                   ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        1. Find the KEY: what should we process first?
 *           (smallest, largest, earliest end, best ratio ...)
 *        2. SORT by that key (or use a heap if it changes)
 *        3. One pass: take the item if it fits, else skip / adjust
 *        4. PROVE it (file 02) or test it against brute force on
 *           small random inputs
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  TWO PROPERTIES GREEDY NEEDS                                         ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Greedy choice property: some optimal answer STARTS with the
 *    greedy choice (we can commit to it safely)
 *  ✔ Optimal substructure: after that choice, the rest is the same
 *    problem, smaller (solve it the same way)
 *
 *  ✔ DP needs only the second one. That's why DP works more often,
 *    and greedy is faster when it works.
 */


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Notes / coins greedy ->  biggest note first
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {

    vector<int> notes = {200, 100, 50, 20, 10, 5, 2, 1};
    int amount = 289, total = 0;
    for (int note : notes) {
        while (amount >= note) {
            amount -= note;
            total++;
            cout << note << " ";
        }
    }
    cout << "= " << total << " notes" << endl;  // 200 50 20 10 5 2 2 = 7 notes

    return 0;
}
