/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                        STACK, QUEUE, DEQUE IN STL                         ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  The containers
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *   CONTAINER          HEADER    BUILT ON         ITERATORS?
 *   ─────────────────  ────────  ───────────────  ──────────────
 *   std::stack<T>      <stack>   deque (default)  no
 *   std::queue<T>      <queue>   deque (default)  no
 *   std::deque<T>      <deque>   blocks of arrays YES (random access)
 *   priority_queue<T>  <queue>   vector + heap    no  (DSA/Heap)
 *
 *  ✔ stack / queue are ADAPTORS: a small interface over a deque
 *  ✔ For monotonic stacks many people use a vector (push_back /
 *    pop_back / back) — same thing, plus you can look inside
 *  ✔ Full details: Standard Template Library/Containers/08, 09, 10
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  FUNCTIONS                                                           ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   stack<T>  s           queue<T>  q           deque<T>  d
 *   ────────────────────  ────────────────────  ──────────────────────
 *   s.push(x)             q.push(x)  (back)     d.push_back(x)
 *   s.pop()               q.pop()    (front)    d.push_front(x)
 *   s.top()               q.front(), q.back()   d.pop_back(), pop_front()
 *   s.empty(), s.size()   q.empty(), q.size()   d.front(), d.back(), d[i]
 *
 *  ⚠ pop() returns NOTHING. Read top() / front() first.
 *  ⚠ top() / front() on an EMPTY container = crash (undefined)
 *    → always check empty() first
 */


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  std::stack ->  push, top, pop, empty, size
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <stack>
using namespace std;

int main() {

    stack<int> s;
    s.push(1); s.push(2); s.push(3);
    cout << s.top() << " " << s.size() << endl;     // 3 3
    s.pop();
    cout << s.top() << endl;                        // 2
    while (!s.empty()) s.pop();
    cout << boolalpha << s.empty() << endl;         // true

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  std::queue ->  push (back), pop (front), front, back
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <queue>
using namespace std;

int main() {

    queue<int> q;
    q.push(1); q.push(2); q.push(3);
    cout << q.front() << " " << q.back() << endl;   // 1 3
    q.pop();
    cout << q.front() << endl;                      // 2

    return 0;
}


/*
┌── Syntax ─────────────────────────────────────────────────────────────────┐
│  std::deque ->  both ends + index access
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <deque>
using namespace std;

int main() {

    deque<int> d = {2, 3};
    d.push_front(1);
    d.push_back(4);
    for (int x : d) cout << x << " ";       // 1 2 3 4
    cout << endl;
    d.pop_front(); d.pop_back();
    cout << d.front() << " " << d.back() << " " << d[0] << endl;  // 2 3 2

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  vector as a stack ->  common in monotonic stack code
│  ✔ back() = top, and you can still read st[i]
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {

    vector<int> st;
    for (int x : {4, 7, 1}) st.push_back(x);
    cout << st.back() << endl;              // 1  (top)
    st.pop_back();
    cout << st.back() << " size " << st.size() << endl;     // 7 size 2
    for (int x : st) cout << x << " ";      // 4 7  (bottom → top)
    cout << endl;

    return 0;
}
