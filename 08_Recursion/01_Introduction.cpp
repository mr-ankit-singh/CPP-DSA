/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                        RECURSION  —  INTRODUCTION                         ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  What is recursion?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ A function that CALLS ITSELF to solve a SMALLER version of the
 *    same problem
 *  ✔ Every recursive function has 2 parts:
 *        1) BASE CASE      → the smallest problem, answered directly
 *                            (this is where it STOPS)
 *        2) RECURSIVE CASE → break the problem into a smaller one and
 *                            call yourself
 *
 *  Real-life picture: a queue of people
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        You want to know your position in a long queue. You ask the
 *        person in front: "what is YOUR position?" They ask the person
 *        in front of them ... until the FIRST person says "1".
 *        Then each answer comes back: 1 → 2 → 3 → ... → you.
 *
 *          you ──ask──► P4 ──ask──► P3 ──ask──► P2 ──ask──► P1
 *                                                           │
 *          5  ◄──+1──  4  ◄──+1──  3  ◄──+1──  2  ◄──+1──  1  (base)
 *
 *        asking = going DOWN (calls)
 *        answers = coming back UP (returns)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  THE 3-STEP RECIPE  (use it for EVERY recursive function)            ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   STEP 1  Define what f(n) RETURNS / DOES, in one sentence.
 *           "sum(n) returns 1 + 2 + ... + n"
 *   STEP 2  Write the BASE CASE (smallest input).
 *           "sum(0) = 0"
 *   STEP 3  Assume f works for smaller inputs (TRUST it!) and use it.
 *           "sum(n) = n + sum(n - 1)"
 *
 *  ✔ This "trust" is the leap of faith. Don't trace every call in your
 *    head while WRITING — just trust step 3. Trace only to DEBUG.
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  PICTURE OF sum(4)                                                   ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        sum(4) = 4 + sum(3)
 *                     sum(3) = 3 + sum(2)
 *                                  sum(2) = 2 + sum(1)
 *                                               sum(1) = 1 + sum(0)
 *                                                            sum(0) = 0
 *                                               sum(1) = 1 + 0 = 1
 *                                  sum(2) = 2 + 1 = 3
 *                     sum(3) = 3 + 3 = 6
 *        sum(4) = 4 + 6 = 10  ✔
 *
 *        ▼ going down: problem gets smaller
 *        ▲ coming up : answers get combined
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  WHAT HAPPENS WITHOUT A BASE CASE?                                   ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        sum(4) → sum(3) → sum(2) → sum(1) → sum(0) → sum(-1) → ...
 *                                                         never stops
 *        → each call uses stack memory → STACK OVERFLOW → crash
 *
 *  ⚠ Also make sure every call moves TOWARD the base case
 *    (n - 1, not n + 1)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   4)  RECURSION vs LOOP                                                   ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   FEATURE            RECURSION                  LOOP (iteration)
 *   ─────────────────  ─────────────────────────  ──────────────────────
 *   memory             O(depth) stack frames      O(1) usually
 *   speed              a bit slower (calls)       faster
 *   code for trees,    SHORT and natural          long, needs own stack
 *   subsets, puzzles
 *   risk               stack overflow (depth      none
 *                      ~10^4 - 10^5)
 *
 *  ✔ Anything recursive CAN be written with a loop + your own stack,
 *    but for branching problems recursion is MUCH easier to write
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   5)  WHERE TO USE  /  WHERE NOT                                          ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   USE RECURSION WHEN                     DON'T, USE INSTEAD
 *   ─────────────────────────────────────  ─────────────────────────────
 *   data is recursive: trees, graphs,      simple counting / summing
 *   nested lists, folders                  → loop
 *   try ALL choices: subsets, permutations very deep chain (10^6)
 *   puzzles (backtracking)                 → loop / iterative
 *   divide & conquer: merge sort, quick    same subproblem solved again
 *   sort, binary search                    and again → add MEMO (DP)
 *   problem defined by itself (fib, pow)
 */


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  First recursion ->  sum(n) = n + sum(n - 1), sum(0) = 0
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
using namespace std;

int sum(int n) {
    if (n == 0) return 0;                   // base case
    return n + sum(n - 1);                  // recursive case
}

int main() {

    cout << sum(4) << endl;                 // 10
    cout << sum(100) << endl;               // 5050

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  See it go down and up ->  print when entering and leaving
│  ✔ Indentation shows the depth of each call
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
using namespace std;

int sum(int n, int depth) {
    string pad(depth * 2, ' ');
    cout << pad << "call sum(" << n << ")" << endl;
    if (n == 0) {
        cout << pad << "base -> return 0" << endl;
        return 0;
    }
    int r = n + sum(n - 1, depth + 1);
    cout << pad << "return " << r << endl;
    return r;
}

int main() {

    sum(3, 0);
    // call sum(3)
    //   call sum(2)
    //     call sum(1)
    //       call sum(0)
    //       base -> return 0
    //     return 1
    //   return 3
    // return 6

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Factorial ->  n! = n × (n-1)!,  0! = 1
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
using namespace std;

long long fact(int n) {
    if (n <= 1) return 1;
    return n * fact(n - 1);
}

int main() {

    cout << fact(5) << endl;                // 120
    cout << fact(20) << endl;               // 2432902008176640000

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Recursion vs loop ->  same answer, loop uses no stack
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
using namespace std;

int sumRec(int n) { return n == 0 ? 0 : n + sumRec(n - 1); }

int sumLoop(int n) {
    int s = 0;
    for (int i = 1; i <= n; i++) s += i;
    return s;
}

int main() {

    cout << sumRec(10) << " " << sumLoop(10) << endl;   // 55 55

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Recursion on data that is recursive ->  count files in nested folders
│  ✔ A folder contains files AND folders → natural recursion
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
using namespace std;

struct Folder {
    string name;
    int files;
    vector<Folder> sub;
};

int countFiles(const Folder& f) {
    int total = f.files;                    // my own files
    for (auto& s : f.sub) total += countFiles(s);   // + every subfolder
    return total;
}

int main() {

    Folder root{"root", 2, {
        {"docs", 5, {{"old", 3, {}}}},
        {"pics", 10, {}}
    }};
    cout << countFiles(root) << endl;       // 20

    return 0;
}
