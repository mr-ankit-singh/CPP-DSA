/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                               BACKTRACKING                                ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  What is backtracking?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ A way to try ALL possibilities by building a solution STEP BY
 *    STEP. At each step, make a CHOICE, go deeper, and when you come
 *    back, UNDO the choice and try the next one.
 *  ✔ It is just recursion + "undo"
 *
 *        CHOOSE   ──►   EXPLORE   ──►   UN-CHOOSE
 *        (add x)        (recurse)       (remove x)
 *
 *  Real-life picture: a maze
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        You walk until a fork. Take the first path. Dead end? WALK
 *        BACK to the fork (backtrack) and take the next path. Keep
 *        going until you find the exit (or tried everything).
 *
 *              start
 *                │
 *              fork ──── path A ──── dead end ✘  ◄ go back
 *                │
 *                └────── path B ──── fork ──── exit ✔
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  THE DECISION TREE  (state-space tree)                               ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Draw every choice as a branch. Each root-to-leaf path is one
 *    complete candidate. Backtracking = DFS on this tree.
 *
 *        all strings of length 2 from {a, b}:
 *
 *                           ""
 *                       /        \
 *                  choose a     choose b
 *                    "a"           "b"
 *                  /     \       /     \
 *               "aa"    "ab"  "ba"    "bb"     ◄ leaves = answers
 *
 *        walk:  "" → "a" → "aa" ✔ back → "ab" ✔ back back → "b" →
 *               "ba" ✔ back → "bb" ✔
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  THE TEMPLATE  (memorise this)                                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        void backtrack(state, choices) {
 *            if (state is a complete answer) {
 *                save(state);
 *                return;
 *            }
 *            for (choice : choices) {
 *                if (!valid(choice)) continue;     ◄ PRUNING
 *                make(choice);                     ◄ CHOOSE
 *                backtrack(new state);             ◄ EXPLORE
 *                undo(choice);                     ◄ UN-CHOOSE
 *            }
 *        }
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  WHY "UNDO"?  (the most common bug)                                  ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ The path / board is SHARED by all calls (passed by reference to
 *    save memory). If you don't undo, the next branch starts with
 *    garbage from the previous branch.
 *
 *        WITHOUT undo:                 WITH undo:
 *        path after "aa" = "aa"        path after "aa" = "a"  ✔
 *        next choice b → "aab" ✘       next choice b → "ab"   ✔
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   4)  PRUNING  —  cut branches that can never work                        ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Check validity BEFORE going deeper. A cut near the root removes
 *    a whole subtree → huge speed-up.
 *
 *        combination sum = 5 from [2, 3, 6] (sorted)
 *
 *                       sum 0
 *                  /      |      \
 *               +2       +3      +6 ✘  (6 > 5: cut, don't even try)
 *              sum 2    sum 3
 *              /  \       \
 *            +2   +3      +3 ✘ (6 > 5)
 *           sum4  sum5 ✔
 *           / ✘
 *         +2 → 6 > 5 cut
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   5)  BACKTRACKING vs PLAIN RECURSION vs DP                               ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   TOOL              USE WHEN                          COST
 *   ────────────────  ────────────────────────────────  ─────────────────
 *   backtracking      need ALL solutions / any valid    exponential, but
 *                    arrangement (list them)           pruning helps
 *   DP                need the BEST / COUNT and the     polynomial
 *                    same subproblems repeat
 *   greedy            one obvious best choice per step  fastest
 *
 *  ✔ "Return ALL ..." → backtracking.  "How many / minimum ..." →
 *    usually DP (backtracking only if n is tiny)
 */


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Decision tree in code ->  all strings of length n from {a, b}
│  ✔ push_back = choose, recurse = explore, pop_back = un-choose
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
using namespace std;

void gen(string& cur, int n) {
    if ((int)cur.size() == n) { cout << cur << " "; return; }
    for (char c : {'a', 'b'}) {
        cur.push_back(c);                   // choose
        gen(cur, n);                        // explore
        cur.pop_back();                     // un-choose
    }
}

int main() {

    string cur;
    gen(cur, 2);                            // aa ab ba bb
    cout << endl;
    gen(cur, 3);                            // aaa aab aba abb baa bab bba bbb
    cout << endl;

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Watch backtracking ->  print every choose / un-choose
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
using namespace std;

void gen(string& cur, int n) {
    string pad(cur.size() * 2, ' ');
    if ((int)cur.size() == n) {
        cout << pad << "save \"" << cur << "\"\n";
        return;
    }
    for (char c : {'a', 'b'}) {
        cur.push_back(c);
        cout << pad << "choose " << c << " -> \"" << cur << "\"\n";
        gen(cur, n);
        cur.pop_back();
        cout << pad << "undo   " << c << " -> \"" << cur << "\"\n";
    }
}

int main() {

    string cur;
    gen(cur, 2);
    // choose a -> "a"
    //   choose a -> "aa"
    //     save "aa"
    //   undo   a -> "a"
    //   choose b -> "ab"
    //     save "ab"
    //   undo   b -> "a"
    // undo   a -> ""
    // choose b -> "b"
    //   ... "ba", "bb"

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  The "forgot to undo" bug ->  compare with and without pop_back
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
using namespace std;

void good(string& cur, int n) {
    if ((int)cur.size() == n) { cout << cur << " "; return; }
    for (char c : {'a', 'b'}) { cur += c; good(cur, n); cur.pop_back(); }
}

void bad(string cur, int n, string& shared) {   // shared never undone
    if ((int)shared.size() >= n) { cout << shared << " "; return; }
    for (char c : {'a', 'b'}) { shared += c; bad(cur, n, shared); }
}

int main() {

    string a;
    good(a, 2); cout << endl;               // aa ab ba bb
    string s;
    bad("", 2, s); cout << endl;            // aa aab aabb
    // the shared string keeps growing → wrong answers

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Pruning ->  combinations of [2, 3, 6] that sum to 5 (reuse allowed)
│  ✔ Sorted input → stop the loop as soon as a number is too big
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

vector<int> cand = {2, 3, 6}, path;
int tries = 0;

void bt(int start, int remain) {
    tries++;
    if (remain == 0) {
        for (int x : path) cout << x << " ";
        cout << "| ";
        return;
    }
    for (int i = start; i < (int)cand.size(); i++) {
        if (cand[i] > remain) break;        // prune the rest (sorted)
        path.push_back(cand[i]);
        bt(i, remain - cand[i]);            // i, not i+1: reuse allowed
        path.pop_back();
    }
}

int main() {

    bt(0, 5);
    cout << endl;                           // 2 3 |
    cout << "calls = " << tries << endl;    // calls = 5

    return 0;
}
