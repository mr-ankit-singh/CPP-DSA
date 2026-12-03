/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                      STACK + QUEUE  —  INTRODUCTION                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  STACK  —  Last In, First Out (LIFO)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Like a pile of plates: you add on TOP and take from the TOP
 *
 *        push 1, push 2, push 3          pop → 3, pop → 2
 *
 *          │   │       │ 3 │ ◄ top          │   │
 *          │   │       │ 2 │                │   │
 *          │   │  ──►  │ 1 │       ──►      │ 1 │ ◄ top
 *          └───┘       └───┘                └───┘
 *
 *  QUEUE  —  First In, First Out (FIFO)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Like a line at a ticket counter: join at the BACK, leave from the
 *    FRONT
 *
 *        push 1, 2, 3                       pop → 1
 *
 *        front ─► [1][2][3] ◄─ back         front ─► [2][3] ◄─ back
 *
 *  DEQUE  —  Double-Ended Queue
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Add and remove at BOTH ends in O(1). Can act as a stack AND a
 *    queue. (Used for the monotonic deque, file 05.)
 *
 *        push_front ─►[ 5 ][ 1 ][ 2 ][ 3 ]◄─ push_back
 *        pop_front  ◄─                    ─► pop_back
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  OPERATIONS (all O(1))                                               ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   STACK          QUEUE            DEQUE
 *   ─────────────  ───────────────  ─────────────────────────────
 *   push(x)        push(x) (back)   push_front(x), push_back(x)
 *   pop()          pop()   (front)  pop_front(), pop_back()
 *   top()          front(), back()  front(), back(), [i]
 *   empty(), size()
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  WHY USE A STACK?                                                    ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ You need the MOST RECENT unfinished thing first:
 *        matching brackets  ( [ { } ] )   the last opened closes first
 *        undo / redo, browser back button
 *        function calls (the call stack!) and recursion → iterative
 *        evaluating expressions (3 + 4 × 2)
 *        DFS on graphs / trees (explicit stack)
 *        ★ "next greater / smaller element" → MONOTONIC stack
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  WHY USE A QUEUE?                                                    ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ You need things in ARRIVAL ORDER (fairness):
 *        BFS (level by level), shortest path in unweighted graphs
 *        printer jobs, task scheduling, message queues
 *        buffers / streams (keyboard input, network packets)
 *        ★ sliding window max / min → MONOTONIC deque
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   4)  WHERE NOT TO USE                                                    ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   DON'T USE STACK / QUEUE WHEN           USE INSTEAD
 *   ─────────────────────────────────────  ─────────────────────────────
 *   you need the min / max of everything   heap (priority_queue)
 *   (not just the most recent)
 *   you need to access the middle / index  vector / deque
 *   you need search by value               hash set / set
 *   order of processing doesn't matter     vector
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   5)  STACK vs QUEUE vs HEAP (which one comes out?)                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        put in:  5, 1, 3
 *
 *        stack  → 3 first   (newest)
 *        queue  → 5 first   (oldest)
 *        heap   → 5 first   (biggest, for a max-heap)
 */


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Stack in action ->  undo history of a text editor
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <stack>
#include <string>
using namespace std;

int main() {

    stack<string> undo;
    string text;
    for (string word : {"Hello", " world", "!"}) {
        undo.push(text);                    // save state before change
        text += word;
        cout << text << endl;
    }
    // Hello
    // Hello world
    // Hello world!

    text = undo.top(); undo.pop();          // undo once
    cout << "undo -> " << text << endl;     // undo -> Hello world
    text = undo.top(); undo.pop();          // undo again
    cout << "undo -> " << text << endl;     // undo -> Hello

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Queue in action ->  ticket counter, served in arrival order
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <queue>
#include <string>
using namespace std;

int main() {

    queue<string> line;
    for (string p : {"Aman", "Riya", "Zoya"}) line.push(p);

    while (!line.empty()) {
        cout << "serving " << line.front() << endl;
        line.pop();
    }
    // serving Aman
    // serving Riya
    // serving Zoya

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Same input, different structures ->  stack vs queue vs heap order
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <stack>
#include <queue>
using namespace std;

int main() {

    stack<int> s;
    queue<int> q;
    priority_queue<int> h;
    for (int x : {5, 1, 3}) { s.push(x); q.push(x); h.push(x); }

    cout << "stack: ";
    while (!s.empty()) { cout << s.top() << " "; s.pop(); }
    cout << "| queue: ";
    while (!q.empty()) { cout << q.front() << " "; q.pop(); }
    cout << "| heap: ";
    while (!h.empty()) { cout << h.top() << " "; h.pop(); }
    cout << endl;       // stack: 3 1 5 | queue: 5 1 3 | heap: 5 3 1

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Reverse a string with a stack ->  LIFO reverses the order
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <stack>
#include <string>
using namespace std;

int main() {

    string s = "stack", r;
    stack<char> st;
    for (char c : s) st.push(c);
    while (!st.empty()) { r += st.top(); st.pop(); }
    cout << r << endl;                      // kcats

    return 0;
}
