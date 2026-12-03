/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                     HOW TO IDENTIFY THE TREE PATTERN                      ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  The 4 questions to ask yourself
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Q1. Is it level based?  ("level", "row", "view", "width",
 *        "minimum depth", "closest to root")       → BFS (queue)
 *  ✔ Q2. Does a node need its CHILDREN's answer first?
 *        (height, diameter, balanced, max path)    → POSTORDER,
 *                                                    bottom-up
 *  ✔ Q3. Does a node need info from its PARENT / the path so far?
 *        (path sum, root-to-leaf, depth of node)   → PREORDER,
 *                                                    top-down
 *  ✔ Q4. Is it a BST?  ("sorted", "kth smallest", "valid BST")
 *                                                  → INORDER = sorted,
 *                                                    or go left/right
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  BOTTOM-UP vs TOP-DOWN  (the biggest idea in trees)                  ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *     BOTTOM-UP (postorder)                TOP-DOWN (preorder)
 *     answers flow UP ▲                    info flows DOWN ▼
 *
 *            [1]  h = 1 + max(1, 0) = 2           [1]  sum = 1
 *           /   \                                /   \
 *        [2]h=1  [3]h=0                      [2]=3    [3]=4
 *        /                                   /
 *     [4]h=0                              [4]=7  ◄ leaf: check sum
 *
 *     function RETURNS a value             function takes a PARAMETER
 *     int solve(node)                      void solve(node, sumSoFar)
 *     → height, size, diameter,            → path sum, all paths,
 *       balanced, max path sum,              depth of every node,
 *       LCA                                  right view by depth
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  KEYWORD → PATTERN TABLE                                             ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   KEYWORD IN THE QUESTION            PATTERN               FILE
 *   ─────────────────────────────────  ────────────────────  ──────
 *   max depth / height                 bottom-up             09
 *   same / mirror / symmetric          2 trees together      10-12
 *   diameter / longest path            bottom-up + global    13
 *   balanced                           bottom-up, -1 = fail  14
 *   max path sum (any node)            bottom-up + global    15
 *   level / zigzag / right view        BFS by level          16-18
 *   top / bottom / vertical view       BFS + column map      19-20
 *   width                              BFS + index           21
 *   root-to-leaf sum / paths           top-down + backtrack  22-23
 *   lowest common ancestor             bottom-up return node 24
 *   distance k from a node             parent map + BFS      25
 *   construct from traversals          divide by root index  26
 *   serialize                          preorder with nulls   27
 *   valid BST                          range (min, max)      29
 *   kth smallest in BST                inorder counter       30
 *   prefix / dictionary words          Trie                  36
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  DECISION FLOW                                                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *                  Tree question
 *                       │
 *          "level / view / width"?
 *               ┌── YES ┴ NO ──┐
 *               ▼              ▼
 *          BFS (queue)    Is it a BST?
 *                        ┌── YES ┴ NO ──┐
 *                        ▼              ▼
 *              inorder / go     Need children's result?
 *              left or right   ┌── YES ┴ NO ──┐
 *                              ▼              ▼
 *                         bottom-up       top-down with
 *                         (return value)  parameters
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   4)  THE "GLOBAL ANSWER" TRICK                                           ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Sometimes what you RETURN to the parent is NOT the final answer.
 *    Diameter: return height to parent, but the answer at a node is
 *    left height + right height. Keep a separate variable `best`.
 *
 *            [1]          return to parent: 1 + max(L, R)
 *           /   \         update best with:  L + R  (path THROUGH me)
 *         L       R
 *
 *  ✔ Used in: diameter (13), max path sum (15), longest univalue path
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   5)  BFS vs DFS  —  which is better here?                                ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   SITUATION                               CHOOSE
 *   ──────────────────────────────────────  ──────────────────────
 *   answer is near the root (min depth)     BFS (stops early)
 *   anything per level                      BFS
 *   tree is very deep (skewed, 10^5)        BFS or iterative DFS
 *   need subtree results                    DFS (postorder)
 *   tree is very wide, memory tight         DFS (O(H) not O(W))
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   6)  TEMPLATES  (below, one block per pattern)                           ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   bottom-up  →  top-down  →  BFS by level  →  global answer  →
 *   BST inorder  →  two trees together
 */


/*
┌── Template ───────────────────────────────────────────────────────────────┐
│  PATTERN 1: bottom-up ->  int solve(node) { L, R, combine }
│  ✔ Why? the node's answer DEPENDS on its children's answers
│  ✔ Example: height of the tree
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <algorithm>
using namespace std;

struct Node {
    int val;
    Node *left, *right;
    Node(int v) : val(v), left(nullptr), right(nullptr) {}
};

int height(Node* r) {
    if (!r) return 0;                       // base
    int L = height(r->left);                // ask left
    int R = height(r->right);               // ask right
    return 1 + max(L, R);                   // combine
}

int main() {

    Node* r = new Node(1);
    r->left = new Node(2);
    r->right = new Node(3);
    r->left->left = new Node(4);

    cout << height(r) << endl;              // 3 (nodes)

    return 0;
}


/*
┌── Template ───────────────────────────────────────────────────────────────┐
│  PATTERN 2: top-down ->  void solve(node, stateFromParent)
│  ✔ Why? the node needs info from ABOVE (the path so far)
│  ✔ Example: print the depth of every node
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
using namespace std;

struct Node {
    int val;
    Node *left, *right;
    Node(int v) : val(v), left(nullptr), right(nullptr) {}
};

void depths(Node* r, int d) {
    if (!r) return;
    cout << r->val << "@" << d << " ";      // use parent's info
    depths(r->left, d + 1);                 // pass info down
    depths(r->right, d + 1);
}

int main() {

    Node* r = new Node(1);
    r->left = new Node(2);
    r->right = new Node(3);
    r->left->left = new Node(4);

    depths(r, 0);                           // 1@0 2@1 4@2 3@1
    cout << endl;

    return 0;
}


/*
┌── Template ───────────────────────────────────────────────────────────────┐
│  PATTERN 3: BFS by level ->  for (cnt = q.size(); cnt--; ) ...
│  ✔ Why? "level" questions need to know where each level ends
│  ✔ Example: sum of each level
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <queue>
using namespace std;

struct Node {
    int val;
    Node *left, *right;
    Node(int v) : val(v), left(nullptr), right(nullptr) {}
};

int main() {

    Node* r = new Node(1);
    r->left = new Node(2);
    r->right = new Node(3);
    r->left->left = new Node(4);
    r->right->right = new Node(5);

    queue<Node*> q;
    q.push(r);
    while (!q.empty()) {
        int cnt = q.size(), sum = 0;
        while (cnt--) {
            Node* c = q.front(); q.pop();
            sum += c->val;
            if (c->left) q.push(c->left);
            if (c->right) q.push(c->right);
        }
        cout << sum << " ";                 // 1 5 9
    }
    cout << endl;

    return 0;
}


/*
┌── Template ───────────────────────────────────────────────────────────────┐
│  PATTERN 4: global answer ->  return one thing, update `best` with
│                               another
│  ✔ Why? the best path may pass THROUGH a node (uses both sides),
│    but the parent can only extend ONE side
│  ✔ Example: diameter (edges)
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <algorithm>
using namespace std;

struct Node {
    int val;
    Node *left, *right;
    Node(int v) : val(v), left(nullptr), right(nullptr) {}
};

int best = 0;

int height(Node* r) {
    if (!r) return 0;
    int L = height(r->left), R = height(r->right);
    best = max(best, L + R);                // path through r
    return 1 + max(L, R);                   // one side to parent
}

int main() {

    Node* r = new Node(1);
    r->left = new Node(2);
    r->right = new Node(3);
    r->left->left = new Node(4);
    r->left->right = new Node(5);

    height(r);
    cout << "diameter = " << best << endl;  // diameter = 3 (4-2-1-3)

    return 0;
}


/*
┌── Template ───────────────────────────────────────────────────────────────┐
│  PATTERN 5: BST inorder ->  inorder visits values in SORTED order
│  ✔ Why? BST + "sorted / kth / previous value" → inorder
│  ✔ Example: check that values come out strictly increasing
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
#include <climits>
using namespace std;

struct Node {
    int val;
    Node *left, *right;
    Node(int v) : val(v), left(nullptr), right(nullptr) {}
};

long long prevVal = LLONG_MIN;

bool inorderIncreasing(Node* r) {
    if (!r) return true;
    if (!inorderIncreasing(r->left)) return false;
    if (r->val <= prevVal) return false;
    prevVal = r->val;
    return inorderIncreasing(r->right);
}

int main() {

    Node* r = new Node(8);
    r->left = new Node(3);
    r->right = new Node(10);
    r->left->right = new Node(6);

    cout << boolalpha << inorderIncreasing(r) << endl;      // true

    return 0;
}


/*
┌── Template ───────────────────────────────────────────────────────────────┐
│  PATTERN 6: two trees together ->  solve(a, b) moves both at once
│  ✔ Why? "same", "mirror", "merge", "subtree" compare 2 trees
│  ✔ Example: are two trees identical?
└───────────────────────────────────────────────────────────────────────────┘
*/

#include <iostream>
using namespace std;

struct Node {
    int val;
    Node *left, *right;
    Node(int v) : val(v), left(nullptr), right(nullptr) {}
};

bool same(Node* a, Node* b) {
    if (!a || !b) return a == b;            // both null → true
    return a->val == b->val && same(a->left, b->left) &&
           same(a->right, b->right);
}

int main() {

    Node* a = new Node(1); a->left = new Node(2);
    Node* b = new Node(1); b->left = new Node(2);
    Node* c = new Node(1); c->right = new Node(2);

    cout << boolalpha << same(a, b) << " " << same(a, c) << endl;
    // true false

    return 0;
}
