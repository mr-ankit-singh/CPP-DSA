/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                   09.  EVALUATE REVERSE POLISH NOTATION                   ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pattern : Stack of operands           Source : LeetCode 150
 *
 *  Problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Evaluate an expression in POSTFIX (Reverse Polish) form: the
 *    operator comes AFTER its two operands. + - * /, integer division
 *    truncates toward zero.
 *
 *  Example
 *  ────────────────────────────────────────────────────────────────────────────
 *        ["2", "1", "+", "3", "*"]          → (2 + 1) * 3 = 9
 *        ["4", "13", "5", "/", "+"]         → 4 + (13 / 5) = 6
 *
 *  How to identify  (WHY STACK?)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Signal  : "postfix", "RPN", evaluate an expression
 *  ✔ Reason  : an operator always applies to the TWO MOST RECENT
 *    values → stack. Number → push. Operator → pop b, pop a, push a∘b.
 *  ⚠ Order matters: the FIRST pop is the RIGHT operand (b)
 *
 *  Stack state step by step  (2 1 + 3 *)
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        token   action                     stack
 *        ─────   ─────────────────────────  ─────────
 *        2       push                       [2]
 *        1       push                       [2, 1]
 *        +       pop 1, pop 2, push 2+1     [3]
 *        3       push                       [3, 3]
 *        *       pop 3, pop 3, push 3*3     [9]
 *        end     answer = top = 9 ✔
 *
 *  ✔ Bonus: infix "3 + 4 * 2" → postfix "3 4 2 * +" with the
 *    shunting-yard algorithm (operator stack, block 2)
 *
 *  Approaches
 *  ────────────────────────────────────────────────────────────────────────────
 *   APPROACH                         TIME      SPACE
 *   ───────────────────────────────  ────────  ──────
 *   1. stack of operands  (best)     O(n)      O(n)
 */


/*
┌── Approach 1 ─────────────────────────────────────────────────────────────┐
│  Stack of operands ->  number: push; operator: pop b, pop a, push a∘b
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <vector>
#include <string>
#include <stack>
using namespace std;

int evalRPN(const vector<string>& tokens) {
    stack<long long> st;
    for (auto& t : tokens) {
        if (t == "+" || t == "-" || t == "*" || t == "/") {
            long long b = st.top(); st.pop();       // right operand
            long long a = st.top(); st.pop();       // left operand
            if (t == "+") st.push(a + b);
            else if (t == "-") st.push(a - b);
            else if (t == "*") st.push(a * b);
            else st.push(a / b);
        } else st.push(stoll(t));
    }
    return st.top();
}

int main() {

    cout << evalRPN({"2", "1", "+", "3", "*"}) << endl;         // 9
    cout << evalRPN({"4", "13", "5", "/", "+"}) << endl;        // 6
    cout << evalRPN({"10", "6", "9", "3", "+", "-11", "*", "/", "*",
                     "17", "+", "5", "+"}) << endl;             // 22

    return 0;
}


/*
┌── Example ────────────────────────────────────────────────────────────────┐
│  Infix → postfix (shunting-yard) ->  operator stack by precedence
│
│        "3+4*2-1":  3 → out, + → stack, 4 → out, * → stack (higher),
│        2 → out, - → pop * and + (higher / equal), push -, 1 → out
│        result: 3 4 2 * + 1 -
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <string>
#include <stack>
using namespace std;

int prec(char op) { return (op == '*' || op == '/') ? 2 : 1; }

int main() {

    string infix = "3+4*2-1", out;
    stack<char> ops;
    for (char c : infix) {
        if (isdigit(c)) { out += c; out += ' '; }
        else {
            while (!ops.empty() && prec(ops.top()) >= prec(c)) {
                out += ops.top(); out += ' ';
                ops.pop();
            }
            ops.push(c);
        }
    }
    while (!ops.empty()) { out += ops.top(); out += ' '; ops.pop(); }
    cout << out << endl;                    // 3 4 2 * + 1 -

    return 0;
}
