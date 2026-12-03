/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                            10.  TOWER OF HANOI                            ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Trust the recursion         Source : GFG / classic
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ n disks on rod A (biggest at the bottom). Move all to rod C using
 *    rod B. Rules: move one disk at a time, never put a bigger disk on
 *    a smaller one. Print the moves (2^n - 1 of them).
 *
 *  Example  (n = 3)
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *         │         │         │              │         │         │
 *        ─┼─        │         │              │         │        ─┼─
 *       ──┼──       │         │     ──►      │         │       ──┼──
 *      ───┼───      │         │              │         │      ───┼───
 *     ════╧════ ════╧════ ════╧════      ════╧════ ════╧════ ════╧════
 *         A         B         C              A         B         C
 *
 *  How to identify  (WHY RECURSION?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : moving n things is easy IF we could move n-1 things
 *  ✔ Reason  : to move n disks A → C:
 *        1) move the top n-1 disks A → B (using C)    ◄ smaller problem
 *        2) move the biggest disk A → C               ◄ one move
 *        3) move the n-1 disks B → C (using A)        ◄ smaller problem
 *    Don't trace inside step 1 or 3 — TRUST that hanoi(n-1) works.
 *
 *        the 3 big steps for n = 3:
 *
 *        (each column shows a rod, top disk first)
 *
 *        start          after step 1     after step 2     after step 3
 *        A  B  C        A  B  C          A  B  C          A  B  C
 *        1  .  .        .  .  .          .  .  .          .  .  1
 *        2  .  .        .  1  .          .  1  .          .  .  2
 *        3  .  .        3  2  .          .  2  3          .  .  3
 *                    (top 2 → B)       (3 → C)          (2 disks → C)
 *
 *  Recursion tree  (n = 3)
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *                     hanoi(3, A→C)
 *              /             |              \
 *     hanoi(2, A→B)     move 3 A→C     hanoi(2, B→C)
 *      /    |    \                       /    |    \
 *   h(1)  move2  h(1)                 h(1)  move2  h(1)
 *   A→C   A→B    C→B                  B→A   B→C    A→C
 *
 *        moves in order:
 *        1:A→C  2:A→B  1:C→B  3:A→C  1:B→A  2:B→C  1:A→C   (7 = 2³-1)
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME        SPACE
 *   ───────────────────────────────  ──────────  ──────────
 *   1. recursion (3 steps)           O(2^n)      O(n)
 *      (2^n - 1 moves are required, so this is optimal)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Recursion ->  n-1 to helper, biggest to target, n-1 to target
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
using namespace std;

int moves = 0;
bool show = true;

void hanoi(int n, char from, char to, char via) {
    if (n == 0) return;
    hanoi(n - 1, from, via, to);            // 1) top n-1 out of the way
    if (show) cout << n << ":" << from << "->" << to << " ";  // 2) biggest
    moves++;
    hanoi(n - 1, via, to, from);            // 3) n-1 on top of it
}

int main() {

    hanoi(3, 'A', 'C', 'B');
    cout << endl;   // 1:A->C 2:A->B 1:C->B 3:A->C 1:B->A 2:B->C 1:A->C
    cout << "moves = " << moves << endl;    // moves = 7

    moves = 0;
    show = false;                           // just count for n = 10
    hanoi(10, 'A', 'C', 'B');
    cout << "moves = " << moves << endl;    // moves = 1023

    return 0;
}
